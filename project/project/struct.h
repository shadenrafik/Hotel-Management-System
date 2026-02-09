#ifndef STRUCTS_H
#define STRUCTS_H

typedef struct {

    char reservation_id[20];

    char room_number[10];

    char status[15];

    char customer_name[50];

    char national_id[15];

    int nights;

    char check_in_date[11];

    char email[50];

    char mobile[15];

    char category[20];

    long id;

} Reservation;



typedef struct {

    char username[50];

    char password[50];

} User;



typedef struct {

    char room_number[10];

    char status[15];

    char category[20];

    double rate;

} Room;



typedef struct {

    int day;

    int month;

    int year;

} Date;

#endif // STRUCTS_H