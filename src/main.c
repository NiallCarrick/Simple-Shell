#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

// Import custom utility functions
#include "utils.h"

#define SEPARATORS " \t\n" // token separators

int main(int argc, char *argv[]) {
    char *buf = malloc(MAX_BUFFER); // line buffer
    char *args[MAX_ARGS];           // pointers to arg strings
    char *prompt = " ==>";          // shell prompt

    // If batchfile passed as argument to code, then redirect it to standard
    // input
    int batchfile = 0;
    if (argc > 1) {
        char *fname = argv[1];
        if (freopen(argv[1], "r", stdin)) {
            // file exists
            batchfile = 1;

        } else {
            // file doesn't exist
            syserr(fname);
        }
    }

    // Set Shell environment variable to path of simple shell executable
    char shell_path[MAX_BUFFER];
    realpath(argv[0], shell_path);

    setenv("SHELL", shell_path, 1);

    /* keep reading input until "quit" command or eof of redirected input */
    while (!feof(stdin)) {
        // If shell is getting commands from user, not from batchfile, then
        // prompt the user at each command
        if (!batchfile) {
            // Write prompt to shell, including current working directory
            fputs(getenv("PWD"), stdout);
            fputs(prompt, stdout);
        }

        /* get command line from input */
        if (fgets(buf, MAX_BUFFER, stdin)) {

            // I/O Redirection
            // Initialise blank Input File
            char *inFile = malloc(MAX_BUFFER);
            strcpy(inFile, "");

            // Initialise blank output file
            char *outFile = malloc(MAX_BUFFER);
            strcpy(outFile, "");

            // Split up the buffer into arguments and get the length of the
            // arguments and assign filenames of any files in I/O Redirection
            int arg_count = split_args(buf, args, SEPARATORS, inFile, outFile);

            // Check if & is passed at end of command if program should be run
            // in background
            int dont_wait = isInBackground(args, arg_count);

            // If 1 returned, then last argument was &, and so this argument
            // should not be passed to the system
            if (dont_wait == 1) {
                arg_count--;
            }

            // Replace any ~ char at the start of any argument with the home dir
            home_shortcut(args, arg_count);

            if (args[0]) {

                // Check if is custom command, if so it will be ran
                if (!custom_commands(args, arg_count, inFile, outFile,
                                     dont_wait)) {

                    // If given arg was not custom command then run regular unix
                    // command
                    spawn(args, inFile, outFile, dont_wait);
                }
            }

            // Reset args to NULL
            for (int i = 0; i < arg_count; i++) {
                args[i] = NULL;
            }
        }
    }
}

/*
Niall Carrick 
I acknowledge the DCU Academic Integrity Policy
 */
