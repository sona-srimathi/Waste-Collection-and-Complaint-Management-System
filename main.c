#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100

extern const char municipalName[];

union Location {
    char street[60];
    struct {
        float latitude;
        float longitude;
    } gps;
};

struct Complaint {
    int id;
    char name[50];
    char area[40];
    char description[100];
    int locationType;
    union Location location;
    int vehicleId;
    char status[20];
};

struct Vehicle {
    int id;
    char number[20];
    char area[40];
};

struct CollectionSchedule {
    char area[40];
    char day[20];
    char time[20];
};

struct Complaint complaints[MAX];

struct Vehicle vehicles[] = {
    {1, "TN01-1234", "Area A"},
    {2, "TN01-5678", "Area B"},
    {3, "TN01-9012", "Area C"}
};

struct CollectionSchedule schedules[] = {
    {"Area A", "Monday", "8:00 AM"},
    {"Area B", "Tuesday", "9:00 AM"},
    {"Area C", "Wednesday", "8:30 AM"}
};

int complaintCount = 0;

void registerComplaint(void);
void assignVehicle(void);
void updateStatus(void);
void displayComplaints(void);
void generateAreaReport(void);
void searchComplaint(void);
void displaySchedule(void);
void loadComplaints(void);
void saveComplaints(void);

void readLine(char str[], int size) {
    if (fgets(str, size, stdin) != NULL) {
        str[strcspn(str, "\\n")] = '\\0';
    }
}

int readInt(void) {
    char buffer[50];
    int value;

    while (1) {
        readLine(buffer, sizeof(buffer));
        if (sscanf(buffer, "%d", &value) == 1)
            return value;
        printf("Enter a valid number: ");
    }
}

float readFloat(void) {
    char buffer[50];
    float value;

    while (1) {
        readLine(buffer, sizeof(buffer));
        if (sscanf(buffer, "%f", &value) == 1)
            return value;
        printf("Enter a valid number: ");
    }
}

void saveComplaints(void) {
    FILE *fp = fopen("complaints.dat", "wb");

    if (fp == NULL) {
        printf("File cannot be opened for saving!\\n");
        return;
    }

    fwrite(complaints, sizeof(struct Complaint), complaintCount, fp);
    fclose(fp);
}

void loadComplaints(void) {
    FILE *fp = fopen("complaints.dat", "rb");

    if (fp == NULL)
        return;

    complaintCount = (int)fread(
        complaints, sizeof(struct Complaint), MAX, fp
    );

    fclose(fp);
}

void registerComplaint(void) {
    static int totalRegistrations = 0;
    struct Complaint *c;

    if (complaintCount >= MAX) {
        printf("Complaint storage is full!\\n");
        return;
    }

    c = &complaints[complaintCount];

    printf("\\n--- Register Complaint ---\\n");
    c->id = complaintCount + 1;

    printf("Enter your name: ");
    readLine(c->name, sizeof(c->name));

    printf("Enter your area (e.g., Area A): ");
    readLine(c->area, sizeof(c->area));

    printf("Enter complaint description: ");
    readLine(c->description, sizeof(c->description));

    printf("\\nLocation Type:\\n1. Street Address\\n2. GPS Coordinates\\n");
    printf("Enter choice: ");
    c->locationType = readInt();

    if (c->locationType == 1) {
        printf("Enter street address: ");
        readLine(c->location.street, sizeof(c->location.street));
    } else if (c->locationType == 2) {
        printf("Enter latitude: ");
        c->location.gps.latitude = readFloat();
        printf("Enter longitude: ");
        c->location.gps.longitude = readFloat();
    } else {
        printf("Invalid location type! Complaint not registered.\\n");
        return;
    }

    c->vehicleId = 0;
    strcpy(c->status, "Pending");

    complaintCount++;
    totalRegistrations++;
    saveComplaints();

    printf("\\nComplaint registered successfully!\\n");
    printf("Your Complaint ID is: %d\\n", c->id);
    printf("Registrations this session: %d\\n", totalRegistrations);
}

void assignVehicle(void) {
    int complaintId, vehicleId, found = 0;

    printf("\\n--- Vehicle Assignment ---\\n");
    printf("Enter Complaint ID: ");
    complaintId = readInt();

    for (register int i = 0; i < complaintCount; i++) {
        if (complaints[i].id == complaintId) {
            printf("\\nAvailable Vehicles:\\n");
            for (register int j = 0; j < 3; j++) {
                printf("%d. %s - %s\\n",
                       vehicles[j].id, vehicles[j].number, vehicles[j].area);
            }

            printf("Enter Vehicle ID: ");
            vehicleId = readInt();

            if (vehicleId < 1 || vehicleId > 3) {
                printf("Invalid Vehicle ID!\\n");
                return;
            }

            complaints[i].vehicleId = vehicleId;
            strcpy(complaints[i].status, "Assigned");
            saveComplaints();
            printf("Vehicle assigned successfully!\\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Complaint not found!\\n");
}

void updateStatus(void) {
    int id, choice, found = 0;

    printf("\\n--- Update Complaint Status ---\\n");
    printf("Enter Complaint ID: ");
    id = readInt();

    for (register int i = 0; i < complaintCount; i++) {
        if (complaints[i].id == id) {
            printf("\\n1. Pending\\n2. Assigned\\n3. In Progress\\n4. Collected\\n");
            printf("Enter new status: ");
            choice = readInt();

            switch (choice) {
                case 1: strcpy(complaints[i].status, "Pending"); break;
                case 2: strcpy(complaints[i].status, "Assigned"); break;
                case 3: strcpy(complaints[i].status, "In Progress"); break;
                case 4: strcpy(complaints[i].status, "Collected"); break;
                default:
                    printf("Invalid choice!\\n");
                    return;
            }

            saveComplaints();
            printf("Complaint status updated successfully!\\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Complaint not found!\\n");
}

void displayComplaints(void) {
    printf("\\n--- All Complaints ---\\n");

    if (complaintCount == 0) {
        printf("No complaints registered.\\n");
        return;
    }

    for (register int i = 0; i < complaintCount; i++) {
        printf("\\nComplaint ID: %d\\n", complaints[i].id);
        printf("Name: %s\\n", complaints[i].name);
        printf("Area: %s\\n", complaints[i].area);
        printf("Description: %s\\n", complaints[i].description);

        if (complaints[i].locationType == 1) {
            printf("Street: %s\\n", complaints[i].location.street);
        } else {
            printf("Latitude: %.4f\\n", complaints[i].location.gps.latitude);
            printf("Longitude: %.4f\\n", complaints[i].location.gps.longitude);
        }

        printf("Vehicle ID: %d\\n", complaints[i].vehicleId);
        printf("Status: %s\\n", complaints[i].status);
    }
}

void searchComplaint(void) {
    int id, found = 0;

    printf("\\nEnter Complaint ID: ");
    id = readInt();

    for (register int i = 0; i < complaintCount; i++) {
        if (complaints[i].id == id) {
            printf("\\nComplaint Found!\\n");
            printf("Name: %s\\n", complaints[i].name);
            printf("Area: %s\\n", complaints[i].area);
            printf("Status: %s\\n", complaints[i].status);
            printf("Vehicle ID: %d\\n", complaints[i].vehicleId);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Complaint not found!\\n");
}

void generateAreaReport(void) {
    char searchArea[40];
    int count = 0;

    printf("\\n--- Area-wise Waste Report ---\\n");
    printf("Enter Area Name: ");
    readLine(searchArea, sizeof(searchArea));

    for (register int i = 0; i < complaintCount; i++) {
        if (strcmp(complaints[i].area, searchArea) == 0) {
            count++;
            printf("\\nComplaint ID: %d\\n", complaints[i].id);
            printf("Description: %s\\n", complaints[i].description);
            printf("Status: %s\\n", complaints[i].status);
        }
    }

    printf("\\nTotal complaints in %s: %d\\n", searchArea, count);
}

void displaySchedule(void) {
    printf("\\n--- Waste Collection Schedule ---\\n");

    for (register int i = 0; i < 3; i++) {
        printf("\\nArea: %s\\n", schedules[i].area);
        printf("Day: %s\\n", schedules[i].day);
        printf("Time: %s\\n", schedules[i].time);
    }
}

int main(void) {
    int choice;

    loadComplaints();

    printf("====================================\\n");
    printf(" %s\\n", municipalName);
    printf(" WASTE MANAGEMENT SYSTEM\\n");
    printf("====================================\\n");

    do {
        printf("\\n========== MAIN MENU ==========\\n");
        printf("1. Register Complaint\\n");
        printf("2. Assign Collection Vehicle\\n");
        printf("3. Update Complaint Status\\n");
        printf("4. Display All Complaints\\n");
        printf("5. Generate Area-wise Report\\n");
        printf("6. Search Complaint\\n");
        printf("7. View Collection Schedule\\n");
        printf("8. Exit\\n");
        printf("\\nEnter your choice: ");

        choice = readInt();

        switch (choice) {
            case 1: registerComplaint(); break;
            case 2: assignVehicle(); break;
            case 3: updateStatus(); break;
            case 4: displayComplaints(); break;
            case 5: generateAreaReport(); break;
            case 6: searchComplaint(); break;
            case 7: displaySchedule(); break;
            case 8: printf("\\nThank you for using our system!\\n"); break;
            default: printf("Invalid choice! Try again.\\n");
        }
    } while (choice != 8);

    return 0;
}
