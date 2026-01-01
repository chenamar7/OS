/* Hen Amar 318850518 */
#include <stdio.h>  
#include <unistd.h>   
#include <sys/wait.h> 
#include <sys/types.h>
#include <stdlib.h>

#define NUM_GLADIATORS 4
// Main function to create gladiator processes and wait for their completion
int main(){
    char* gladiator_names[NUM_GLADIATORS] = {"Maximus", "Lucius", "Commodus", "Spartacus"};
    char* gladiator_files[NUM_GLADIATORS] = {"1", "2", "3", "4"};
    pid_t gladiator_pids[NUM_GLADIATORS];
    // Create gladiator processes
    for (int i = 0; i < NUM_GLADIATORS; i++){
        gladiator_pids[i] = fork();
        if (gladiator_pids[i] < 0){
            perror("Fork failed");
            exit(1);
        }
        // Child process 
        else if (gladiator_pids[i] == 0){
            execl("./gladiator", "gladiator", gladiator_files[i] , NULL);
            perror("execl failed");
            exit(1);
        }
    }
    int pid;
    // Parent process waits for all gladiator processes to finish
    for (int i = 0; i < NUM_GLADIATORS; i++){
        int status;
        if (gladiator_pids[i] > 0){
                pid = wait(&status);
        }
    }
    //Find the winning gladiator - the one that exited last
    int winningGladiator=0;
    while (pid != gladiator_pids[winningGladiator]){
        winningGladiator++;
    }
    // Print the winner
    printf("The gods have spoken, the winner of the tournament is %s!\n", gladiator_names[winningGladiator]);
    return 0;
}