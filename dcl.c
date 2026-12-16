#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node
{
    char name[50];
    struct node *next, *prev;
};

struct node *head = NULL, *current = NULL;

void display()
{
    struct node *temp;

    if (head == NULL)
    {
        printf("Playlist is empty.\n");
        return;
    }

    temp = head;
    printf("\nPlaylist: ");

    do
    {
        printf("%s -> ", temp->name);
        temp = temp->next;
    } while (temp != head);

    printf("(Back to First)\n");
}

void addSong(char name[])
{
    struct node *newnode, *last;

    newnode = (struct node *)malloc(sizeof(struct node));
    strcpy(newnode->name, name);

    if (head == NULL)
    {
        head = current = newnode;
        newnode->next = newnode->prev = newnode;
    }
    else
    {
        last = head->prev;

        newnode->next = head;
        newnode->prev = last;
        last->next = newnode;
        head->prev = newnode;
    }

    printf("Song added successfully.\n");
    display();
}

void removeSong(char name[])
{
    struct node *temp;

    if (head == NULL)
    {
        printf("Playlist is empty.\n");
        return;
    }

    temp = head;

    do
    {
        if (strcmp(temp->name, name) == 0)
        {
            if (temp == current)
                current = (temp->next == temp) ? NULL : temp->next;

            if (temp->next == temp)
                head = NULL;
            else
            {
                temp->prev->next = temp->next;
                temp->next->prev = temp->prev;

                if (temp == head)
                    head = temp->next;
            }

            free(temp);
            printf("Song removed successfully.\n");
            display();
            return;
        }

        temp = temp->next;

    } while (temp != head);

    printf("Song not found.\n");
}

void next()
{
    if (current == NULL)
        printf("Playlist is empty.\n");
    else
    {
        current = current->next;
        printf("Now Playing: %s\n", current->name);
    }
}

void previous()
{
    if (current == NULL)
        printf("Playlist is empty.\n");
    else
    {
        current = current->prev;
        printf("Now Playing: %s\n", current->name);
    }
}

void searchAndPlay(char name[])
{
    struct node *temp;

    if (head == NULL)
    {
        printf("Playlist is empty.\n");
        return;
    }

    temp = head;

    do
    {
        if (strcmp(temp->name, name) == 0)
        {
            current = temp;
            printf("Now Playing: %s\n", current->name);
            return;
        }

        temp = temp->next;

    } while (temp != head);

    printf("Song not found.\n");
}

int main()
{
    int ch;
    char name[50];

    while (1)
    {
        printf("\n1.Add Song\n2.Remove Song\n3.Next\n");
        printf("4.Previous\n5.Search and Play\n6.Display\n7.Exit\n");

        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter song name: ");
                scanf(" %49[^\n]", name);
                addSong(name);
                break;

            case 2:
                printf("Enter song to remove: ");
                scanf(" %49[^\n]", name);
                removeSong(name);
                break;

            case 3:
                next();
                break;

            case 4:
                previous();
                break;

            case 5:
                printf("Enter song to search: ");
                scanf(" %49[^\n]", name);
                searchAndPlay(name);
                break;

            case 6:
                display();
                break;

            case 7:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}