#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include "struct.h"

#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define BRIGHTYELLOW "\033[38;2;255;255;0"
#define HOTPINK "\033[38;2;255;105;180m"
#define WHITE "\033[37m"
#define PINK "\033[38;2;255;192;203m"
#define BG_RED "\033[41m"
#define BG_GREEN "\033[42m"
#define BG_BLUE "\033[44m"
#define MAX_RESERVATIONS 100
#define MAX_USERS 100
#define USERNAME_LENGTH 50
#define PASSWORD_LENGTH 50
#define MAX_ROOMS 100
#define ROOMS_FILENAME "room.txt"
#define RESERVATION_FILENAME "reservations.txt"
#define USERS_FILENAME "users.txt"

// Function declarations
void updateReservationsFile(Reservation reservations[], int reservationCount);
void returnOption(Room rooms[], int roomCount, Reservation reservations[], int reservationCount);


// Validate name (no numbers or special characters)
char *checkname(char *name) {
    while (1) {
        int valid = 1;
        for (int i = 0; i < strlen(name); i++) {
            if (!isalpha(name[i]) && !isspace(name[i])) {
                valid = 0;
                break;
            }
        }
        if (valid) {
            return name;
        } else {
            printf("%sEnter a valid name (letters and spaces only):%s ", MAGENTA, RESET);
            scanf(" %[^\n]", name);
        }
    }
}
// Validate National ID (14 digits)
char *checknid(char *nid) {
    int valid;
    do {
        valid = 1;
        if (strlen(nid) != 14) {
            valid = 0;
        } else {
            for (int i = 0; i < 14; i++) {
                if (!isdigit(nid[i])) {
                    valid = 0;
                    break;
                }
            }
        }
        if (!valid) {
            printf("%sEnter a valid 14-digit national ID%s: ",MAGENTA,RESET);
            scanf(" %[^\n]", nid);
        }
    } while (!valid);
    return nid;
}

// Validate email format
char *checkemail(char *email) {
    char *at = strchr(email, '@');
    char *dot = strrchr(email, '.');
    while ((!at || !dot) || (at == email) || (*(at + 1) == *dot) || (*(dot + 1) == '\0')) {
        printf("%sEnter a valid email:%s ",MAGENTA,RESET);
        scanf(" %[^\n]", email);
        at = strchr(email, '@');
        dot = strrchr(email, '.');
    }
    return email;
}

// Validate mobile number format (starts with 01 and has 11 digits)
char *checkmn(char *mn) {
    while (1) {
        int valid = 1;
        if (strlen(mn) == 11 && mn[0] == '0' && mn[1] == '1') {
            for (int i = 0; i < 11; i++) {
                if (!isdigit(mn[i])) {
                    valid = 0;
                    break;
                }
            }
            if (valid) {
                return mn;
            }
        }
        printf("%sEnter a valid mobile number:%s ",MAGENTA,RESET);
        scanf(" %[^\n]", mn);
    }
}

int checknights(int is_create) {
    int nights;
    while (1) {
        if (is_create) {
            printf("%sEnter number of nights (must be greater than 0):%s ",MAGENTA,RESET);
        } else {
            printf("Enter number of nights (0 to keep the current value): ");
        }

        if (scanf("%d", &nights) != 1) {
            printf("%sInvalid input. Please enter a valid number.\n%s",RED,RESET);
            while(getchar() != '\n');
        } else {
            if ((is_create && nights > 0) || (!is_create && (nights >= 0))) {
                return nights;
            } else {
                printf("%sInvalid input. Please enter a valid number of nights.\n%s",RED,RESET);
            }
        }
    }
}
// Validate date
Date checkdate(int *d, int *m, int *y) {
    while (1) {
        if (*d >= 1 && *d <= 31 && *m >= 1 && *m <= 12 && (*y >= 2024&&*y<=2026) && !(*y == 2024 && *m == 12 && *d < 30)) {
            break;
        } else {
            printf("%sInvalid date. Please try again.\n%s",BG_RED,RESET);
            printf("%sEnter a valid date (dd mm yyyy):%s ",RED,RESET);
            scanf("%d %d %d", d, m, y);
        }
    }
    Date vDate = {*d, *m, *y};
    return vDate;
    //CHECK IF DATE IS VALID
}

// Functions to load reservations from a file
void parse(char *line, Reservation *res) { // Function to parse a line from the file into Reservation struct
    char *token;

    token = strtok(line, ","); // Splits the line by commas and gets first token
    if (token) strcpy(res->reservation_id, token); // Copies token to reservation_id in Reservation

    token = strtok(NULL, ","); // Gets next token
    if (token) strcpy(res->room_number, token); // Copies token to room_number in Reservation

    token = strtok(NULL, ",");
    if (token) strcpy(res->status, token);

    token = strtok(NULL, ",");
    if (token) strcpy(res->customer_name, token);

    token = strtok(NULL, ",");
    if (token) strcpy(res->national_id, token);

    token = strtok(NULL, ",");
    if (token) res->nights = atoi(token); // Converts token to an integer and assigns it to nights

    token = strtok(NULL, ",");
    if (token) strcpy(res->check_in_date, token);

    token = strtok(NULL, ",");
    if (token) strcpy(res->email, token);

    token = strtok(NULL, ",");
    if (token) strcpy(res->mobile, token);
}
int loadReservations(Reservation reservations[], int *reservationCount)
{
    FILE *file = fopen(RESERVATION_FILENAME, "r");
    if (!file)
    {
        fprintf(stderr, "%sError: Could not open file %s.\n%s",RED, RESERVATION_FILENAME,RESET);
        return 0;
    }

    *reservationCount = 0;
    char line[256];
    while (fgets(line, sizeof(line), file))
    {
        parse(line, &reservations[*reservationCount]);
        (*reservationCount)++;

        // Check if maximum capacity is reached
        if (*reservationCount >= MAX_RESERVATIONS)
        {
            fprintf(stderr, "%sError: Exceeded maximum number of reservations (%d).\n%s",RED, MAX_RESERVATIONS,RESET);
            break;
        }
    }

    fclose(file);
    return 1;
}

// Function to load users from a file
int loadUsers(User users[], int *userCount)
{
    FILE *file = fopen(USERS_FILENAME, "r");
    if (file == NULL)
    {
        fprintf(stderr, "Error: Could not open file %s.\n", USERS_FILENAME);
        return 0;
    }

    *userCount = 0;
    char line[100];
    while (fgets(line, sizeof(line), file))
    {
        char *token = strtok(line, " ");
        if (token)
        {
            strcpy(users[*userCount].username, token);
            token = strtok(NULL, " \n");
            if (token)
            {
                strcpy(users[*userCount].password, token);
                (*userCount)++;
            }
        }
    }

    fclose(file);
    return 1;
}

// Function to  load rooms from a file
int loadRooms(Room rooms[], int *roomCount, int maxRooms)
{
    FILE *file = fopen(ROOMS_FILENAME, "r");
    if (!file)
    {
        fprintf(stderr, "Error: Could not open file %s.\n", ROOMS_FILENAME);
        return 0;
    }

    *roomCount = 0;
    char line[250];
    while (fgets(line, sizeof(line), file))
    {
        if (*roomCount >= maxRooms)
        {
            fprintf(stderr, "Error: Exceeded maximum number of rooms (%d).\n", maxRooms);
            break;
        }

        char *token = strtok(line, " ");
        if (!token)
            continue;
        strncpy(rooms[*roomCount].room_number, token, sizeof(rooms[*roomCount].room_number) - 1);

        token = strtok(NULL, " ");
        if (!token)
            continue;
        strncpy(rooms[*roomCount].status, token, sizeof(rooms[*roomCount].status) - 1);

        token = strtok(NULL, " ");
        if (!token)
            continue;
        strncpy(rooms[*roomCount].category, token, sizeof(rooms[*roomCount].category) - 1);

        token = strtok(NULL, " ");
        if (!token)
            continue;
        rooms[*roomCount].rate = atof(token);

        (*roomCount)++;
    }

    fclose(file);
    return 1;
}

// Validate room category
char *validateCategory(char *category) {
    while (1) {
        if (_stricmp(category, "Sea View") == 0 || _stricmp(category, "SeaView") == 0) {
            strcpy(category, "SeaView");
            return category;
        } else if (_stricmp(category, "Lake View") == 0 || _stricmp(category, "LakeView") == 0 || _stricmp(category, "lake view") == 0) {
            strcpy(category, "LakeView");
            return category;
        } else if (_stricmp(category, "Garden View") == 0 || _stricmp(category, "GardenView") == 0) {
            strcpy(category, "GardenView");
            return category;
        } else {
            printf("Invalid category. Please enter a valid category (Sea View, Lake View, Garden View): ");
            scanf(" %[^\n]", category);
        }
    }
}
// Function to handle room reservations
void updatestatus(char *room_number) {
    FILE *file = fopen(ROOMS_FILENAME, "r");
    if (file == NULL) {
        printf("Error: Could not open Room.txt for reading.\n");
        return;
    }

    Room rooms[300];
    int count = 0;
    while (fscanf(file, "%s %s %s %lf", rooms[count].room_number, rooms[count].status, rooms[count].category, &rooms[count].rate) == 4) {
        count++;
    }
    fclose(file);

    for (int i = 0; i < count; i++) {
        if (strcmp(rooms[i].room_number, room_number) == 0) {
            strcpy(rooms[i].status, "Reserved");
            break;
        }
    }

    file = fopen(ROOMS_FILENAME, "w");
    if (file == NULL) {
        printf("Error: Could not open Room.txt for writing.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %s %s %.2lf\n", rooms[i].room_number, rooms[i].status, rooms[i].category, rooms[i].rate);
    }
    fclose(file);
}


// Assign room to the reservation based on category
int assignroom(char *category, Reservation *res)
{
    while (1)
    {
        FILE *file = fopen(ROOMS_FILENAME, "r");
        if (file == NULL)
        {
            printf("Error: Could not open Room.txt.\n");
            return -1;
        }

        Room room;
        int found = 0;
        while (fscanf(file, "%s %s %s %lf", room.room_number, room.status, room.category, &room.rate) == 4)
        {
            if (strcmp(room.category, category) == 0 && strcmp(room.status, "Available") == 0)
            {
                strcpy(res->room_number, room.room_number);
                found = 1;
                break;
            }
        }
        fclose(file);

        if (found)
        {
            updatestatus(res->room_number);
            return 1;
        }
        else
        {
            printf("No available rooms in category '%s'. Please enter another category: ", category);
            scanf(" %[^\n]", category);
            strcpy(category, validateCategory(category));
    }
  }
}


int uniqueid() {
    FILE *file = fopen(RESERVATION_FILENAME, "r");
    int max_id = 143256; // Default starting ID
    if (file != NULL) {
        char id_str[10];
        while (fscanf(file, "%9[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*d,%*[^,],%*[^,],%*s", id_str) == 1) {
            int id = atoi(id_str);
            if (id > max_id) {
                max_id = id;
            }
        }
        fclose(file);
    }
    return (max_id + 1);
}

// Store reservation details to file
void store_reservation(Reservation *res, Date din, char *status) {
    FILE *file = fopen(RESERVATION_FILENAME, "a");
    if (file == NULL) {
        printf("Error: Could not open Reservation.txt for appending.\n");
        return;
    }
    fprintf(file, "%d,%s,%s,%s,%s,%d,%02d-%02d-%04d,%s,%s\n",
            res->id, res->room_number, status, res->customer_name, res->national_id,
            res->nights, din.day, din.month, din.year, res->email, res->mobile);
    fclose(file);
    printf("%sReservation saved successfully!\n%s",GREEN,RESET);
}

// Create a new reservation
void create_reservation(Reservation *res, Date *din) {
    printf("%sEnter customer name:%s ",MAGENTA,RESET);
    scanf(" %[^\n]", res->customer_name);
    strcpy(res->customer_name, checkname(res->customer_name));

    printf("%sEnter national ID:%s ",MAGENTA,RESET);
    scanf("%s", res->national_id);
    strcpy(res->national_id, checknid(res->national_id));

    printf("%sEnter email:%s ",MAGENTA,RESET);
    scanf(" %[^\n]", res->email);
    strcpy(res->email, checkemail(res->email));

    printf("%sEnter mobile number:%s ",MAGENTA,RESET);
    scanf(" %[^\n]", res->mobile);
    strcpy(res->mobile, checkmn(res->mobile));

    printf("%sEnter your check-in date (dd mm yyyy):%s ",MAGENTA,RESET);
    int day, month, year;
    scanf("%d %d %d", &day, &month, &year);
    *din = checkdate(&day, &month, &year);

    res->nights=checknights(1);

    printf("%sChoose room category (SeaView, LakeView, or GardenView):%s ",MAGENTA,RESET);
    scanf(" %[^\n]", res->category);
    strcpy(res->category, validateCategory(res->category));

    int room_number = assignroom(res->category, res);
    if (room_number != -1) {
        res->id = uniqueid();
        store_reservation(res, *din, "unconfirmed");
        printf("%sRoom %s is successfully assigned\n%s",GREEN, res->room_number,RESET);
        printf("Your ID is %d\n", res->id);
        return;
    } else {
        printf("Error, no available rooms found after multiple attempts.\n");
    }
    return;
}

void checkInReservation(const char *reservation_id, Reservation reservations[], int reservationCount) {
    // Search for the reservation ID and update its status
    int found = 0;
    for (int i = 0; i < reservationCount; i++) {
        if (strcmp(reservations[i].reservation_id, reservation_id) == 0)
        {
            if (strcmp(reservations[i].status, "unconfirmed") == 0)
            {
                strcpy(reservations[i].status, "confirmed");
                printf("%sReservation ID %s has been confirmed. \n%s",GREEN, reservation_id,RESET);
                found = 1;
            }
            else
            {
                printf("%sReservation ID %s is already confirmed.\n%s", GREEN,reservation_id,RESET);
                return;
            }
            break;
        }
    }

    if (!found)
    {
        printf("%sError: Reservation ID %s not found.\n%s",RED, reservation_id,RESET);
        return;
    }

    // Write the updated reservations back to the file
    updateReservationsFile(reservations, reservationCount);
}

// Function to handle checkout
void updateRoomStatus(const char *room_number, Room rooms[], int roomCount) {
    for (int i = 0; i < roomCount; i++) {
        if (strcmp(rooms[i].room_number, room_number) == 0) {
            strcpy(rooms[i].status, "Available");
            break;
        }
    }
}

double calculateBill(int nights, const char *room_number, Room rooms[], int roomCount) {
    double rate = 0.0;
    for (int i = 0; i < roomCount; i++) {
        if (strcmp(rooms[i].room_number, room_number) == 0) {
            rate = rooms[i].rate;
            break;
        }
    }
    if (rate == 0.0) {
        printf("%sError: Room number %s not found.\n%s",RED, room_number,RESET);
        return -1.0; // Return an error value if room number is not found
    }
    return nights * rate;
}
void removeReservation(int reservationIndex, Reservation reservations[], int *reservationCount) {
    for (int i = reservationIndex; i < *reservationCount - 1; i++) {
        reservations[i] = reservations[i + 1];
    }
    (*reservationCount)--;
}

void updateReservationsFile(Reservation reservations[], int reservationCount) {
    FILE *resFile = fopen(RESERVATION_FILENAME, "w");
    if (!resFile) {
        printf("Error: Could not open reservation file for writing.\n");
        return;
    }
    for (int i = 0; i < reservationCount; i++) {
        fprintf(resFile, "%s,%s,%s,%s,%s,%d,%s,%s,%s",
                reservations[i].reservation_id,
                reservations[i].room_number,
                reservations[i].status,
                reservations[i].customer_name,
                reservations[i].national_id,
                reservations[i].nights,
                reservations[i].check_in_date,
                reservations[i].email,
                reservations[i].mobile );
    }
    fclose(resFile);
}

void updateRoomsFile(Room rooms[], int roomCount) {
    FILE *roomFile = fopen(ROOMS_FILENAME, "w");
    if (!roomFile) {
        printf("Error: Could not open room file for writing.\n");
        return;
    }
    for (int i = 0; i < roomCount; i++) {
        fprintf(roomFile, "%s %s %s %.2f\n",
                rooms[i].room_number,
                rooms[i].status,
                rooms[i].category,
                rooms[i].rate);
    }
    fclose(roomFile);
}

void checkout(const char *reservation_id, Reservation reservations[], int *reservationCount, Room rooms[], int roomCount) {
     int reservationIndex = -1;
    for (int i = 0; i < *reservationCount; i++) {
        if (strcmp(reservations[i].reservation_id,reservation_id) == 0 && strcmp(reservations[i].status, "confirmed")==0 ) {
            reservationIndex = i;
            break;
        }
        else if (strcmp(reservations[i].reservation_id,reservation_id) == 0 && strcmp(reservations[i].status, "unconfirmed")==0)
        {
            reservationIndex = i;
            printf("Not confirmed \n");
            return;
        }

    }

    if (reservationIndex == -1) {
        printf("Error: Reservation ID %s not found.\n", reservation_id);
        return;
    }

    // Calculate the bill
    int nights = reservations[reservationIndex].nights;
    double bill = calculateBill(nights, reservations[reservationIndex].room_number, rooms, roomCount);
    printf("%s Total bill for reservation ID %s: $%.2f\n%s",BRIGHTYELLOW, reservation_id, bill,RESET);

    // Update room status
    updateRoomStatus(reservations[reservationIndex].room_number, rooms, roomCount);

    // Remove the reservation
    removeReservation(reservationIndex, reservations, reservationCount);

    // Update the reservations file
    updateReservationsFile(reservations, *reservationCount);

    // Update the rooms file
    updateRoomsFile(rooms, roomCount);

    printf("%sCheckout completed successfully for reservation ID %s.\n%s",GREEN, reservation_id,RESET);
}

void cancel_reservation() {
    int q, found = 0, search_id;
    char search_room[20];
    Reservation res;
    FILE *file = fopen(RESERVATION_FILENAME, "r");
    if (file == NULL) {
        printf("Error: Could not open Reservation.txt for reading.\n");
        return;
    }

    printf("%sChoose an option to cancel reservation:\n1. Enter your ID\n2. Enter your Room Number: %s",CYAN,RESET);
    scanf("%d", &q);

    if (q == 1) {
        printf("%sEnter your reservation ID:%s ",MAGENTA,RESET);
        scanf("%d", &search_id);
    } else if (q == 2) {
        printf("%sEnter your Room Number:%s ",MAGENTA,RESET);
        scanf("%s", search_room);
    } else {
        printf("%sInvalid choice.\n%s",RED,RESET);
        fclose(file);
        return;
    }

    Reservation reservations[100];
    int count = 0;

    while (fscanf(file, "%ld,%[^,],%[^,],%[^,],%14[^,],%d,%[^,],%[^,],%s",
                  &res.id, res.room_number, res.status, res.customer_name, res.national_id,
                  &res.nights, res.check_in_date, res.email, res.mobile) == 9) {
        reservations[count++] = res;
    }
    fclose(file);

    for (int i = 0; i < count; i++) {
        if ((q == 1 && reservations[i].id == search_id) ||
            (q == 2 && strcmp(reservations[i].room_number, search_room) == 0)) {

            if (strcmp(reservations[i].status, "Confirmed") == 0) {
                printf("%sReservation cannot be canceled as its status is 'Confirmed'.\n%s",GREEN,RESET);
                return;
            }

            found = 1;
            printf("%s\nReservation found!\n%s",BG_GREEN,RESET);
            printf("%sReservation Details:\n%s",BRIGHTYELLOW,RESET);
            printf("%sID:%s %ld\n%sRoom Number:%s %s\n%sName:%s %s\n%sNational ID:%s %s\n"
                   "%sNights:%s %d\n%sEmail:%s %s\n%sMobile:%s %s\n",PINK,RESET,
                   reservations[i].id,PINK,RESET, reservations[i].room_number,PINK,RESET,
                   reservations[i].customer_name,PINK,RESET, reservations[i].national_id,PINK,RESET,
                   reservations[i].nights,PINK,RESET, reservations[i].email,PINK,RESET,
                   reservations[i].mobile);

            printf("%sAre you sure you want to cancel this reservation?%s (%syes%s/%sno%s):",BLUE,RESET,BG_GREEN,RESET,BG_RED,RESET);
            char confirm[4];
            scanf("%s", confirm);
            if (strcmp(confirm, "yes") != 0) {
                printf("%sCancellation aborted.\n%s",GREEN,RESET);
                return;
            }

            // Remove the reservation from the array
            for (int j = i; j < count - 1; j++) {
                reservations[j] = reservations[j + 1];
            }
            count--;

            // Update the room status to "Available"
            FILE *room_file = fopen(ROOMS_FILENAME, "r+");
            if (room_file == NULL) {
                printf("Error: Could not open Room.txt for reading.\n");
                return;
            }

            Room rooms[300];
            int room_count = 0;
            while (fscanf(room_file, "%s %s %s %lf", rooms[room_count].room_number, rooms[room_count].status, rooms[room_count].category, &rooms[room_count].rate) == 4) {
                room_count++;
            }

            for (int k = 0; k < room_count; k++) {
                if (strcmp(rooms[k].room_number, res.room_number) == 0) {
                    strcpy(rooms[k].status, "Available");
                    break;
                }
            }

            freopen(ROOMS_FILENAME, "w", room_file);
            for (int k = 0; k < room_count; k++) {
                fprintf(room_file, "%s %s %s %.2lf\n", rooms[k].room_number, rooms[k].status, rooms[k].category, rooms[k].rate);
            }
            fclose(room_file);

            printf("%sReservation canceled successfully!\n%s",GREEN,RESET);
            break;
        }
    }

    if (!found) {
        printf("%sReservation with the given ID or Room Number not found.\n%s",RED,RESET);
        return;
    }

    // Writing updated reservations back to the file
    FILE *file_out = fopen(RESERVATION_FILENAME, "w");
    if (file_out == NULL) {
        printf("Error: Could not open Reservation.txt for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file_out, "%d,%s,%s,%s,%s,%d,%s,%s,%s\n",
                reservations[i].id, reservations[i].room_number, reservations[i].status,
                reservations[i].customer_name, reservations[i].national_id,
                reservations[i].nights, reservations[i].check_in_date,
                reservations[i].email, reservations[i].mobile);
    }
    fclose(file_out);
}



// Function to check room availability
void checkRoomAvailability(Room rooms[], int roomCount) {
    printf("%sCheck Room Availability selected.\n%s",BG_GREEN,RESET);
    int found = 0;

    for (int i = 0; i < roomCount; i++) {
        if (strcmp(rooms[i].status, "Available") == 0) {
            printf("%sRoom Number:%s %s %s Category:%s %s %s Price:%s %.2f \n",PINK,RESET, rooms[i].room_number,PINK,RESET, rooms[i].category,PINK,RESET, rooms[i].rate);
            found = 1;
        }
    }

    if (!found) {
        printf("%sNo available rooms at the moment.\n%s",RED,RESET);
    }
}

// Function to view customer details
void viewCustomerDetails() {
    printf("%sView Customer Details selected.\n%s",BG_GREEN,RESET);
    char input[20]; // Stores 20 spaces for the user's input
    printf("%sEnter Reservation ID or room number: \n%s",MAGENTA,RESET);
    scanf("%s", input); // Takes input string from the user

    Reservation reservations[MAX_RESERVATIONS];
    int reservationCount;

    if (!loadReservations(reservations, &reservationCount)) {
        printf("%sError:%s %sCould not load reservations.\n%s",BG_RED,RESET,RED,RESET);
        return;
    }

    int found = 0; // Flag to validate if user details found in file
    for (int i = 0; i < reservationCount; i++) {
        if (strcmp(reservations[i].reservation_id, input) == 0 || strcmp(reservations[i].room_number, input) == 0) {
            printf("%sCustomer Details:%s\n%sReservation ID:%s %s\n%sRoom Number:%s %s\n%sStatus:%s %s\n%sCustomer Name:%s %s\n%sNational ID:%s %s\n%sNights:%s %d\n%sCheck-in Date:%s %s\n%sEmail:%s %s\n%sMobile:%s %s\n",
               BRIGHTYELLOW,RESET,PINK,RESET,reservations[i].reservation_id,PINK,RESET, reservations[i].room_number,PINK,RESET, reservations[i].status,PINK,RESET,
               reservations[i].customer_name,PINK,RESET, reservations[i].national_id,PINK,RESET, reservations[i].nights,PINK,RESET,
               reservations[i].check_in_date,PINK,RESET, reservations[i].email,PINK,RESET, reservations[i].mobile);
            found = 1; // Sets flag to one if input found
            break; // Exits loop
        }
    }

    if (!found) printf("%sNo details found for this input.\n%s",RED,RESET); // Not found
}


// Edit an existing reservation
void edit_reservation() {
    int q, found = 0, search_id;
    char search_room[20];
    Reservation res;
    FILE *file = fopen(RESERVATION_FILENAME, "r");
    if (file == NULL) {
        printf("Error: Could not open Reservation.txt for reading.\n");
        return;
    }

    printf("%sChoose an option to edit reservation:\n1. Enter your ID\n2. Enter your Room Number:%s ",CYAN,RESET);
    scanf("%d", &q);

    if (q == 1) {
        printf("%sEnter your reservation ID: %s",MAGENTA,RESET);
        scanf("%d", &search_id);
    } else if (q == 2) {
        printf("%sEnter your Room Number:%s ",MAGENTA,RESET);
        scanf("%s", search_room);
    } else {
        printf("%sInvalid choice.\n%s",RED,RESET);
        fclose(file);
        return;
    }

    Reservation reservations[100];
    int count = 0;


    while (fscanf(file, "%d,%[^,],%[^,],%[^,],%14[^,],%d,%[^,],%[^,],%s",
                  &res.id, res.room_number, res.status, res.customer_name, res.national_id,
                  &res.nights, res.check_in_date, res.email, res.mobile) == 9) {
        reservations[count++] = res;
    }
    fclose(file);

    for (int i = 0; i < count; i++) {
        if ((q == 1 && reservations[i].id == search_id) ||
            (q == 2 && strcmp(reservations[i].room_number, search_room) == 0)) {

            if (strcmp(reservations[i].status, "Confirmed") == 0) {
                printf("Reservation cannot be canceled as its status is 'Confirmed'.\n");
                return;
            }

            found = 1;
            printf("%s\nReservation found!\n%s",GREEN,RESET);
            printf("%sReservation Details:\n%s",BRIGHTYELLOW,RESET);
            printf("%sID:%s %d\n%sRoom Number:%s %s\n%sName:%s %s\n%sNational ID:%s %s\n"
                   "%sNights:%s %d\n%sEmail:%s %s\n%sMobile:%s %s\n",PINK,RESET,
                   reservations[i].id,PINK,RESET, reservations[i].room_number,PINK,RESET,
                   reservations[i].customer_name,PINK,RESET, reservations[i].national_id,PINK,RESET,
                   reservations[i].nights,PINK,RESET, reservations[i].email,PINK,RESET,
                   reservations[i].mobile);

            char temp_name[30], temp_nid[15], temp_email[50], temp_mobile[12],temp_category[20];
            printf("%sEnter updated information (enter 0 if you don't want to edit the data):\n%s",MAGENTA,RESET);

            printf("%sName:%s ",MAGENTA,RESET);
            scanf(" %[^\n]", temp_name);
            if (strcmp(temp_name, "0") != 0)
                if (strcmp(temp_name, "0") != 0)
                strcpy(reservations[i].customer_name, checkname(temp_name));

            printf("%sNational ID:%s ",MAGENTA,RESET);
            scanf(" %[^\n]", temp_nid);
            if (strcmp(temp_nid, "0") != 0)
                strcpy(reservations[i].national_id, checknid(temp_nid));

            printf("%sEmail:%s",MAGENTA,RESET);
            scanf(" %[^\n]", temp_email);
            if (strcmp(temp_email, "0") != 0)
                strcpy(reservations[i].email, checkemail(temp_email));

            printf("%sMobile Number:%s",MAGENTA,RESET);
            scanf(" %[^\n]", temp_mobile);
            if (strcmp(temp_mobile, "0") != 0)
                strcpy(reservations[i].mobile, checkmn(temp_mobile));

            int temp_night=checknights(0);
            if(!temp_night){
                reservations[i].nights=temp_night;
            }

            printf("%sChoose room category (SeaView, LakeView, or GardenView):%s",MAGENTA,RESET);
            scanf(" %[^\n]", temp_category);
            if (strcmp(temp_category, "0") != 0) {
                strcpy(reservations[i].category, validateCategory(temp_category));
                int room_number_assigned = assignroom(reservations[i].category, &reservations[i]);
                if (room_number_assigned != -1) {
                    printf("%sRoom %s has been successfully reassigned based on your category.\n%s",GREEN, reservations[i].room_number,RESET);
                } else {
                    printf("No available rooms in the selected category.\n");
                }
            } else {
                printf("All data were updated without any changes in room category.\n");
            }

            printf("Reservation updated successfully!\n");
            break;

        }
    }


    if (!found) {
        printf("Reservation with the given ID or Room Number not found.\n");
        return;
    }

    // Writing updated reservations back to the file
    FILE *file_out = fopen(RESERVATION_FILENAME, "w");
    if (file_out == NULL) {
        printf("Error: Could not open Reservation.txt for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file_out, "%d,%s,%s,%s,%s,%d,%s,%s,%s\n",
                reservations[i].id, reservations[i].room_number, reservations[i].status,
                reservations[i].customer_name, reservations[i].national_id,
                reservations[i].nights, reservations[i].check_in_date,
                reservations[i].email, reservations[i].mobile);
    }
    fclose(file_out);
}


// Function to handle queries
void SearchByCustomer(Reservation reservations[], int reservationCount) {
    char name[200];
    int found = 0;
    Reservation namereservations[MAX_RESERVATIONS];
    int namereservationCount;
    loadReservations( namereservations, &namereservationCount);

    printf("%sEnter customer name:%s ",MAGENTA,RESET);
    getchar();
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0'; // Remove newline
    for (int i = 0; i < namereservationCount; i++) {
        if (strcmp(namereservations[i].customer_name, name) == 0) {
            printf(" %sReservation ID:%s %s\n %sRoom:%s %s\n %sStatus:%s %s\n %sEmail:%s %s\n %sMobile:%s %s\n",
                   PINK,RESET,namereservations[i].reservation_id,PINK,RESET, namereservations[i].room_number,PINK,RESET,
                   namereservations[i].status,PINK,RESET, namereservations[i].email,PINK,RESET, namereservations[i].mobile);
            found = 1;
        }
    }
    if (!found) printf("%sNo reservations found for %s.\n%s",RED, name,RESET);
}

void SearchByRoom(Reservation reservations[], int reservationCount) {
    char roomNumber[10];
    int found = 0;
    Reservation roomreservations[MAX_RESERVATIONS];
    int roomreservationCount;
    loadReservations( roomreservations, &roomreservationCount);
    printf("%sEnter room number:%s ",MAGENTA,RESET);
    scanf("%s", roomNumber);
    for (int i = 0; i < roomreservationCount; i++) {
        if (strcmp(roomreservations[i].room_number, roomNumber) == 0) {
            printf("%sReservation ID:%s %s\n %sCustomer:%s %s\n %sStatus:%s %s\n",
                   PINK,RESET,roomreservations[i].reservation_id,PINK,RESET, roomreservations[i].customer_name,PINK,RESET,roomreservations[i].status);
            found = 1;
        }
    }
    if (!found) printf("%sNo reservations found for room %s.\n%s",RED, roomNumber,RESET);
}

void SearchByStatus(Reservation reservations[], int reservationCount) {
    char status[15];
    int found = 0;
    Reservation statusreservations[MAX_RESERVATIONS];
    int statusreservationCount;
    loadReservations( statusreservations, &statusreservationCount);
    printf("Enter reservation status (%sconfirmed%s/%sunconfirmed%s): ",BG_GREEN,RESET,BG_RED,RESET);
    scanf("%s", status);
    for (int i = 0; i < statusreservationCount; i++) {
        if (strcmp(statusreservations[i].status, status) == 0) {
            printf("%sReservation ID:%s %s\n %sRoom:%s %s\n %sCustomer: %s\n%s",
                  PINK,RESET ,statusreservations[i].reservation_id,PINK,RESET, statusreservations[i].room_number,PINK,RESET,statusreservations[i].customer_name);
            found = 1;
        }
    }
    if (!found) printf("%sNo reservations with status '%s'.\n%s",RED, status,RESET);
}

void Displayquery()
{
    printf("\n--- Room Query System ---\n");
    printf("%s1.search by customer\n%s",CYAN,RESET);
    printf("%s2.search by Room\n%s",CYAN,RESET);
    printf("%s3.search by status\n%s",CYAN,RESET);
    printf("%s4.exit\n%s",RED,RESET);
    printf("%sEnter your choice:%s",MAGENTA,RESET);

}
void query(Reservation reservations[], int reservationCount)
{
    int n;
    while (1)
    {
        Displayquery();
        scanf("%d", &n);
        switch(n)
        {
        case 1:
            SearchByCustomer(reservations,reservationCount);

            return;
        case 2:
            SearchByRoom(reservations,reservationCount);

         return;
        case 3:
            SearchByStatus(reservations,reservationCount);

            return;
        case 4:
            printf("%sExiting the system.\n%s",RED,RESET);
            exit(0);
        default:
            printf("%sInvalid choice. Please enter a number from 1 to 4.\n%s",BG_RED,RESET);
        }

    }
}


// Function to generate a report
void generateReport(Reservation reservations[], int reservationCount) {
    char reportDate[15];
    Reservation reportreservations[MAX_RESERVATIONS];
    int reportreservationCount;
    loadReservations( reportreservations, &reportreservationCount);


    printf("%sEnter Date (dd-mm-yyyy) for Report: %s",MAGENTA,RESET);
    scanf("%s", reportDate);

    int found = 0;
    printf("%s\nCustomers Checked In on %s:\n%s",BG_GREEN,reportDate,RESET);
    for (int i = 0; i < reportreservationCount; i++) {
        if (strcmp(reportreservations[i].check_in_date, reportDate) == 0) {
            printf("%sReservation ID:%s %s\n %sRoom:%s %s\n %sName:%s %s\n %sNational ID:%s %s\n",
                   PINK,RESET,reportreservations[i].reservation_id,PINK,RESET, reportreservations[i].room_number,PINK,RESET,
                   reportreservations[i].customer_name,PINK,RESET, reportreservations[i].national_id);
            found = 1;
        }
    }

    if (!found) {
        printf("%sNo records found for %s.\n%s", RED,reportDate,RESET);
    }
}


// Function to display menu options
void displayMenu() {

    printf("\n=== Main Menu ===\n");
    printf("%s1. Room Reservations\n%s",CYAN,RESET);
    printf("%s2. Check-in\n%s",CYAN,RESET);
    printf("%s3. Cancel Reservation\n%s",CYAN,RESET);
    printf("%s4. Check-out\n%s",CYAN,RESET);
    printf("%s5. Check Room Availability\n%s",CYAN,RESET);
    printf("%s6. View Customer Details\n%s",CYAN,RESET);
    printf("%s7. Edit Reservation Details\n%s",CYAN,RESET);
    printf("%s8. Query\n%s",CYAN,RESET);
    printf("%s9. Generate Report\n%s",CYAN,RESET);
    printf("%s10. Exit\n%s",RED,RESET);
    printf("%sPlease select an option: %s",MAGENTA,RESET);
}

// Function to handle user menu selection
void handleMenuSelection(Room rooms[], int roomCount, Reservation reservations[], int reservationCount) {
    Reservation res;
    Date din;
    int choice;
    while (1) {
        if (scanf("%d", &choice) != 1) {
            printf("%sInvalid input. Please enter a number.\n%s",RED,RESET);
            while (getchar() != '\n'); // Clear invalid input
            continue;
        }

        switch (choice) {
            case 1:
                create_reservation(&res, &din);
                returnOption(rooms, roomCount, reservations, reservationCount);
                break;
            case 2: {
                char reservation_id_str[10];
                printf("%sEnter reservation ID:%s ",MAGENTA,RESET);
                scanf("%s", reservation_id_str);
                checkInReservation(reservation_id_str, reservations, reservationCount);
                returnOption(rooms, roomCount, reservations, reservationCount);
                break;
            }
            case 3:
                cancel_reservation();
                returnOption(rooms, roomCount, reservations, reservationCount);
                break;
            case 4: {
                char reservation_id[10];
                printf("%sEnter reservation ID:%s ",MAGENTA,RESET);
                scanf("%s", reservation_id);
                checkout(reservation_id, reservations, &reservationCount, rooms, roomCount);
                returnOption(rooms, roomCount, reservations, reservationCount);
                break;
            }
            case 5:
                checkRoomAvailability(rooms, roomCount);
                returnOption(rooms, roomCount, reservations, reservationCount);
                break;
            case 6:
                viewCustomerDetails();
                returnOption(rooms, roomCount, reservations, reservationCount);
                break;
            case 7:
                edit_reservation();
                returnOption(rooms, roomCount, reservations, reservationCount);
                break;
            case 8:
                query(reservations, reservationCount);
                returnOption(rooms, roomCount, reservations, reservationCount);
                break;
            case 9:
                generateReport(reservations, reservationCount);
                returnOption(rooms, roomCount, reservations, reservationCount);
                break;
            case 10:
                printf("%sExiting...\n%s",BG_RED,RESET);
                return;
            default:
                printf("%sInvalid choice. Please try again.\n%s",BG_RED,RESET);
        }
    }
}

// Function to validate login credentials
int validateLogin(const char *username, const char *password, User users[], int userCount) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            if (strcmp(users[i].password, password) == 0) {
                return 1;
            } else {
                printf("%sError: Incorrect password.\n%s",RED,RESET);
                return 0;
            }
        }
    }

    printf("%sError: Username does not exist.\n%s",RED,RESET);
    return 0;
}

// Function for login
void loginAndExecuteSystem(Room rooms[], int roomCount, Reservation reservations[], int reservationCount) {
    User users[MAX_USERS];
    int userCount = 0;
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];

    // Load users from the file
    if (!loadUsers(users, &userCount)) {
        printf("%sError: Unable to load user credentials.\n%s",BG_RED,RESET);
        exit(1);
    }

    printf("=== Hotel Management System Login ===\n");

    // Login process
    int isAuthenticated = 0;
    for (int attempts = 0; attempts < 3 && !isAuthenticated; attempts++) {
        printf("%sEnter username: %s",HOTPINK,RESET);
        scanf(" %[^\n]",username);
        printf("%sEnter password: %s",HOTPINK,RESET);
        scanf(" %[^\n]",password);

        if (validateLogin(username, password, users, userCount)) {
            printf("%s\nLogin successful!\n%s",BG_GREEN,RESET);
            isAuthenticated = 1;
        } else {
            printf("%s\nInvalid username or password. Please try again.\n%s",RED,RESET);
        }
    }

    if (!isAuthenticated) {
        printf("%sToo many failed login attempts. Access denied.\n%s",BG_RED,RESET);
        exit(1);
    }

    // Proceed to system functionalities
    printf("%sWelcome to the Hotel Management System!\n%s",GREEN,RESET);

    // Display menu and handle user input
    displayMenu();
    handleMenuSelection(rooms, roomCount, reservations, reservationCount);
}

void returnOption(Room rooms[], int roomCount, Reservation reservations[], int reservationCount)
{
    int choice;
    printf("%s\n1. Return to Main Menu\n%s",CYAN,RESET);
    printf("%s2. Exit\n%s",RED,RESET);
    printf("%sEnter your choice:%s ",MAGENTA,RESET);
    scanf("%d", &choice);
    getchar(); // Clear the input buffer

    switch (choice) {
        case 1:
            // Call the function to display the main menu
            displayMenu();
            handleMenuSelection(rooms, roomCount, reservations, reservationCount);
            break;
        case 2:
            printf("Exiting the program.\n");
            exit(0);
            break;
        default:
            printf("Invalid choice. Returning to Main Menu.\n");
            displayMenu();
            handleMenuSelection(rooms, roomCount, reservations, reservationCount);
            break;
    }
}

int isUsernameUnique(const char* username, User users[], int userCount) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return 0;
        }
   }
    return 1;
}

char* checkusername(char* username, User users[], int userCount) {
    while (1) {
        int valid = 1;

        // Validate format: minimum length and no spaces
        if (strlen(username) < 3) {
            valid = 0;
        } else {
            for (int i = 0; username[i] != '\0'; i++) {
                if (isspace(username[i])) {
                    valid = 0;
                    break;
                }
            }
        }

        // Validate uniqueness
        if (valid && !isUsernameUnique(username, users, userCount)) {
            valid = 2;
        }

        if (valid==1) {
            return username;
        } else if (valid==0) {
            printf("Invalid username. Username must be at least 3 characters long and contain no spaces.\n");
            printf("Enter a valid username: ");
            scanf(" %[^\n]", username);
        }
        else if(valid==2){
            printf("Username already exists.\n");
            printf("Enter another username: ");
            scanf(" %[^\n]", username);
        }
    }
}


char* checkpassword(char* password) {
    while (1) {
        int valid = 1;
        if (strlen(password) < 4) {
            valid = 0;
        } else {
            for (int i = 0; password[i] != '\0'; i++) {
                if (isspace(password[i])) {
                    valid = 0;
                    break;
                }
            }
        }

        if (valid) {
            return password;
        } else {
            printf("Invalid password. Password must be at least 4 characters long and contain no spaces.\n");
            printf("Enter a valid password: ");
            scanf(" %[^\n]", password);
        }
    }
}

void createAccount() {
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];
    User users[MAX_USERS];
    int userCount = 0;

    if (!loadUsers(users, &userCount)) {
        printf("Error: Could not load users.\n");
        return;
    }

    // Ask for a valid and unique username
    printf("%sEnter a new username:%s ",MAGENTA,RESET);
    scanf(" %[^\n]", username);
    strcpy(username, checkusername(username, users, userCount));

    // Ask for a valid password
    printf("%sEnter a password:%s ",MAGENTA,RESET);
    scanf(" %[^\n]", password);
    strcpy(password, checkpassword(password));

    // Save the new user to file
    FILE *file = fopen(USERS_FILENAME, "a");
    if (!file) {
        printf("Error: Could not open %s for writing.\n", USERS_FILENAME);
        return;
    }
    fprintf(file, "%s %s\n", username, password);
    fclose(file);

    printf("%sAccount created successfully!\n%s",GREEN,RESET);
}

void hotelSystem(Room rooms[], int roomCount, Reservation reservations[], int reservationCount) {
    int choice;
    printf("Welcome to the Hotel Management System!\n");
    printf("%s1. Log in\n%s",HOTPINK,RESET);
    printf("%s2. Create Account\n%s",HOTPINK,RESET);
    printf("%sEnter your choice:%s ",MAGENTA,RESET);
    scanf(" %d", &choice);
    while (getchar() != '\n');

    switch (choice) {
        case 1:
            loginAndExecuteSystem(rooms, roomCount, reservations, reservationCount);
            break;
        case 2:
            createAccount();
            printf("Redirecting to login...\n");
            loginAndExecuteSystem(rooms, roomCount, reservations, reservationCount);
            break;
        default:
            printf("%sInvalid choice. Exiting the system.\n%s",RED,RESET);
            return;
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    int roomCount;
    Reservation reservations[MAX_RESERVATIONS];
    int reservationCount;
    User users[MAX_USERS];
    int userCount;

   if (!loadRooms( rooms, &roomCount, MAX_ROOMS)) {
    return 1;
}


    if (!loadReservations( reservations, &reservationCount)) {
        return 1; // Exit if loading fails
    }

    if (!loadUsers( users, &userCount)) {
        return 1;
    }
    hotelSystem(rooms, roomCount, reservations, reservationCount);

    return 0;
}

