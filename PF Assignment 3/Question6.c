#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int studentID;
    char fullName[100];
    char batch[20];
    char membershipType[6];
    char registrationDate[11];
    char dob[11];
    char interest[6];
} Student;

Student *students = NULL;
int StudentCount = 0;

void loadDatabase(const char *filename) {
    FILE *fptr = fopen(filename,"rb");
    if(fptr == NULL){
        printf("No data in File!\n");
        return;
    }
    Student temp;
    StudentCount = 0;
    students = NULL;
    while(fread(&temp, sizeof(Student), 1, fptr) == 1) {
        Student *newarr = realloc(students, (StudentCount+1)*sizeof(Student));
        if(newarr == NULL){
            printf("Could not allocate memory!\n");
            free(students);
            fclose(fptr);
            exit(1);
        }
        students = newarr;
        students[StudentCount++] = temp;
    }
    fclose(fptr);
}

void saveDataBase(const char *filename){
    FILE *fptr = fopen(filename,"wb");
    if(fptr == NULL){
        printf("Could not open file!\n");
        return;
    }
    fwrite(students, sizeof(Student), StudentCount, fptr);
    fclose(fptr);
}

void addStudent(Student s,const char *filename){
    for(int i = 0; i<StudentCount; i++){
        if(s.studentID == students[i].studentID){
            printf("Error: Student ID %d already exists!\n", s.studentID);
            return;    
        }
    }
    Student *temp = realloc(students, (StudentCount+1)*sizeof(Student));
    if(temp == NULL){
        printf("Could not allocate memory!\n");
        return;
    }
    students = temp;
    students[StudentCount++] = s;
    saveDataBase(filename);
}

void updateStudent(int StudentID){
    int found = -1;
    for(int i = 0; i<StudentCount; i++){
        if(students[i].studentID == StudentID) found = i;
    }
    if(found == -1){
        printf("Student ID %d not found!\n", StudentID);
        return;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    printf("Current Batch: %s\n", students[found].batch);
    printf("Enter new Batch (CS/SE/Cyber Security/AI): ");
    fgets(students[found].batch, sizeof(students[found].batch), stdin);
    students[found].batch[strcspn(students[found].batch,"\n")] = '\0';
    printf("Current Membership Type: %s\n", students[found].membershipType);
    printf("Enter new Membership Type (IEEE/ACM): ");
    fgets(students[found].membershipType, sizeof(students[found].membershipType), stdin);
    students[found].membershipType[strcspn(students[found].membershipType,"\n")] = '\0';
}

void deleteStudent(int StudentID){
    int found = -1;
    for(int i = 0; i<StudentCount; i++){
        if(students[i].studentID == StudentID) found = i;
    }
    if(found == -1){
        printf("Student ID %d not found!\n", StudentID);
        return;
    }
    for(int i = found; i < StudentCount-1; i++) students[i] = students[i+1];
    StudentCount--;
    if(StudentCount <= 0){
        free(students);
        students = NULL;
        StudentCount = 0;
    } else {
        Student *temp = realloc(students, StudentCount * sizeof(Student));
        if(temp != NULL){
            students = temp;
        } else {
            printf("WARNING: realloc failed after delete!\n");
        }
    }
}

void DisplayRegistrations(){
    if(StudentCount == 0){
        printf("No Students have Registered!\n");
        return;
    }
    printf("\nID\tName\t\tBatch\t\tMembership\tRegDate\t\tDOB\t\tInterest\n\n");
    for(int i = 0; i<StudentCount; i++){
        printf("%d\t%-16s\t%-12s\t%-8s\t%-10s\t%-10s\t%-6s\n",
               students[i].studentID, students[i].fullName,
               students[i].batch, students[i].membershipType,
               students[i].registrationDate, students[i].dob,
               students[i].interest);
    }
}

void BatchReport(){
    char batch[20], MembershipType[6];
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    printf("Enter Batch (CS, SE, Cyber Security, AI): ");
    fgets(batch, sizeof(batch), stdin);
    batch[strcspn(batch,"\n")] = '\0';
    printf("Enter Membership Type (IEEE / ACM / all for no filter): ");
    fgets(MembershipType, sizeof(MembershipType), stdin);
    MembershipType[strcspn(MembershipType,"\n")] = '\0';
    printf("\nID\tName\tMembership\tInterest\n");
    for(int i = 0; i<StudentCount; i++){
        if(strcmp(MembershipType,"all") == 0 || strcmp(students[i].membershipType, MembershipType) == 0){
            printf("%d\t%s\t%s\t%s\n", students[i].studentID, students[i].fullName, students[i].membershipType, students[i].interest);
        }
    }
}

int main(){
    const char *filename = "members.dat";
    loadDatabase(filename);
    int choice;
    while(1){
        printf("\n--- IEEE/ACM Membership System ---\n");
        printf("1. Register new student\n");
        printf("2. Update student\n");
        printf("3. Delete student\n");
        printf("4. View all students\n");
        printf("5. Generate batch-wise report\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();
        if(choice == 1){
            Student s;
            printf("Enter Student ID: ");
            scanf("%d", &s.studentID);
            getchar();
            printf("Enter Full Name: ");
            fgets(s.fullName, sizeof(s.fullName), stdin);
            s.fullName[strcspn(s.fullName, "\n")] = '\0';
            printf("Enter Batch (CS/SE/Cyber Security/AI): ");
            fgets(s.batch, sizeof(s.batch), stdin);
            s.batch[strcspn(s.batch, "\n")] = '\0';
            printf("Enter Membership Type (IEEE/ACM): ");
            fgets(s.membershipType, sizeof(s.membershipType), stdin);
            s.membershipType[strcspn(s.membershipType, "\n")] = '\0';
            printf("Enter Registration Date (YYYY-MM-DD): ");
            fgets(s.registrationDate, sizeof(s.registrationDate), stdin);
            s.registrationDate[strcspn(s.registrationDate, "\n")] = '\0';
            printf("Enter Date of Birth (YYYY-MM-DD): ");
            fgets(s.dob, sizeof(s.dob), stdin);
            s.dob[strcspn(s.dob, "\n")] = '\0';
            printf("Enter Interest (IEEE/ACM/Both): ");
            fgets(s.interest, sizeof(s.interest), stdin);
            s.interest[strcspn(s.interest, "\n")] = '\0';
            addStudent(s, filename);
        } else if(choice == 2){
            int id;
            printf("Enter Student ID to update: ");
            scanf("%d", &id);
            getchar();
            updateStudent(id);
            saveDataBase(filename);
        } else if(choice == 3){
            int id;
            printf("Enter Student ID to delete: ");
            scanf("%d", &id);
            getchar();
            deleteStudent(id);
            saveDataBase(filename);
        } else if(choice == 4){
            DisplayRegistrations();
        } else if(choice == 5){
            BatchReport();
        } else if(choice == 6){
            free(students);
            printf("Exiting program...\n");
            break;
        } else {
            printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}
