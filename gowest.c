#include"person.h"
#include<string.h>
#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>

void add_flag(int argc, char** argv, int optind, const char* optarg){
    if(argc - optind != 3){
        fprintf(stderr, "Usage: gowest -a <profession> <name> <age> <phonenumber>\n");
        return;
    }
    
    const char* prof = optarg;
    const char* name = argv[optind++];
    const char* age = argv[optind++];
    const char* phone = argv[optind++];
    
    Person* person = create_person(prof, name, age, phone);
    if(!person){
        fprintf(stderr, "Invalid data!\n");
        return;
    }

    if(add_person(person) == 0){
        printf("Succesfully added:\n");
        print_person(person);
    }
    else{
        fprintf(stderr, "Error while adding new client\n");
    }

    delete_person(person);
}

void edit_flag(int argc, char** argv, int optind, const char* optarg){
    if(argc - optind != 2){
        fprintf(stderr, "Usage: gowest -e <name> <field_to_be_changed> <new_value>\n");
        return;
    }

    const char* name = optarg;
    const char* fieldname = argv[optind++];
    const char* value = argv[optind++];

    int field = 0;
    switch(fieldname[0]){
        case('p'):
            field = 0;
            break;
        case('n'):
            field = 1;
            break;
        case('a'):
            field = 2;
            break;
        case('c'):
            field = 3;
            break;
    }

    edit_person(name, field, value);
}

void delete_flag(int argc, char** argv, int optind, const char* optarg){
    if(argc - optind != 0){
        fprintf(stderr, "Usage: gowest -d <name>\n");
        return;
    }    
    remove_person(optarg);
}

void list_flag(int argc, char** argv, int optind, const char* optarg){
    if(argc - optind == 0){
        // no param
        list_people();
    }
    else if(argc - optind == 1){
        // one param
        list_by_profession(argv[optind]);
    }
    else{
        fprintf(stderr, "Usage: gowest -l [profession]\n");
    }
}

void help_flag(){
    char* message = "Usage:\n"
                    "Add new person:   gowest -a <profession> <name> <age> <phonenumber>\n"
                    "Edit person info: gowest -e <name> <field_to_be_changed> <new_value>\n"
                    "    field can be:\n"
                    "        p - profession\n"
                    "        n - name\n"
                    "        a - age\n"
                    "        c - contact\n"
                    "Delete person:    gowest -d <name>\n"
                    "List:             gowest -l\n";
    printf("%s", message);
}

int main(int argc, char** argv){
    int opt;
    // Argument after parsed flag
    extern char *optarg;
    // Error handling, Index of the parsed flag, The parsed flag (one character)
    extern int opterr, optind, optopt;

    // Mute errors to stderr
    opterr = 0;

    // ':' == requires argument
    // starting the options string with ':' will send ':' on "required argument" error (???)
    while((opt = getopt(argc, argv, ":a:e:d:lr:h")) != -1){
        switch (opt)
        {
        case 'a': add_flag(argc, argv, optind, optarg);       break;
        case 'e': edit_flag(argc, argv, optind, optarg);      break;
        case 'd': delete_flag(argc, argv, optind, optarg);    break;
        case 'l': list_flag(argc, argv, optind, optarg);      break;
        case 'h': help_flag();      break;
        case ':':
            fprintf(stderr, "Option -%c requires an operand\n", optopt);
            break;
        case '?':
            fprintf(stderr, "Unrecognized option: '-%c'\n", optopt);
            break;
        default:
            fprintf(stderr, "Invalid usage. See: gowest -h");
            break;
        }
    }
}