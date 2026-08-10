```

  ___| _)                 |        ___|  |          | | 
\___ \  | __ `__ \  __ \  |  _ \ \___ \  __ \   _ \ | | 
      | | |   |   | |   | |  __/       | | | |  __/ | | 
_____/ _|_|  _|  _| .__/ _|\___| _____/ _| |_|\___|_|_| 
                   _|

```


- A custom linux shell programmed in C for the the module CSC1021 - Operating Systems



# Project Specification

- The shell must support the following internal commands:
```
    cd  - change the current default directory. If the argument is not present, report the current directory. If the directory does not exist an appropriate error should be reported. This command should also change the PWD environment variable.

    clr - clear the screen (via clear command).

    dir  - list the contents of directory (via ls -al <directory>)

    environ - list all the environment strings

    echo  - echo  on the display followed by a new line (multiple spaces/tabs may be reduced to a single space)

    help - display a basic user manual using the ‘more’ filter.  

    pause - pause operation of the shell until 'Enter' is pressed

    quit - quit the shell
```


- The shell environment should contain shell= /simpleshell where /simpleshell is the full path for the shell executable (not a hardwired path back to your directory, but the one from which it was executed). 

### Other Commands
```
All other command line input is interpreted as program invocation which should be done by the shell forking and execing* the programs as its own child processes. The programs should be executed with an environment that contains the entry: parent= /simpleshell where /simpleshell is as described in the paragraph above.
* see man execv
```
### Batch Mode
```
The shell must be able to take its command line input from a file. i.e. if the shell is invoked with a command line argument:

./simpleshell batchfile

then batchfile is assumed to contain a set of command lines for the shell to process. When the end-of -file is reached, the shell should exit. Obviously, if the shell is invoked without a command line argument it solicits input from the user via a prompt on the display.
```

### I/O Redirection
```
The shell must support i/o-redirection on either or both stdin and/or stdout. i.e. the command line:

programname arg1 arg2 < inputfile > outputfile

will execute the program programname with arguments arg1 and arg2, the stdin FILE stream replaced by inputfile and the stdout FILE stream replaced by outputfile.

stdout redirection should also be possible for the internal commands: dir, environ, echo, and help.

With output redirection, if the redirection character is > then the outputfile is created if it does not exist and truncated if it does. If the redirection token is >> then outputfile is created if it does not exist and appended to if it does.
```
### Background Execution

```

The shell must support background execution of programs. This does not need to be implemented for internal commands but it should be implemented for "Other Commands". An ampersand , or & character, at the end of the command line indicates that the shell should return to the command line prompt immediately after launching that program whilst it continues to run in the background.

```