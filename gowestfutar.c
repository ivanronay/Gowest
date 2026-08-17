#include "person.h"
#include<fcntl.h>
#include<stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_LETSZAM 32
#define MAX_UZ_HOSSZ 50
#define MIN(value, max) ((value) > (max) ? (max) : (value))

int pipe_p_c1[2];
int pipe_p_c2[2];
int pipe_c1_p[2];
int pipe_c2_p[2];

typedef struct Nevsor{
    int count;
    int transferred;
    const char* profession;
    char names[MAX_LETSZAM][NAME_LENGTH];
} Nevsor;

struct Jarmu{
    int count;
    char names[7][NAME_LENGTH];
};

void list(int count, Nevsor nevsorok[]){
    int file = open(PERSISTENCE_PATH, O_RDWR);
    if(file == -1) return;

    Person* person;
    while(1){
        person = read_person(file);
        if(!person) break;
        for(int i = 0; i < count; i++){
            if(strncmp(person->profession, nevsorok[i].profession, PROFESSION_LENGTH) == 0){
                if(nevsorok[i].count == MAX_LETSZAM - 1) fprintf(stdout, "Túl sok jelentkező\n");
                else {
                    snprintf(nevsorok[i].names[nevsorok[i].count++], NAME_LENGTH, "%s", person->name);
                    break;
                }
            }
        }
        delete_person(person);
    }
    close(file);
}

void maxok(int count, Nevsor nevsorok[], Nevsor** max1, Nevsor** max2){
    if(count == 0){
        *max1 = NULL;
        *max2 = NULL;
        return;
    }

    if(count == 1){
        *max1 = &nevsorok[0];
        *max2 = &nevsorok[0];
        return;
    }

    if(nevsorok[0].count - nevsorok[0].transferred >= nevsorok[1].count - nevsorok[1].transferred){
        *max1 = &nevsorok[0];
        *max2 = &nevsorok[1];
    } else {
        *max1 = &nevsorok[1];
        *max2 = &nevsorok[0];
    }

    for(int i = 2; i < count; i++){
        if(nevsorok[i].count - nevsorok[i].transferred > (*max1)->count - (*max1)->transferred){
            *max2 = *max1;
            *max1 = &nevsorok[i];
        }
        else if(nevsorok[i].count - nevsorok[i].transferred > (*max2)->count - (*max2)->transferred){
            *max2 = &nevsorok[i];
        }
    }
}

void parent_close_pipes(){
    close(pipe_p_c1[0]);
    close(pipe_c1_p[1]);
    close(pipe_p_c2[0]);
    close(pipe_c2_p[1]);
}

void child1_close_pipes(){
    close(pipe_p_c2[0]); close(pipe_p_c2[1]);
    close(pipe_c2_p[0]); close(pipe_c2_p[1]);
    close(pipe_c1_p[0]);
    close(pipe_p_c1[1]);
}

void child2_close_pipes(){
    close(pipe_p_c1[0]); close(pipe_p_c1[1]);
            close(pipe_c1_p[0]); close(pipe_c1_p[1]);
            close(pipe_c2_p[0]);
            close(pipe_p_c2[1]);
}

void gepjarmu_indul(int ammount, int writepipe, int readpipe, Nevsor* max){  
    struct Jarmu jarmu;
    jarmu.count = ammount;
    for(int i = 0; i < ammount; i++){
        strncpy(jarmu.names[i],max->names[max->transferred++], NAME_LENGTH);
    }
    
    write(writepipe, &jarmu, sizeof(jarmu));
    close(writepipe);
    
    char msg[MAX_UZ_HOSSZ];
    read(readpipe, &msg, MAX_UZ_HOSSZ);
    close(readpipe);
    printf("%s\n", msg);
}

void child1_process(){
    // fogad
    struct Jarmu jarmu;
    printf("Szállítás1:\n");
    read(pipe_p_c1[0],&jarmu,sizeof(jarmu));
    close(pipe_p_c1[0]);

    for(int i = 0; i < jarmu.count; i++){
        printf("%s\t",jarmu.names[i]);
    }
    printf("\n");
    fflush(NULL);
    // válaszol
    const char* response = "Kész! Megyek haza, kérem a következőt!";
    write(pipe_c1_p[1], response, strnlen(response,43));
    close(pipe_c1_p[1]);
}

void child2_process(){
    struct Jarmu jarmu;
    printf("Szállítás2:\n");
    read(pipe_p_c2[0],&jarmu,sizeof(jarmu));
    close(pipe_p_c2[0]);
    
    for(int i = 0; i < jarmu.count; i++){
        printf("%s\t",jarmu.names[i]);
    }
    printf("\n");
    fflush(NULL);
    
    const char* response = "Kész! Megyek haza, kérem a következőt!";
    write(pipe_c2_p[1], response, strnlen(response, 43));
}


int main(){
    Nevsor nevsorok[4];
    for(int i = 0; i < 4; i++){
        nevsorok[i].count = 0;
        nevsorok[i].transferred = 0;
    }
    nevsorok[0].profession = "komuves";
    nevsorok[1].profession = "acs";
    nevsorok[2].profession = "burkolo";
    nevsorok[3].profession = "programozo";

    list(4, nevsorok);

    for(int i = 0; i < 4; i++){
        printf("%s : %d\n", nevsorok[i].profession, nevsorok[i].count);
    }

    
    Nevsor* max1;
    Nevsor* max2;
    
    while(1){
        int p = pipe(pipe_p_c1);
        if(p<0) perror("Pipe problems!\n");
        p = pipe(pipe_p_c2);
        if(p<0) perror("Pipe problems!\n");
        p = pipe(pipe_c1_p);
        if(p<0) perror("Pipe problems!\n");
        p = pipe(pipe_c2_p);
        if(p<0) perror("Pipe problems!\n");
        
        maxok(4, nevsorok, &max1, &max2);
        int d1 = max1->count - max1->transferred;
        int d2 = max2->count - max2->transferred;

        if(d1 < 3) {break; printf("Vége\n");}
    
        if(d1 >= 5){
            // biztosan indul egy kisbusz
            pid_t pid = fork();
            if(pid < 0) perror("fork hiba\n");
            else if(pid > 0){
                // parent process
                // lehet hogy auto is megy
                printf("Megy a kisbusz\n");
                gepjarmu_indul(MIN(d1,7), pipe_p_c2[1], pipe_c2_p[0], max1);

                if(d2  >= 3){
                    // kocsi
                    pid_t pid2 = fork();
                    if(pid2 < 0) perror("fork2 hiba\n");
                    else if(pid2 > 0){
                        // parent process
                        parent_close_pipes();
                        printf("Megy a kocsi is\n");
                        gepjarmu_indul(MIN(d2,4), pipe_p_c1[1], pipe_c1_p[0], max2);
                    }
                    else{
                        child1_close_pipes();
                        child1_process();
                        exit(0);
                    }
                }
            }
            else{
                // kisbusz
                child2_close_pipes();
                child2_process();
                exit(0);
            }
            
        }
        else if(d1 >= 3){
            // kocsi
            pid_t pid = fork();
            if(pid < 0) perror("fork3 hiba\n");
            else if(pid > 0){
                printf("Megy a kocsi\n");
                parent_close_pipes();
                gepjarmu_indul(MIN(d1,4), pipe_p_c1[1], pipe_c1_p[0], max1);
            } else {
                child1_close_pipes();
                child1_process();
                exit(0);
            }
        }
    }

    return 0;
}