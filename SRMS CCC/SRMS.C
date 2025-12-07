#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ----------- FILE NAMES -----------
#define STUD_FILE "students.txt"
#define CRED_FILE "credentials.txt"
#define AUDIT_FILE "audit.txt"

// ----------- STRUCTS -----------
typedef struct {
int id;
char name[50];
int year;
char section[5];
float cgpa;
} Student;

// ----------- UTILITY FUNCTIONS -----------
void generatePassword(char *p) {
char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
for (int i = 0; i < 8; i++)
p[i] = chars[rand() % (sizeof(chars) - 1)];
p[8] = '\0';
}

void writeAudit(const char *action, Student s, float oldCgpa) {
FILE *fp = fopen(AUDIT_FILE, "a");
if (!fp) return;


time_t t = time(NULL);
struct tm tm = *localtime(&t);

fprintf(fp,
    "----- %s -----\n"
    "Date: %04d-%02d-%02d %02d:%02d\n"
    "ID: %d\n"
    "Name: %s\n"
    "Year: %d\n"
    "Section: %s\n",
    action,
    tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday,
    tm.tm_hour, tm.tm_min,
    s.id, s.name, s.year, s.section
);

if (strcmp(action, "Updated Student") == 0)
    fprintf(fp, "Old CGPA: %.2f\nNew CGPA: %.2f\n", oldCgpa, s.cgpa);
else
    fprintf(fp, "CGPA: %.2f\n", s.cgpa);

fprintf(fp, "-------------------------\n\n");
fclose(fp);


}

int idExists(int id) {
FILE *fp = fopen(STUD_FILE, "r");
if (!fp) return 0;


Student s;
while (fscanf(fp, "%d;%49[^;];%d;%4[^;];%f\n",
              &s.id, s.name, &s.year, s.section, &s.cgpa) == 5) {
    if (s.id == id) {
        fclose(fp);
        return 1;
    }
}
fclose(fp);
return 0;


}

// ----------- ADMIN FUNCTIONS -----------
void addStudent() {
Student s;
printf("Enter ID: ");
scanf("%d", &s.id);
getchar(); // clear newline


if (idExists(s.id)) {
    printf("ID already exists.\n");
    return;
}

printf("Enter Name: ");
fgets(s.name, sizeof(s.name), stdin);
s.name[strcspn(s.name, "\n")] = 0; // remove newline

printf("Enter Year: ");
scanf("%d", &s.year);

printf("Enter Section: ");
scanf("%4s", s.section);

do {
    printf("Enter CGPA (0-10): ");
    scanf("%f", &s.cgpa);
} while (s.cgpa < 0 || s.cgpa > 10);

FILE *fs = fopen(STUD_FILE, "a");
if (fs) {
    fprintf(fs, "%d;%s;%d;%s;%.2f\n", s.id, s.name, s.year, s.section, s.cgpa);
    fclose(fs);
}

char pass[20];
generatePassword(pass);

FILE *fc = fopen(CRED_FILE, "a");
if (fc) {
    fprintf(fc, "student;%d;%s\n", s.id, pass);
    fclose(fc);
}

writeAudit("Added Student", s, 0);

printf("Student added.\nUsername: %d\nPassword: %s\n", s.id, pass);


}

void displayStudents() {
FILE *fp = fopen(STUD_FILE, "r");
if (!fp) {
printf("No data found.\n");
return;
}


Student s;
printf("\n--- STUDENT LIST ---\n");
while (fscanf(fp, "%d;%49[^;];%d;%4[^;];%f\n",
              &s.id, s.name, &s.year, s.section, &s.cgpa) == 5) {
    printf("\nID: %d\nName: %s\nYear: %d\nSection: %s\nCGPA: %.2f\n",
           s.id, s.name, s.year, s.section, s.cgpa);
}

fclose(fp);


}

void searchStudent() {
int id;
printf("Enter ID: ");
scanf("%d", &id);


FILE *fp = fopen(STUD_FILE, "r");
if (!fp) {
    printf("No data.\n");
    return;
}

Student s;
int found = 0;
while (fscanf(fp, "%d;%49[^;];%d;%4[^;];%f\n",
              &s.id, s.name, &s.year, s.section, &s.cgpa) == 5) {
    if (s.id == id) {
        printf("\nID: %d\nName: %s\nYear: %d\nSection: %s\nCGPA: %.2f\n",
               s.id, s.name, s.year, s.section, s.cgpa);
        found = 1;
        break;
    }
}
if (!found) printf("Not found.\n");
fclose(fp);


}

void updateStudent() {
int id;
printf("Enter ID: ");
scanf("%d", &id);


FILE *fp = fopen(STUD_FILE, "r");
FILE *temp = fopen("temp.txt", "w");
if (!fp || !temp) {
    printf("Error opening file.\n");
    return;
}

Student s;
int found = 0;
float oldCgpa;

while (fscanf(fp, "%d;%49[^;];%d;%4[^;];%f\n",
              &s.id, s.name, &s.year, s.section, &s.cgpa) == 5) {

    if (s.id == id) {
        found = 1;
        oldCgpa = s.cgpa;
        do {
            printf("Enter new CGPA (0-10): ");
            scanf("%f", &s.cgpa);
        } while (s.cgpa < 0 || s.cgpa > 10);

        writeAudit("Updated Student", s, oldCgpa);
    }

    fprintf(temp, "%d;%s;%d;%s;%.2f\n", s.id, s.name, s.year, s.section, s.cgpa);
}

fclose(fp);
fclose(temp);
remove(STUD_FILE);
rename("temp.txt", STUD_FILE);

if (found) printf("Updated.\n");
else printf("ID not found.\n");


}

void deleteStudent() {
int id;
printf("Enter ID: ");
scanf("%d", &id);


FILE *fp = fopen(STUD_FILE, "r");
FILE *temp = fopen("temp.txt", "w");
if (!fp || !temp) {
    printf("Error opening file.\n");
    return;
}

Student s;
int found = 0;

while (fscanf(fp, "%d;%49[^;];%d;%4[^;];%f\n",
              &s.id, s.name, &s.year, s.section, &s.cgpa) == 5) {
    if (s.id == id) {
        found = 1;
        writeAudit("Deleted Student", s, 0);
    } else {
        fprintf(temp, "%d;%s;%d;%s;%.2f\n", s.id, s.name, s.year, s.section, s.cgpa);
    }
}

fclose(fp);
fclose(temp);
remove(STUD_FILE);
rename("temp.txt", STUD_FILE);

if (found) printf("Deleted.\n");
else printf("ID not found.\n");


}

// ----------- TEACHER MENU -----------
void teacherMenu() {
int ch;
while (1) {
printf("\n1. View All\n2. Search\n3. Update CGPA\n4. Logout\nChoice: ");
scanf("%d", &ch);


    if (ch == 1) displayStudents();
    else if (ch == 2) searchStudent();
    else if (ch == 3) updateStudent();
    else if (ch == 4) return;
    else printf("Invalid.\n");
}


}

// ----------- STUDENT MENU -----------
void studentMenu(int id) {
FILE *fp = fopen(STUD_FILE, "r");
if (!fp) {
printf("Error loading profile.\n");
return;
}


Student s;
int found = 0;

while (fscanf(fp, "%d;%49[^;];%d;%4[^;];%f\n",
              &s.id, s.name, &s.year, s.section, &s.cgpa) == 5) {
    if (s.id == id) {
        printf("\nID: %d\nName: %s\nYear: %d\nSection: %s\nCGPA: %.2f\n",
               s.id, s.name, s.year, s.section, s.cgpa);
        found = 1;
        break;
    }
}

fclose(fp);
if (!found) printf("Error loading profile.\n");


}

// ----------- LOGIN (Unified) -----------
int login(const char *role) {
char username[50], password[20], fileUser[50], filePass[20], fileRole[20];
int uid;


if (strcmp(role, "Student") == 0) {
    printf("Student ID: ");
    scanf("%d", &uid);
} else {
    printf("%s Username: ", role);
    scanf("%s", username);
}

printf("Password: ");
scanf("%s", password);

FILE *fp = fopen(CRED_FILE, "r");
if (!fp) return 0;

while (fscanf(fp, "%19[^;];%49[^;];%19[^\n]\n", fileRole, fileUser, filePass) == 3) {
    if (strcmp(fileRole, role) == 0) {
        if (strcmp(role, "Student") == 0) {
            if (uid == atoi(fileUser) && strcmp(password, filePass) == 0) {
                fclose(fp);
                return uid;
            }
        } else {
            if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {
                fclose(fp);
                return 1;
            }
        }
    }
}

fclose(fp);
return 0;


}

// ----------- MAIN -----------
int main() {
srand(time(NULL));


// Ensure files exist
FILE *fp = fopen(STUD_FILE, "a"); if (fp) fclose(fp);
fp = fopen(CRED_FILE, "a"); if (fp) fclose(fp);
fp = fopen(AUDIT_FILE, "a"); if (fp) fclose(fp);

int ch;
while (1) {
    printf("\n1. Admin Login\n2. Teacher Login\n3. Student Login\n4. Exit\nChoice: ");
    scanf("%d", &ch);

    if (ch == 1 && login("admin")) {
        int opt;
        while (1) {
            printf("\n1. Add\n2. Display\n3. Search\n4. Update\n5. Delete\n6. Logout\nChoice: ");
            scanf("%d", &opt);

            if (opt == 1) addStudent();
            else if (opt == 2) displayStudents();
            else if (opt == 3) searchStudent();
            else if (opt == 4) updateStudent();
            else if (opt == 5) deleteStudent();
            else if (opt == 6) break;
            else printf("Invalid.\n");
        }
    } else if (ch == 2 && login("teacher")) {
        teacherMenu();
    } else if (ch == 3) {
        int sid = login("Student");
        if (sid) studentMenu(sid);
        else printf("Invalid student login.\n");
    } else if (ch == 4) break;
    else printf("Invalid.\n");
}

return 0;


}

