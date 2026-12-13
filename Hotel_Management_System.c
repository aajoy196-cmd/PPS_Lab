#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX 500
#define FLOORS 8
#define ROOMS_PER_FLOOR 8
#define TOTAL_ROOMS 64

#define FILE_NAME "hotel.txt"

struct Customer
{
    char name[50];
    char phone[20];

    int room;
    char type[10];

    char inDate[11];
    char inTime[6];

    char plannedOutDate[11];
    char plannedOutTime[6];

    double advance;
    double totalBill;
    double due;
    double perDayRent;

    char status[5];

    char actualOutDate[11];
    char actualOutTime[6];

    double paidNow;
    double refund;

    int rating;
    char comment[200];
};

struct Customer customer[MAX];
int totalCustomers = 0;

/* ---------- INPUT FUNCTIONS ---------- */

void inputString(char str[], int size)
{
    int ch;

    if (fgets(str, size, stdin) == NULL)
    {
        str[0] = '\0';
        return;
    }

    /* Clear remaining characters if the input line is too long. */
    if (strchr(str, '\n') == NULL)
    {
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* discard extra characters */
        }
    }

    /* Remove newline, if present. */
    str[strcspn(str, "\n")] = '\0';
}

int inputInt()
{
    char line[50];
    int x;

    fgets(line, sizeof(line), stdin);
    sscanf(line, "%d", &x);

    return x;
}

double inputDouble()
{
    char line[50];
    double x;

    fgets(line, sizeof(line), stdin);
    sscanf(line, "%lf", &x);

    return x;
}

/* ---------- FILE FUNCTIONS ---------- */

void loadData()
{
    FILE *fp;
    char line[700];
    struct Customer c;

    totalCustomers = 0;

    fp = fopen(FILE_NAME, "r");

    if (fp == NULL)
    {
        fp = fopen(FILE_NAME, "w");

        if (fp != NULL)
            fclose(fp);

        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (totalCustomers >= MAX)
            break;

        memset(&c, 0, sizeof(c));

        if (sscanf(line,
            "%49[^|]|%19[^|]|%d|%9[^|]|"
            "%10[^|]|%5[^|]|%10[^|]|%5[^|]|"
            "%lf|%lf|%lf|%lf|%4[^|]|"
            "%10[^|]|%5[^|]|%lf|%lf|%d|%199[^\n]",

            c.name,
            c.phone,
            &c.room,
            c.type,
            c.inDate,
            c.inTime,
            c.plannedOutDate,
            c.plannedOutTime,
            &c.advance,
            &c.totalBill,
            &c.due,
            &c.perDayRent,
            c.status,
            c.actualOutDate,
            c.actualOutTime,
            &c.paidNow,
            &c.refund,
            &c.rating,
            c.comment) == 19)
        {
            customer[totalCustomers] = c;
            totalCustomers++;
        }
    }

    fclose(fp);
}

void saveData()
{
    FILE *fp;
    int i;

    fp = fopen(FILE_NAME, "w");

    if (fp == NULL)
    {
        printf("File cannot be opened!\n");
        return;
    }

    for (i = 0; i < totalCustomers; i++)
    {
        fprintf(fp,
            "%s|%s|%d|%s|%s|%s|%s|%s|"
            "%.2lf|%.2lf|%.2lf|%.2lf|%s|"
            "%s|%s|%.2lf|%.2lf|%d|%s\n",

            customer[i].name,
            customer[i].phone,
            customer[i].room,
            customer[i].type,
            customer[i].inDate,
            customer[i].inTime,
            customer[i].plannedOutDate,
            customer[i].plannedOutTime,
            customer[i].advance,
            customer[i].totalBill,
            customer[i].due,
            customer[i].perDayRent,
            customer[i].status,
            customer[i].actualOutDate,
            customer[i].actualOutTime,
            customer[i].paidNow,
            customer[i].refund,
            customer[i].rating,
            customer[i].comment);
    }

    fclose(fp);
}

/* ---------- DATE AND TIME ---------- */

/* Date format: DD-MM-YYYY
   Time format: HH:MM */

time_t convertToTime(char date[], char time[])
{
    struct tm t;
    int day, month, year;
    int hour, minute;

    memset(&t, 0, sizeof(t));

    sscanf(date, "%d-%d-%d", &day, &month, &year);
    sscanf(time, "%d:%d", &hour, &minute);

    t.tm_mday = day;
    t.tm_mon = month - 1;
    t.tm_year = year - 1900;
    t.tm_hour = hour;
    t.tm_min = minute;
    t.tm_sec = 0;
    t.tm_isdst = -1;

    return mktime(&t);
}

/* ---------- ROOM FUNCTIONS ---------- */

int roomExists(int room)
{
    int floor, number;

    floor = room / 100;
    number = room % 100;

    if (floor < 1 || floor > 8)
        return 0;

    if (number < 1 || number > 8)
        return 0;

    return 1;
}

int isRoomAvailable(int room)
{
    int i;

    for (i = 0; i < totalCustomers; i++)
    {
        if (customer[i].room == room &&
            strcmp(customer[i].status, "IN") == 0)
        {
            return 0;
        }
    }

    return 1;
}

void getRoomType(int room, char type[])
{
    int number;

    number = room % 100;

    if (number >= 1 && number <= 4)
        strcpy(type, "AC");
    else
        strcpy(type, "Non-AC");
}

void showRooms()
{
    int floor, number, room;
    char type[10];

    printf("\n========== HOTEL ROOM STATUS ==========\n");

    for (floor = 1; floor <= FLOORS; floor++)
    {
        printf("\nFLOOR %d\n", floor);

        for (number = 1; number <= ROOMS_PER_FLOOR; number++)
        {
            room = floor * 100 + number;

            getRoomType(room, type);

            printf("Room %d | %-6s | ",
                   room, type);

            if (isRoomAvailable(room))
                printf("AVAILABLE\n");
            else
                printf("UNAVAILABLE\n");
        }
    }

    printf("\n=======================================\n");
}

/* Show only rooms that are currently available */
int showAvailableRooms()
{
    int floor, number, room;
    int count = 0;
    char type[10];

    printf("\n========== AVAILABLE ROOMS ==========\n");

    for (floor = 1; floor <= FLOORS; floor++)
    {
        printf("\nFLOOR %d\n", floor);

        for (number = 1; number <= ROOMS_PER_FLOOR; number++)
        {
            room = floor * 100 + number;

            if (isRoomAvailable(room))
            {
                getRoomType(room, type);
                printf("Room %d | %s\n", room, type);
                count++;
            }
        }
    }

    if (count == 0)
        printf("No rooms are currently available.\n");

    printf("\nTotal available rooms: %d\n", count);
    printf("=====================================\n");

    return count;
}

/* ---------- CUSTOMER INFORMATION ---------- */

void showCustomer(int index)
{
    printf("\n========== CUSTOMER INFORMATION ==========\n");

    printf("Name              : %s\n", customer[index].name);
    printf("Phone             : %s\n", customer[index].phone);
    printf("Room Number       : %d\n", customer[index].room);
    printf("Room Type         : %s\n", customer[index].type);

    printf("Check-in Date     : %s\n", customer[index].inDate);
    printf("Check-in Time     : %s\n", customer[index].inTime);

    printf("Planned Check-out : %s\n",
           customer[index].plannedOutDate);

    printf("Planned Out Time  : %s\n",
           customer[index].plannedOutTime);

    printf("Advance Payment   : %.2lf\n",
           customer[index].advance);

    printf("Total Bill        : %.2lf\n",
           customer[index].totalBill);

    printf("Due Amount        : %.2lf\n",
           customer[index].due);

    printf("Room Rent/Day     : %.2lf\n",
           customer[index].perDayRent);

    printf("Status            : %s\n",
           customer[index].status);

    if (strcmp(customer[index].status, "OUT") == 0)
    {
        printf("Actual Out Date   : %s\n",
               customer[index].actualOutDate);

        printf("Actual Out Time   : %s\n",
               customer[index].actualOutTime);

        printf("Rating            : %d/5\n",
               customer[index].rating);

        printf("Comment           : %s\n",
               customer[index].comment);

        printf("Refund            : %.2lf\n",
               customer[index].refund);
    }

    printf("===========================================\n");
}

/* ---------- SEARCH CUSTOMER ---------- */

int searchCustomer()
{
    char name[50];
    char phone[20];
    int i;

    printf("\nEnter customer name: ");
    inputString(name, sizeof(name));

    for (i = totalCustomers - 1; i >= 0; i--)
    {
        if (strcmp(customer[i].name, name) == 0 &&
            strcmp(customer[i].status, "IN") == 0)
        {
            return i;
        }
    }

    printf("\nName not found!\n");

    printf("Now enter phone number: ");
    inputString(phone, sizeof(phone));

    for (i = totalCustomers - 1; i >= 0; i--)
    {
        if (strcmp(customer[i].phone, phone) == 0 &&
            strcmp(customer[i].status, "IN") == 0)
        {
            return i;
        }
    }

    return -1;
}

/* ---------- NEW CUSTOMER / CHECK-IN ---------- */

void checkIn()
{
    struct Customer c;
    char type[10];

    int room;
    int days;
    time_t in, out;
    double hours;

    if (totalCustomers >= MAX)
    {
        printf("Customer storage is full!\n");
        return;
    }

    printf("\n========== NEW CUSTOMER CHECK-IN ==========\n");

    printf("Enter customer name: ");
    inputString(c.name, sizeof(c.name));

    printf("Enter phone number: ");
    inputString(c.phone, sizeof(c.phone));

    /* Show available rooms immediately after taking the phone number. */
    if (showAvailableRooms() == 0)
        return;

    printf("Choose an available room number: ");
    room = inputInt();

    if (!roomExists(room))
    {
        printf("Invalid room number! Please choose a room from the list.\n");
        return;
    }

    if (!isRoomAvailable(room))
    {
        printf("This room is not available! Please choose an available room.\n");
        return;
    }

    getRoomType(room, type);

    c.room = room;
    strcpy(c.type, type);

    /* Fixed room rent according to room type */
    if (strcmp(c.type, "AC") == 0)
        c.perDayRent = 3500.0;
    else
        c.perDayRent = 2000.0;

    printf("\nSelected Room : %d\n", c.room);
    printf("Room Type     : %s\n", c.type);
    printf("Room Rent/Day : %.2lf Taka\n", c.perDayRent);

    printf("Enter check-in date (DD-MM-YYYY): ");
    inputString(c.inDate, sizeof(c.inDate));

    printf("Enter check-in time (HH:MM): ");
    inputString(c.inTime, sizeof(c.inTime));

    printf("Enter planned check-out date (DD-MM-YYYY): ");
    inputString(c.plannedOutDate,
                sizeof(c.plannedOutDate));

    printf("Enter planned check-out time (HH:MM): ");
    inputString(c.plannedOutTime,
                sizeof(c.plannedOutTime));

    in = convertToTime(c.inDate, c.inTime);

    out = convertToTime(c.plannedOutDate,
                        c.plannedOutTime);

    if (difftime(out, in) <= 0)
    {
        printf("Invalid check-out date/time!\n");
        return;
    }

    hours = difftime(out, in) / 3600.0;

    days = (int)(hours / 24.0);

    if (hours > days * 24.0)
        days++;

    if (days < 1)
        days = 1;

    c.totalBill = days * c.perDayRent;

    printf("Total Bill: %.2lf\n", c.totalBill);

    printf("Enter advance payment: ");
    c.advance = inputDouble();

    if (c.advance < 0 || c.advance > c.totalBill)
    {
        printf("Invalid advance payment!\n");
        return;
    }

    c.due = c.totalBill - c.advance;

    strcpy(c.status, "IN");

    strcpy(c.actualOutDate, "-");
    strcpy(c.actualOutTime, "-");

    c.paidNow = 0;
    c.refund = 0;
    c.rating = 0;

    strcpy(c.comment, "-");

    customer[totalCustomers] = c;
    totalCustomers++;

    saveData();

    printf("\nCustomer successfully checked in!\n");
    printf("Room Number: %d\n", room);
    printf("Room Type  : %s\n", type);
    printf("Total Bill : %.2lf\n", c.totalBill);
    printf("Advance    : %.2lf\n", c.advance);
    printf("Due        : %.2lf\n", c.due);
}

/* ---------- CHECK-OUT ---------- */

void checkOut()
{
    int index;
    char actualDate[11];
    char actualTime[6];
    char confirm[10];

    double earlyHours;
    double refund;
    double remainingHours;
    double payment;

    time_t planned, actual;

    /* Start with no refund; extra payment will be added below. */
    refund = 0;

    index = searchCustomer();

    if (index == -1)
    {
        printf("\nNo active customer found!\n");
        return;
    }

    showCustomer(index);

    printf("\nDo you want to clear the due payment? (yes/no): ");
    inputString(confirm, sizeof(confirm));

    if (strcmp(confirm, "yes") != 0 &&
        strcmp(confirm, "YES") != 0)
    {
        printf("Check-out cancelled!\n");
        return;
    }

    if (customer[index].due > 0)
    {
        printf("Due Amount: %.2lf\n",
               customer[index].due);

        printf("Enter payment amount: ");
        payment = inputDouble();

        if (payment < customer[index].due)
        {
            printf("Payment is not enough!\n");
            return;
        }

        customer[index].paidNow = payment;

        /* Return any amount paid above the due amount. */
        refund += payment - customer[index].due;
        customer[index].due = 0;
    }

    printf("\nEnter actual check-out date (DD-MM-YYYY): ");
    inputString(actualDate, sizeof(actualDate));

    printf("Enter actual check-out time (HH:MM): ");
    inputString(actualTime, sizeof(actualTime));

    planned = convertToTime(
        customer[index].plannedOutDate,
        customer[index].plannedOutTime);

    actual = convertToTime(actualDate, actualTime);

    if (difftime(actual, convertToTime(
        customer[index].inDate,
        customer[index].inTime)) < 0)
    {
        printf("Invalid check-out time!\n");
        return;
    }

    earlyHours = difftime(planned, actual) / 3600.0;

    if (earlyHours >= 24)
    {
        int fullDays;

        fullDays = (int)(earlyHours / 24.0);

        remainingHours = earlyHours - fullDays * 24.0;

        refund += fullDays * customer[index].perDayRent;

        if (remainingHours >= 12)
        {
            refund += customer[index].perDayRent / 2.0;
        }

        printf("\nYou checked out early!\n");
        printf("Refund for early check-out: %.2lf\n", refund);
    }
    else if (earlyHours >= 12)
    {
        refund += customer[index].perDayRent / 2.0;

        printf("\nYou will get half-day room rent back.\n");
        printf("Refund: %.2lf\n", refund);
    }
    else if (earlyHours > 0)
    {
        printf("\nCongratulations! You will get a chocolate!\n");
    }
    else
    {
        printf("\nNo early check-out benefit.\n");
    }

    printf("\nRefund Amount: %.2lf\n", refund);

    customer[index].refund = refund;

    strcpy(customer[index].actualOutDate, actualDate);
    strcpy(customer[index].actualOutTime, actualTime);

    /* Rating and comment */

    printf("\n========== HOTEL FEEDBACK ==========\n");

    printf("Thank you for staying with us!\n");
    printf("We hope to see you again.\n");

    printf("\nGive us a rating (1 to 5): ");
    customer[index].rating = inputInt();

    if (customer[index].rating < 1 ||
        customer[index].rating > 5)
    {
        customer[index].rating = 0;
    }

    printf("Write your comment: ");
    inputString(customer[index].comment,
                sizeof(customer[index].comment));

    /* Make the room available */

    strcpy(customer[index].status, "OUT");

    saveData();

    printf("\n========== CHECK-OUT SUCCESSFUL ==========\n");
    printf("Customer : %s\n", customer[index].name);
    printf("Room     : %d\n", customer[index].room);
    printf("Refund   : %.2lf\n", customer[index].refund);
    printf("The room is now AVAILABLE.\n");
    printf("Customer information is saved in hotel.txt.\n");
}

/* ---------- MAIN MENU ---------- */

int main()
{
    int choice;

    loadData();

    while (1)
    {
        printf("\n\n========== HOTEL MANAGEMENT SYSTEM ==========\n");

        printf("1. New Customer Check-in\n");
        printf("2. Customer Check-out\n");
        printf("3. Show All Room Status\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");

        choice = inputInt();

        if (choice == 1)
        {
            checkIn();
        }
        else if (choice == 2)
        {
            checkOut();
        }
        else if (choice == 3)
        {
            showRooms();
        }
        else if (choice == 4)
        {
            saveData();
            printf("\nThank you!\n");
            break;
        }
        else
        {
            printf("\nInvalid choice!\n");
        }
    }

    return 0;
}
