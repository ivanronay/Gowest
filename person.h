#ifndef PERSON_H
#define PERSON_H

#define PROFESSION_LENGTH 32
#define NAME_LENGTH 32
#define PHONENUMBER_LENGTH 16
#define FULLLENGTH (PROFESSION_LENGTH + NAME_LENGTH + PHONENUMBER_LENGTH + 8)
#define MAXLENGTH 64
#define PERSISTENCE_PATH "database.txt"

typedef struct Person {
    int age;
    char* profession;
    char* name;
    char* phonenumber;
} Person;

Person* create_person(const char* profession, const char* name, const char* age, const char* phonenumber);
void delete_person(Person* person);
void print_person(Person* person);
Person* read_person(int file);
int add_person(Person* person);
int edit_person(const char* name, int field, const char* new_value);
int remove_person(const char* name);
void list_people(void);
void list_by_profession(const char* profession);

#endif