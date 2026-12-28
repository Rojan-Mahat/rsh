#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#include "../include/shell.h"

int run_command(int argc ,char* argv[]){
    if(argc < 1){
        char msg[] = "rsh: runner: bad argument\n";
        write(2, msg, sizeof(msg) - 1);
        return 1;
    }

    pid_t pid = fork();

    if(pid < 0){
        char msg[] = "rsh: runner: fork failed\n";
        write(2, msg, sizeof(msg) - 1);
        return 1;
    }

    if(pid == 0){
        execvp(argv[0] , argv);

        char msg[] = "rsh: runner: failed to execute command\n";
        write(2, msg, sizeof(msg) - 1);

        _exit(127);
    }

    if(pid > 0){
        int status;
        pid_t wait_pid = waitpid(pid, &status , 0);

        if(wait_pid < 0){
            char msg[] = "rsh: runner: waitpid failed\n";
            write(2, msg , sizeof(msg)-1);
            return 1;
        }

        if(WIFEXITED(status)){
            int exit_code = WEXITSTATUS(status);
            return exit_code;
        }
        
        if(WIFSIGNALED(status)){
            int signal_number = WTERMSIG(status);
            return 128 + signal_number;
        }
    }

    return 0;
}
