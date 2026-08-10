#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_BUFFER 1024    // max line buffer
#define MAX_ARGS 64        // max # args
#define SEPARATORS " \t\n" // token separators

extern char **environ;

// Split up the user's input into arguments based upon passed Seperator string
// and return the length of the arguments
int split_args(char *buf, char **args, char *separators, char *inFile,
               char *outFile) {
    int nextIsOutFile = 0;
    int nextIsInFile = 0;

    int arg_count = 0;
    // Separate passed buffer based on passed string of separators
    char *arg = strtok(buf, separators);
    while (arg != NULL && arg_count < MAX_ARGS) {
        // Check if user is trying to redirect I/O
        if (strcmp(arg, "<") == 0) {
            nextIsInFile = 1;
        } else if (strcmp(arg, ">") == 0) {
            nextIsOutFile = 1;
        } else if (strcmp(arg, ">>") == 0) {
            nextIsOutFile = 2;
        } else if (nextIsOutFile == 1) {
            strcpy(outFile, arg);
            nextIsOutFile = 0;
        } else if (nextIsOutFile == 2) {
            strcpy(outFile, ">");
            strcat(outFile, arg);
            nextIsOutFile = 0;
        } else if (nextIsInFile) {
            strcpy(inFile, arg);
            nextIsInFile = 0;
        } else {
            // If regular arg then add to argument list
            args[arg_count] = arg;
            arg_count++;
        }

        arg = strtok(NULL, separators);
    }

    return arg_count;
}

void syserr(char *msg) // report error code and abort
{
    fprintf(stderr, "%s: %s\n", strerror(errno), msg);
    abort();
}

// Takes in string of filename and checks for marker added earlier to check  if
// Output should be redirected to append to a file or create a file
int appendOrWrite(char *fname) {
    if (fname[0] == '>') {
        fname = fname + 1;
        return 1;
    }
    return 0;
}

// Forks the current program and executes a system call in the forked child
// process
void spawn(char **arg_list, char *inFile, char *outFile, int dont_wait) {
    pid_t child_pid;
    int status;

    char *program = arg_list[0];

    /* Duplicate this process.  */
    child_pid = fork();
    switch (child_pid) {
    case -1:
        /* This is the parent process.  */
        syserr("fork");
    case 0:
        // Set parent environment variable to location of the shell executable
        setenv("PARENT", getenv("SHELL"), 1);
        // Manage I/O Redirection

        // Redirect stdout to given output file if file is provided
        if (outFile != NULL && strcmp(outFile, "") != 0) {
            if (appendOrWrite(outFile)) {
                outFile = outFile + 1;
                if (!freopen(outFile, "a", stdout)) {
                    // If file cannot be written to then raise error
                    syserr(outFile);
                }
            } else {
                if (!freopen(outFile, "w", stdout)) {
                    // If file cannot be written to then raise error
                    syserr(outFile);
                }
            }
        }

        // Redirect input file to stdin if file is provided
        if (inFile != NULL && strcmp(inFile, "") != 0) {

            if (freopen(inFile, "r", stdin) == NULL) {
                // If input file not found than report stderr and abort forked
                // program
                syserr(inFile);
            }
        }

        /* Now execute PROGRAM, searching for it in the path.  */
        execvp(program, arg_list);
        syserr(program);
        abort();
    default: // parent
        if (!dont_wait)
            waitpid(child_pid, &status, WUNTRACED);
    }
}

// Implements the cd command, changes the working directory according to passed
// argument
void change_directory(char **args) {
    // If no argument passed to cd then print working directory
    if (args[1] == NULL) {
        char *arg_list[] = {"pwd", NULL};
        spawn(arg_list, NULL, NULL, 0);
    } else {
        // Initialise empty directory buffer
        char *dir_buf = malloc(MAX_BUFFER);
        strcpy(dir_buf, "");

        // Check if local directory or absolute dir passed
        // If local then get current working directory and append / to it
        if (args[1][0] != '/') {
            getcwd(dir_buf, MAX_BUFFER);

            strcat(dir_buf, "/");
        }
        strcat(dir_buf, args[1]);

        // If directory exists then change working directory
        if (chdir(dir_buf) == 0) {
            setenv("PWD", dir_buf, 1);
        } else {
            // If directory does not exist then print standard error
            fprintf(stderr, "%s: %s\n", strerror(errno), dir_buf);
        }

        // Clear used memory
        dir_buf = NULL;
        free(dir_buf);
    }
}

// Replaces a ~ character with the home directory variable in passed arguments
void home_shortcut(char **args, int arg_count) {
    for (int i = 0; i < arg_count; i++) {
        if (args[i][0] == '~') {
            char *tempStr = malloc(MAX_BUFFER);
            strcat(tempStr, getenv("HOME"));

            // Remove first char ~ from arg
            args[i]++;

            strcat(tempStr, args[i]);

            strcpy(args[i], tempStr);
            free(tempStr);
        }
    }
}

// Redirect stdout to passed file descriptor and return copy of orignal stdout
// descriptor
int redirect_stdout(int newStdout) {
    int saved_stdout = dup(STDOUT_FILENO);

    dup2(newStdout, STDOUT_FILENO);

    return saved_stdout;
}

// Take in a string and return file descriptor for dup2 to redirect stoud to
// if empty val passed then return 0
int manage_output_redirect(char *outFile) {
    int file_desc;
    if (outFile != NULL && strcmp(outFile, "") != 0) {
        if (appendOrWrite(outFile)) {
            outFile = outFile + 1;
            file_desc = open(outFile, O_WRONLY | O_APPEND);
            // If file does not exist then create file
            if (file_desc < 0) {
                file_desc = open(outFile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            }
        } else {
            file_desc = open(outFile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        }

        if (file_desc < 0) {
            // If file cannot be opened then print error message
            fprintf(stderr, "%s: %s\n", strerror(errno), outFile);
        }

        // Keep copy of file descriptor for stdout
        return file_desc;
    }
    return 0;
}

// Will print all environment variables
void print_environs(char *outFile) {
    // Manage output redirection
    int redir_desc, stdout_desc;
    redir_desc = manage_output_redirect(outFile);
    if (redir_desc) {
        stdout_desc = redirect_stdout(redir_desc);
    }

    // Print all environment variables
    int i;
    for (i = 0; environ[i] != NULL; i++)
        fprintf(stdout, "%s\n", environ[i]);

    // Redirect output to stdout and close opened connection to output file
    if (redir_desc) {
        redirect_stdout(stdout_desc);
        close(redir_desc);
    }
}

// Custom echo command
void echo(char **args, int arg_count, char *outFile) {
    // Manage output redirection
    int redir_desc, stdout_desc;
    redir_desc = manage_output_redirect(outFile);
    if (redir_desc) {
        stdout_desc = redirect_stdout(redir_desc);
    }

    for (int i = 1; i < arg_count; i++) {
        // Create temp string and add space afterwards
        char *tmp = malloc(MAX_BUFFER);
        strcpy(tmp, args[i]);
        strcat(tmp, " ");

        // Output string
        fputs(tmp, stdout);
    }
    // Print newline character at end
    fputs("\n", stdout);

    // Redirect output to stdout and close opened connection to output file
    if (redir_desc) {
        redirect_stdout(stdout_desc);
        close(redir_desc);
    }
}

// Help command for the shell
void help(char *outFile) {
    // Get path of shell executable
    char path[MAX_BUFFER];
    strcpy(path, getenv("SHELL"));

    // Strip off last two parts of shell path to get root folder of project
    char *args[MAX_ARGS];
    int p_count = split_args(path, args, "/", NULL, NULL);

    // Get absolute path of readme.txt in relation to path of binary
    // executable
    char help_path[MAX_BUFFER];
    strcpy(help_path, "/");

    for (int i = 0; i < p_count - 2; i++) {
        strcat(help_path, args[i]);
        strcat(help_path, "/");
    }

    strcat(help_path, "manual/readme.txt");

    // Open the readme.txt file using the more filte
    char *arg_list[] = {"more", help_path, NULL};
    spawn(arg_list, NULL, outFile, 0);
}

// Pause the operation of the shell until enter is pressed
void pause_shell() {
    while (getchar() != '\n') {
    }
}

// Manages all custom internal commands in the shell
// If the passed arguments were not an internal command then no command will
// be executed and function will return 0
int custom_commands(char **args, int arg_count, char *inFile, char *outFile,
                    int dont_wait) {
    // Run change directory command if cd passed
    if (strcmp(args[0], "cd") == 0) {
        change_directory(args);
        // Clear screen if cls
    } else if (strcmp(args[0], "clr") == 0) {
        char *arg_list[] = {"clear", NULL};
        spawn(arg_list, NULL, NULL, 0);

        // Get all files in list format if dir passed
    } else if (strcmp(args[0], "dir") == 0) {
        char *arg_list[] = {"ls", "-al", NULL};
        spawn(arg_list, inFile, outFile, dont_wait);

        // Print all environment variables if environ command passed
    } else if (strcmp(args[0], "environ") == 0) {
        print_environs(outFile);

        // Custom implementation fo echo command
    } else if (strcmp(args[0], "echo") == 0) {
        echo(args, arg_count, outFile);
        // Custom help command viewing readme.txt through the more filter
    } else if (strcmp(args[0], "help") == 0) {
        help(outFile);
        // Command to pause the shell until Enter key pressed
    } else if (strcmp(args[0], "pause") == 0) {
        pause_shell();
        // Quits and exits the shell
    } else if (strcmp(args[0], "quit") == 0) {
        exit(0);
    } else {
        // No custom command was executed
        return 0;
    }

    // A custom command was executed
    return 1;
}

// Check if there is & at end of line and so if program should run in
// background
int isInBackground(char **args, int arg_count) {
    int dont_wait = 0;
    if (arg_count > 0) {
        char *last_arg = args[arg_count - 1];
        char last_char = last_arg[strlen(last_arg) - 1];

        if (last_char == '&') {
            dont_wait = 1;
            // Remove & from argument list before it is passed to the commands
            if (strlen(last_arg) == 1) {
                args[arg_count - 1] = NULL;
            } else {
                char *tmp = malloc(MAX_BUFFER);
                for (int i = 0; i < strlen(last_arg) - 1; i++) {
                    tmp[i] = last_arg[i];
                }
                strcpy(last_arg, tmp);

                dont_wait = 2;
            }
        }
    }

    return dont_wait;
}
/*
Niall Carrick 
I acknowledge the DCU Academic Integrity Policy
 */
