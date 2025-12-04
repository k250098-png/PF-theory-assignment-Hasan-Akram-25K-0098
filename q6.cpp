#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DB_FILE "members.dat"

typedef struct {
    int id;
    char name[100];
    char batch[20];     
    char type[10];     
    char reg_date[12];  
    char dob[12];      
    char interest[10];  
} Student;

Student *students = NULL;
int count = 0;
int capacity = 0;


void loadDatabase(const char *filename);
void saveDatabase(const char *filename);
void appendToFile(Student s, const char *filename);
void addStudent();
void updateStudent();
void deleteStudent();
void viewAll();
void generateReport();
void autoPopulate(); 
void check_mem();
int findStudentIndex(int id);
void expand_capacity();



void check_mem() {
    if (students == NULL && capacity > 0) {
        fprintf(stderr, "Fatal Memory Error.\n");
        exit(1);
    }
}

void expand_capacity() {
    if (capacity == 0) capacity = 10;
    else capacity *= 2;
    
    students = (Student*)realloc(students, capacity * sizeof(Student));
    check_mem();
}

void loadDatabase(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        printf("No existing database found. Starting fresh.\n");
        return;
    }

    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    rewind(fp);

    int numRecords = fileSize / sizeof(Student);
    if (numRecords > 0) {
        capacity = numRecords + 10; 
        students = (Student*)malloc(capacity * sizeof(Student));
        check_mem();
        
        size_t read = fread(students, sizeof(Student), numRecords, fp);
        if (read != numRecords) {
            printf("Warning: File read mismatch.\n");
        }
        count = numRecords;
    }
    
    fclose(fp);
    printf("Loaded %d records.\n", count);
}

void saveDatabase(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("Save failed");
        return;
    }

    if (count > 0) {
        fwrite(students, sizeof(Student), count, fp);
    }
    
    fclose(fp);
    printf("Database saved successfully.\n");
}

void appendToFile(Student s, const char *filename) {
    FILE *fp = fopen(filename, "ab");
    if (!fp) {
        perror("Append failed");
        return;
    }
    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
}

int findStudentIndex(int id) {
    for (int i = 0; i < count; i++) {
        if (students[i].id == id) return i;
    }
    return -1;
}



void addStudent() {
    if (count == capacity) expand_capacity();

    Student s;
    printf("\n--- New Registration ---\n");
    printf("ID: ");
    scanf("%d", &s.id);
    
    if (findStudentIndex(s.id) != -1) {
        printf("Error: ID %d already exists.\n", s.id);
        return;
    }

    getchar(); 
    printf("Name: ");
    fgets(s.name, 100, stdin);
    s.name[strcspn(s.name, "\n")] = 0;

    printf("Batch (CS/SE/Cyber/AI): ");
    fgets(s.batch, 20, stdin);
    s.batch[strcspn(s.batch, "\n")] = 0;

    printf("Type (IEEE/ACM): ");
    scanf("%s", s.type);

    printf("Reg Date (YYYY-MM-DD): ");
    scanf("%s", s.reg_date);

    printf("DOB (YYYY-MM-DD): ");
    scanf("%s", s.dob);

    printf("Interest (IEEE/ACM/Both): ");
    scanf("%s", s.interest);

    
    students[count++] = s;
    
    
    appendToFile(s, DB_FILE);
    printf("Student registered and saved.\n");
}

void updateStudent() {
    int id;
    printf("Enter Student ID to update: ");
    scanf("%d", &id);

    int idx = findStudentIndex(id);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("Found: %s (%s)\n", students[idx].name, students[idx].batch);
    printf("1. Update Batch\n2. Update Type\nChoice: ");
    int choice;
    scanf("%d", &choice);

    getchar(); 
    if (choice == 1) {
        printf("New Batch: ");
        fgets(students[idx].batch, 20, stdin);
        students[idx].batch[strcspn(students[idx].batch, "\n")] = 0;
    } else if (choice == 2) {
        printf("New Type: ");
        scanf("%s", students[idx].type);
    }

    saveDatabase(DB_FILE); 
}

void deleteStudent() {
    int id;
    printf("Enter Student ID to delete: ");
    scanf("%d", &id);

    int idx = findStudentIndex(id);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }

    
    for (int i = idx; i < count - 1; i++) {
        students[i] = students[i+1];
    }
    count--;

    saveDatabase(DB_FILE);
    printf("Student deleted and database rewritten.\n");
}

void viewAll() {
    printf("\n%-5s %-20s %-10s %-10s %-12s\n", "ID", "Name", "Batch", "Type", "Interest");
    printf("----------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-20s %-10s %-10s %-12s\n", 
            students[i].id, students[i].name, students[i].batch, 
            students[i].type, students[i].interest);
    }
    printf("Total Records: %d\n", count);
}

void generateReport() {
    char batch[20];
    printf("Enter Batch to filter (CS/SE/Cyber/AI): ");
    getchar(); 
    fgets(batch, 20, stdin);
    batch[strcspn(batch, "\n")] = 0;

    printf("\n--- Report for Batch: %s ---\n", batch);
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].batch, batch) == 0) {
            printf("%d: %s [%s]\n", students[i].id, students[i].name, students[i].type);
            found++;
        }
    }
    printf("Total in %s: %d\n", batch, found);
}

void autoPopulate() {
    
    const char *batches[] = {"CS", "SE", "AI", "Cyber"};
    const char *types[] = {"IEEE", "ACM"};
    
    printf("Auto-populating 20 records...\n");
    for (int i = 0; i < 20; i++) {
        if (count == capacity) expand_capacity();
        
        Student s;
        s.id = 1000 + i + count; 
        sprintf(s.name, "Student_%d", s.id);
        strcpy(s.batch, batches[i % 4]);
        strcpy(s.type, types[i % 2]);
        strcpy(s.reg_date, "2023-01-01");
        strcpy(s.dob, "2000-01-01");
        strcpy(s.interest, "Both");

        students[count++] = s;
    }
    saveDatabase(DB_FILE);
}

int main() {
    loadDatabase(DB_FILE);

    int choice;
    while(1) {
        printf("\n=== Membership Manager ===\n");
        printf("1. Register Student\n");
        printf("2. Update Student\n");
        printf("3. Delete Student\n");
        printf("4. View All\n");
        printf("5. Batch Report\n");
        printf("6. Auto-Populate (Stress Test)\n");
        printf("7. Exit\n");
        printf("Select: ");
        
        if (scanf("%d", &choice) != 1) break;

        switch(choice) {
            case 1: addStudent(); break;
            case 2: updateStudent(); break;
            case 3: deleteStudent(); break;
            case 4: viewAll(); break;
            case 5: generateReport(); break;
            case 6: autoPopulate(); break;
            case 7: 
                saveDatabase(DB_FILE); 
                if (students) free(students);
                printf("Exiting.\n");
                return 0;
            default: printf("Invalid option.\n");
        }
    }
    return 0;
}
