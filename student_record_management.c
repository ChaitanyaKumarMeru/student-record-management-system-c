#include <stdio.h>
#include <string.h>
#include <errno.h>

#define FILE_NAME "students.txt"
#define MAX 100

struct Student
{
    int id;
    char name[50];
    float marks;
};

void clearInput()
{
    int ch;
    while((ch = getchar()) != '\n' && ch != EOF);
}

int validName(char name[])
{
    int i;

    if(strlen(name) == 0)
        return 0;

    for(i = 0; name[i] != '\0'; i++)
    {
        if(name[i] == '|')
            return 0;

        if(name[i] != ' ' && name[i] != '\t' &&
           name[i] != '\r' && name[i] != '\v' &&
           name[i] != '\f')
            return 1;
    }

    return 0;
}

int readName(char name[])
{
    int ch;
    while(1)
    {
        printf("Enter Student Name: ");

        if(fgets(name, 50, stdin) == NULL)
            return 0;

        if(strchr(name, '\n') == NULL)
        {
            ch = getchar();

            if(ch != '\n' && ch != EOF)
            {
                clearInput();
                printf("Name is too long! Enter again.\n");
                continue;
            }
        }
        else
        {
            name[strcspn(name, "\n")] = '\0';
        }

        if(!validName(name))
        {
            printf("Enter a valid name without the | character!\n");
            continue;
        }

        return 1;
    }
}

int loadStudents(struct Student s[])
{
    FILE *fp;
    int n, i, j;
    char extra;

    fp = fopen(FILE_NAME, "r");

    if(fp == NULL)
    {
        if(errno == ENOENT)
            return 0;

        return -1;
    }

    if(fscanf(fp, "Total Students: %d", &n) != 1)
    {
        fclose(fp);
        return -1;
    }

    if(n < 0 || n > MAX)
    {
        fclose(fp);
        return -1;
    }

    for(i = 0; i < n; i++)
    {
        if(fscanf(fp, " %d|%49[^|\n]|%f",
                  &s[i].id, s[i].name, &s[i].marks) != 3)
        {
            fclose(fp);
            return -1;
        }

        if(s[i].id <= 0 || !validName(s[i].name) ||
           s[i].marks != s[i].marks ||
           s[i].marks < 0 || s[i].marks > 100)
        {
            fclose(fp);
            return -1;
        }

        for(j = 0; j < i; j++)
        {
            if(s[i].id == s[j].id)
            {
                fclose(fp);
                return -1;
            }
        }
    }

    if(fscanf(fp, " %c", &extra) == 1)
    {
        fclose(fp);
        return -1;
    }

    fclose(fp);
    return n;
}

int saveStudents(struct Student s[], int n)
{
    FILE *fp;
    int i;

    if(n < 0 || n > MAX)
        return 0;

    fp = fopen(FILE_NAME, "w");

    if(fp == NULL)
    {
        printf("\nFile opening failed!");
        return 0;
    }

    if(fprintf(fp, "Total Students: %d\n\n", n) < 0)
    {
        fclose(fp);
        return 0;
    }

    for(i = 0; i < n; i++)
    {
        if(fprintf(fp, "%d|%s|%.2f\n",
                   s[i].id, s[i].name, s[i].marks) < 0)
        {
            fclose(fp);
            return 0;
        }
    }

    if(fclose(fp) != 0)
        return 0;

    return 1;
}

int checkDuplicateID(struct Student s[], int n, int id)
{
    int i;

    for(i = 0; i < n; i++)
    {
        if(s[i].id == id)
            return 1;
    }

    return 0;
}

int createStudents(struct Student s[], int n)
{
    struct Student temp[MAX];
    int choice, count, i, tempN = 0;

    if(n > 0)
    {
        printf("\nStudent records already exist!\n");
        printf("1. Replace existing records\n");
        printf("2. Keep existing and add new students\n");
        printf("Enter your choice: ");

        if(scanf("%d", &choice) != 1)
        {
            clearInput();
            printf("\nInvalid input!");
            return n;
        }

        clearInput();

        if(choice == 1)
            tempN = 0;
        else if(choice == 2)
        {
            tempN = n;

            for(i = 0; i < n; i++)
                temp[i] = s[i];
        }
        else
        {
            printf("\nInvalid choice!");
            return n;
        }
    }

    printf("\nHow many students do you want to enter? ");

    if(scanf("%d", &count) != 1)
    {
        clearInput();
        printf("\nInvalid input!");
        return n;
    }

    clearInput();

    if(count <= 0 || count > MAX - tempN)
    {
        printf("\nInvalid number of students!");
        return n;
    }

    for(i = 0; i < count; i++)
    {
        printf("\nStudent %d Details\n", tempN + 1);

        while(1)
        {
            printf("Enter Student ID: ");

            if(scanf("%d", &temp[tempN].id) != 1)
            {
                clearInput();
                printf("\nInvalid ID!");
                return n;
            }

            clearInput();

            if(temp[tempN].id <= 0)
            {
                printf("ID must be positive!\n");
                continue;
            }

            if(checkDuplicateID(temp, tempN, temp[tempN].id))
            {
                printf("ID already exists! Enter another ID.\n");
                continue;
            }

            break;
        }

        if(!readName(temp[tempN].name))
            return n;

        while(1)
        {
            printf("Enter Student Marks (0-100): ");

            if(scanf("%f", &temp[tempN].marks) != 1)
            {
                clearInput();
                printf("\nInvalid marks!");
                return n;
            }

            clearInput();

            if(temp[tempN].marks != temp[tempN].marks ||
               temp[tempN].marks < 0 ||
               temp[tempN].marks > 100)
            {
                printf("Marks must be between 0 and 100!\n");
                continue;
            }

            break;
        }

        tempN++;
    }

    if(saveStudents(temp, tempN))
    {
        for(i = 0; i < tempN; i++)
            s[i] = temp[i];

        printf("\nStudent records saved successfully!");
        return tempN;
    }

    printf("\nUnable to save student records!");
    return n;
}

int addStudent(struct Student s[], int n)
{
    if(n >= MAX)
    {
        printf("\nDatabase is full!");
        return n;
    }

    while(1)
    {
        printf("\nEnter Student ID: ");

        if(scanf("%d", &s[n].id) != 1)
        {
            clearInput();
            printf("\nInvalid ID!");
            return n;
        }

        clearInput();

        if(s[n].id <= 0)
        {
            printf("ID must be positive!\n");
            continue;
        }

        if(checkDuplicateID(s, n, s[n].id))
        {
            printf("ID already exists! Enter another ID.\n");
            continue;
        }

        break;
    }

    if(!readName(s[n].name))
        return n;

    while(1)
    {
        printf("Enter Student Marks (0-100): ");

        if(scanf("%f", &s[n].marks) != 1)
        {
            clearInput();
            printf("\nInvalid marks!");
            return n;
        }

        clearInput();

        if(s[n].marks != s[n].marks ||
           s[n].marks < 0 || s[n].marks > 100)
        {
            printf("Marks must be between 0 and 100!\n");
            continue;
        }

        break;
    }

    if(saveStudents(s, n + 1))
    {
        n++;
        printf("\nStudent added successfully!");
    }
    else
        printf("\nUnable to save student!");

    return n;
}
void displayStudents(struct Student s[], int n)
{
    int i;

    if(n == 0)
    {
        printf("\nNo student records available!");
        return;
    }

    printf("\n========== STUDENT RECORDS ==========\n");

    printf("\nS.No | Student ID | Name       | Marks\n");
    printf("-------------------------------------\n");

    for(i = 0; i < n; i++)
    {
        printf("%-4d | %-10d | %-10s | %.2f\n",
               i + 1, s[i].id, s[i].name, s[i].marks);
    }
}
void searchStudent(struct Student s[], int n)
{
    int id, i;

    if(n == 0)
    {
        printf("\nNo student records available!");
        return;
    }

    printf("\nEnter Student ID to search: ");

    if(scanf("%d", &id) != 1)
    {
        clearInput();
        printf("\nInvalid ID!");
        return;
    }

    clearInput();

    for(i = 0; i < n; i++)
    {
        if(s[i].id == id)
        {
            printf("\nStudent Found!");
            printf("\nID: %d", s[i].id);
            printf("\nName: %s", s[i].name);
            printf("\nMarks: %.2f\n", s[i].marks);
            return;
        }
    }

    printf("\nStudent Not Found!");
}

void updateStudent(struct Student s[], int n)
{
    struct Student oldStudent;
    int id, i;

    if(n == 0)
    {
        printf("\nNo student records available!");
        return;
    }

    printf("\nEnter Student ID to update: ");

    if(scanf("%d", &id) != 1)
    {
        clearInput();
        printf("\nInvalid ID!");
        return;
    }

    clearInput();

    for(i = 0; i < n; i++)
    {
        if(s[i].id == id)
        {
            oldStudent = s[i];

            if(!readName(s[i].name))
            {
                s[i] = oldStudent;
                return;
            }

            while(1)
            {
                printf("Enter New Marks (0-100): ");

                if(scanf("%f", &s[i].marks) != 1)
                {
                    clearInput();
                    s[i] = oldStudent;
                    printf("\nInvalid marks!");
                    return;
                }

                clearInput();

                if(s[i].marks != s[i].marks ||
                   s[i].marks < 0 || s[i].marks > 100)
                {
                    printf("Marks must be between 0 and 100!\n");
                    continue;
                }

                break;
            }

            if(saveStudents(s, n))
                printf("\nStudent updated successfully!");
            else
            {
                s[i] = oldStudent;
                printf("\nUnable to save changes!");
            }

            return;
        }
    }

    printf("\nStudent Not Found!");
}

int deleteStudent(struct Student s[], int n)
{
    struct Student deletedStudent;
    int id, choice, i, j;

    if(n == 0)
    {
        printf("\nNo student records available!");
        return n;
    }

    printf("\nEnter Student ID to delete: ");

    if(scanf("%d", &id) != 1)
    {
        clearInput();
        printf("\nInvalid ID!");
        return n;
    }

    clearInput();

    for(i = 0; i < n; i++)
    {
        if(s[i].id == id)
        {
            printf("\nAre you sure you want to delete this record?");
            printf("\n1. Yes");
            printf("\n2. No");
            printf("\nEnter your choice: ");

            if(scanf("%d", &choice) != 1)
            {
                clearInput();
                printf("\nInvalid choice!");
                return n;
            }

            clearInput();

            if(choice == 2)
            {
                printf("\nDeletion cancelled!");
                return n;
            }

            if(choice != 1)
            {
                printf("\nInvalid choice!");
                return n;
            }

            deletedStudent = s[i];

            for(j = i; j < n - 1; j++)
                s[j] = s[j + 1];

            n--;

            if(saveStudents(s, n))
                printf("\nStudent deleted successfully!");
            else
            {
                for(j = n; j > i; j--)
                    s[j] = s[j - 1];

                s[i] = deletedStudent;
                n++;

                printf("\nUnable to save changes!");
            }

            return n;
        }
    }

    printf("\nStudent Not Found!");
    return n;
}

int main()
{
    struct Student s[MAX];
    int n, choice;

    n = loadStudents(s);

    if(n == -1)
    {
        printf("\nStudent database contains invalid or corrupted data!");
        printf("\nPlease check the students.txt file.");
        return 1;
    }

    do
    {
        printf("\n\n===== STUDENT DATABASE SYSTEM =====\n");

        printf("\n1. Create Students");
        printf("\n2. Add Student");
        printf("\n3. Display Students");
        printf("\n4. Search Student");
        printf("\n5. Update Student");
        printf("\n6. Delete Student");
        printf("\n7. Exit");

        printf("\n\nEnter your choice: ");

        if(scanf("%d", &choice) != 1)
        {
            if(feof(stdin))
                break;

            clearInput();
            printf("\nInvalid input! Enter an integer.");
            continue;
        }

        clearInput();

        switch(choice)
        {
            case 1:
                n = createStudents(s, n);
                break;

            case 2:
                n = addStudent(s, n);
                break;

            case 3:
                displayStudents(s, n);
                break;

            case 4:
                searchStudent(s, n);
                break;

            case 5:
                updateStudent(s, n);
                break;

            case 6:
                n = deleteStudent(s, n);
                break;

            case 7:
                printf("\nThank you for using Student Database!");
                break;

            default:
                printf("\nInvalid choice!");
        }

    } while(choice != 7);

    return 0;
}
    