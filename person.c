#include"person.h"
#include<fcntl.h>
#include<unistd.h>
#include<stdlib.h>
#include<string.h>
#include<stdio.h>

// const char* PERSISTANCE_PATH = "database.txt";

Person* create_person(const char* profession, const char* name, const char* age, const char* phonenumber){
    if(!profession){
        fprintf(stderr, "Profession cannot be null");
        return NULL;
    }
    if(!name){
        fprintf(stderr, "Name cannot be null");
        return NULL;
    }
    if(!age){
        fprintf(stderr, "Age cannot be null");
        return NULL;
    }
    if(!phonenumber){
        fprintf(stderr, "Phonenumber cannot be null");
        return NULL;
    }

    Person* person = (Person*) malloc(sizeof(Person));
    if(!person){
        fprintf(stderr, "Failed to allocate Person");
        return NULL;
    }

    size_t sprof = strnlen(profession, PROFESSION_LENGTH) + 1;
    person->profession = (char*) malloc(sprof);
    if(!person->profession) return NULL;
    snprintf(person->profession, sprof, "%s", profession);
    
    size_t sname = strnlen(name, NAME_LENGTH) + 1;
    person->name = (char*) malloc(sname);
    if(!person->name) return NULL;
    snprintf(person->name, sname, "%s", name);
    
    size_t sphone = strnlen(phonenumber, PHONENUMBER_LENGTH) + 1;
    person->phonenumber = (char*) malloc(sphone);
    if(!person->phonenumber) return NULL;
    snprintf(person->phonenumber, sphone, "%s", phonenumber);

    char *endptr;
    person->age = strtol(age, &endptr, 10);
    // ...

    return person;
}

void delete_person(Person* person){
    free(person->name);
    free(person->phonenumber);
    free(person->profession);
    free(person);
}

void print_person(Person* person){
    printf("Profession: %s,  Name: %s,  Age: %d,  Phonenumber: %s\n", person->profession, person->name, person->age, person->phonenumber);
}

int add_person_to_file(Person* person, const char* filename){
    int file = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0777);
    if(file == -1){
        fprintf(stderr, "Error while opening persistance file\n");
        return -1;
    }
    
    char repr[FULLLENGTH];
    snprintf(repr, sizeof(repr), "%s\n%s\n%d\n%s\n", person->profession, person->name, person->age, person->phonenumber);
    write(file, repr, strnlen(repr, sizeof(repr)));
    close(file);
    return 0;
}

int add_person(Person* person){
    return add_person_to_file(person, PERSISTENCE_PATH);
}

int read_line(int file, char* buf, int len){
    char c; int i = 0; int n = 0;
    while(i < len - 1){
        n = read(file, &c, 1);
        // EOF
        if(n == 0){
            buf[i] = '\0';
            return -1;
        }

        // Error
        if( n == -1){
            fprintf(stderr, "Error while reading persistance file\n");
            buf[i] = '\0';
            return -2;
        }

        if(c == '\n'){
            break;
        }

        buf[i++] = c;
    }
    buf[i] = '\0';
    return i;
}

Person* read_person(int file){
    char name[NAME_LENGTH];
    char prof[PROFESSION_LENGTH];
    char phone[PHONENUMBER_LENGTH];
    char age[8];

    int state;
    state = read_line(file, prof, sizeof(prof));
    if(state < 0) return NULL;
    state = read_line(file, name, sizeof(name));
    if(state < 0) return NULL;
    state = read_line(file, age, sizeof(age));
    if(state < 0) return NULL;
    state = read_line(file, phone, sizeof(phone));
    if(state < 0) return NULL;


    return create_person(prof,name, age, phone);
}

int edit_person(const char* name, int field, const char* new_value){
    int file = open(PERSISTENCE_PATH, O_RDWR);
    if(file == -1){
        return -1;
    }

    char *endptr;
    Person* person;
    while(1){
        person = read_person(file);
        if(!person) break;
        if(strncmp(person->name, name, NAME_LENGTH) == 0){
            switch (field) {
                case 0: snprintf(person->profession, PROFESSION_LENGTH, "%s", new_value); break;
                case 1: snprintf(person->name, NAME_LENGTH, "%s", new_value); break;
                case 2: person->age = strtol(new_value, &endptr, 10); break;
                case 3: snprintf(person->phonenumber, PHONENUMBER_LENGTH, "%s", new_value); break;
                default: break;
            }
        }
        add_person_to_file(person, "database.tmp");
        delete_person(person);
    }
    close(file);
    if (rename("database.tmp", PERSISTENCE_PATH) != 0) {
        perror("rename");
        return -1;
    }
    return 0;
}

int remove_person(const char* name){
    int file = open(PERSISTENCE_PATH, O_RDWR);
    if(file == -1){
        return -1;
    }

    char *endptr;
    Person* person;
    while(1){
        person = read_person(file);
        if(!person) break;
        if(strncmp(person->name, name, NAME_LENGTH) != 0){
            add_person_to_file(person, "database.tmp");
        }
        delete_person(person);
    }
    close(file);

    if (rename("database.tmp", PERSISTENCE_PATH) != 0) {
        perror("rename");
        return -1;
    }

    return 0;
}

void list_people(){
    int file = open(PERSISTENCE_PATH, O_RDWR);
    if(file == -1){
        return;
    }

    char *endptr;
    Person* person;
    while(1){
        person = read_person(file);
        if(!person) break;
        print_person(person);
        delete_person(person);
    }
    close(file);
}

void list_by_profession(const char* profession){
    int file = open(PERSISTENCE_PATH, O_RDWR);
    if(file == -1){
        return;
    }

    char *endptr;
    Person* person;
    while(1){
        person = read_person(file);
        if(!person) break;
        if(strncmp(person->profession, profession, NAME_LENGTH) == 0) print_person(person);
        delete_person(person);
    }
    close(file);
}