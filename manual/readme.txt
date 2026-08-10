------------------------------------------------------------------------------------------------------------------------------------


  ___| _)                 |        ___|  |          | | 
\___ \  | __ `__ \  __ \  |  _ \ \___ \  __ \   _ \ | | 
      | | |   |   | |   | |  __/       | | | |  __/ | | 
_____/ _|_|  _|  _| .__/ _|\___| _____/ _| |_|\___|_|_| 
                   _|

Overview of internal custom command and basic operation of CSC1021 Simple Shell

------------------------------------------------------------------------------------------------------------------------------------

# I/O Redirection

The Simpleshell program can redirect the standard output of programs run to a file or redirect a file to standard input of a command.

SYNOPSIS
    programname arg1 arg2 < inputfile > outputfile


If the redirection character is > then the outputfile is created if it does not exist and truncated if it does. 
If the redirection token is >> then outputfile is created if it does not exist and appended to if it does.

If the redirection character is < then the standard input of a program will be taken from an inputfile.

Output redirection is available for the following internal commands: 
    - help
    - environ
    - echo
    - dir

------------------------------------------------------------------------------------------------------------------------------------

# Program Environment

Environment variables are key-value pairs used by the shell to get and store information about the environment.
The Simpleshell program sets the following Environment variables:
    - SHELL - The path of the Simpleshell executable
    - PARENT - The path of the Simpleshell executable, used only in forked child programs
    - PWD - The path of the current working directory of the shell

------------------------------------------------------------------------------------------------------------------------------------

# Background Execution

If a & character is appended at the end of a command, the following program will be run in the background of the shell process,
the shell will not wait until the execution of this command is completed before prompting the user for futher commands and executing
said commands.

------------------------------------------------------------------------------------------------------------------------------------


# Custom Commands

    NAME
        cd
    SYNOPSIS
        cd [DIRECTORY]
    DESCRIPTION
        Changes the current working directory of the shell.
        Local directories or absolute directories can be passed.
        The ~ character can be used as a shortcut for the HOME directory of your system.
    EXAMPLES
        Change to the Documents folder under the home directory.
            
            cd ~/Documents/

        Change to an absolute directory.
            cd /home/SAMPLEUSER/Documents/

------------------------------------------------------------------------------------------------------------------------------------

    NAME
       dir 
    SYNOPSIS
        dir 
    DESCRIPTION
        Shows all files in the current directory including hidden files, in a list format.

------------------------------------------------------------------------------------------------------------------------------------

    NAME
       environ 
    SYNOPSIS
        environ
    DESCRIPTION
        Lists all the environment strings of the system

------------------------------------------------------------------------------------------------------------------------------------

    NAME
       echo 
    SYNOPSIS
        echo [MESSAGE]
    DESCRIPTION
        Outputs the entered message to standard output with a newline added to the end.

------------------------------------------------------------------------------------------------------------------------------------

    NAME
       quit 
    SYNOPSIS
        quit
    DESCRIPTION
       Quits the shell program

------------------------------------------------------------------------------------------------------------------------------------

    NAME
        pause
    SYNOPSIS
        pause
    DESCRIPTION
        Pauses operation of the shell until 'Enter' is pressed.

------------------------------------------------------------------------------------------------------------------------------------

    NAME
        help
    SYNOPSIS
        help
    DESCRIPTION
        Display a basic user manual for the shell using the ‘more’ filter.  

------------------------------------------------------------------------------------------------------------------------------------


© Niall Carrick 2026
