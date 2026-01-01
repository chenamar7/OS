#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int getOppDamage(int oppNum){
    int heatlh, damage, opp1, opp2, opp3;
    FILE *fp;
    char filename[10];
    sprintf(filename, "G%d.txt", oppNum);
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return -1;
    }
    fscanf(fp, "%d,%d,%d,%d,%d", &heatlh, &damage, &opp1, &opp2, &opp3);
    fclose(fp);
    return damage;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <gladiator_number>\n", argv[0]);
        return 1;
    }
    int myHealth, myDamage, opp1, opp2, opp3;
    int myNum = atoi(argv[1]);
    char myFile[10];
    sprintf(myFile, "G%d.txt", myNum);
    FILE *fp;
    fp = fopen(myFile, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return -1;
    }
    fscanf(fp, "%d,%d,%d,%d,%d", &myHealth, &myDamage, &opp1, &opp2, &opp3);
    fclose(fp);

    char logFile[15];
    sprintf(logFile, "G%d_log.txt", myNum);
    fp = fopen(logFile, "w");
    if (fp == NULL) {
        perror("Error opening file");
        return -1;
    }

    fprintf(fp, "Gladiator process started. %d: \n", getpid());
    int num = 0;
    int oppDamage;
    int currentOpp;
    while (myHealth > 0) {
        if (num == 0) {
            oppDamage = getOppDamage(opp1);
            if (oppDamage == -1) {
                fclose(fp);
                return -1;
            }
            currentOpp = opp1;
        }
        else if (num == 1) {
            oppDamage = getOppDamage(opp2);
            if (oppDamage == -1) {
                fclose(fp);
                return -1;
            }
            currentOpp = opp2;
        }
        else if (num == 2) {
            oppDamage = getOppDamage(opp3);
            if (oppDamage == -1) {
                fclose(fp);
                return -1;
            }
            currentOpp = opp3;
        }
        fprintf(fp, "Facing opponent %d... Taking %d damage\n", currentOpp,oppDamage);
        myHealth -= oppDamage;
        if (myHealth > 0){
        fprintf(fp, "Are you not entertained? Remaining health: %d\n", myHealth);
        }
        num = (num + 1) % 3;
    }
    fprintf(fp, "The gladiator has fallen... Final health: %d\n", myHealth);
    fclose(fp);
    exit(0);
}
