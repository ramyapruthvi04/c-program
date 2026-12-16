#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Coach
{
    int coachNo;
    char type[20];
    struct Coach *next;
};

struct Coach *head = NULL;

void attachCoach(int no, char type[])
{
    struct Coach *newNode, *temp;

    newNode = (struct Coach*)malloc(sizeof(struct Coach));

    newNode->coachNo = no;
    strcpy(newNode->type, type);
    newNode->next = NULL;

    if (head == NULL)
        head = newNode;
    else
    {
        temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    printf("Coach attached successfully!\n");
}

void detachCoach(int no)
{
    struct Coach *temp = head, *prev = NULL;

    while (temp != NULL && temp->coachNo != no)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Coach not found!\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("Coach detached successfully!\n");
}

void insertCoachAfter(int afterNo, int newNo, char type[])
{
    struct Coach *temp = head, *newNode;

    while (temp != NULL && temp->coachNo != afterNo)
        temp = temp->next;

    if (temp == NULL)
    {
        printf("Coach not found!\n");
        return;
    }

    newNode = (struct Coach*)malloc(sizeof(struct Coach));

    newNode->coachNo = newNo;
    strcpy(newNode->type, type);

    newNode->next = temp->next;
    temp->next = newNode;

    printf("Coach inserted successfully!\n");
}

void displayTrain()
{
    struct Coach *temp = head;

    if (head == NULL)
    {
        printf("Train has no coaches!\n");
        return;
    }

    printf("\nTrain Coaches:\n");

    while (temp != NULL)
    {
        printf("Coach No: %d  Type: %s\n",
               temp->coachNo, temp->type);

        temp = temp->next;
    }
}

int main()
{
    int ch, no, afterNo, newNo;
    char type[20];

    while (1)
    {
        printf("\n--- Train Coach Management ---\n");
        printf("1. Attach Coach\n");
        printf("2. Detach Coach\n");
        printf("3. Insert Coach After\n");
        printf("4. Display Train\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter Coach Number and Type: ");
                scanf("%d %19s", &no, type);
                attachCoach(no, type);
                break;

            case 2:
                printf("Enter Coach Number to detach: ");
                scanf("%d", &no);
                detachCoach(no);
                break;

            case 3:
                printf("Enter existing Coach Number: ");
                scanf("%d", &afterNo);

                printf("Enter New Coach Number and Type: ");
                scanf("%d %19s", &newNo, type);

                insertCoachAfter(afterNo, newNo, type);
                break;

            case 4:
                displayTrain();
                break;

            case 5:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}