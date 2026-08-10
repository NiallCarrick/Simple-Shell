#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_BUFFER 1024    // max line buffer
#define MAX_ARGS 64        // max # args
#define SEPARATORS " \t\n" // token separators

extern char **environ;

// Split up the user's input into  arguments and return the length of the
// arguments
int split_args(char *buf, char **args, char *separators, char *inFile,
               char *outFile);

// Implements the cd command
void syserr(char *msg); // report error code and abort

// Forks the current program and executes a system call in the forked child
// process
void spawn(char **arg_list, char *inFile, char *outFile, int dont_wait);

// Implements the cd command
void change_directory(char **args);

// Replaces a ~ character with the home directory variable in passed arguments
void home_shortcut(char **args, int arg_count);

// Custom command to print all environment variables
void print_environs(char *outFile);

// Custom echo command
void echo(char **args, int arg_count, char *outFile);

// Internal help command, views a readme.txt file through the more filter
void help(char *outFile);

// Manages all custom internal commands in the shell
int custom_commands(char **args, int arg_count, char *inFile, char *outFile,
                    int dont_wait);

// Takes in argument list and if & is found at end then removes & from arg list
// and returns true that the program is to be run in the background
int isInBackground(char **args, int arg_count);

// Takes in string of filename and checks for marker added earlier to check  if
// Output should be redirected to append to a file or create a file
int appendOrWrite(char *fname);

// Takes in filename and returns appropriate file descriptor for output
// redirection
int manage_output_redirect(char *outFile);

// Redirect stdout to passed file descriptor and return copy of orignal stdout
// descriptor
int redirect_stdout(int newStdout);

/*
Niall Carrick
I acknowledge the DCU Academic Integrity Policy
 */
