#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node
{
    int empId;
    char name[50];
    struct node *left, *right;
};

struct node *root = NULL;

// Insert Employee
struct node* insertEmployee(struct node *root, int id, char name[])
{
    if (root == NULL)
    {
        struct node *newnode = malloc(sizeof(struct node));

        newnode->empId = id;
        strcpy(newnode->name, name);
        newnode->left = newnode->right = NULL;

        return newnode;
    }

    if (id < root->empId)
        root->left = insertEmployee(root->left, id, name);
    else if (id > root->empId)
        root->right = insertEmployee(root->right, id, name);
    else
        printf("Employee ID already exists.\n");

    return root;
}

// Inorder
void inorder(struct node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d %s\n", root->empId, root->name);
        inorder(root->right);
    }
}

// Preorder
void preorder(struct node *root)
{
    if (root != NULL)
    {
        printf("%d %s\n", root->empId, root->name);
        preorder(root->left);
        preorder(root->right);
    }
}

// Postorder
void postorder(struct node *root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d %s\n", root->empId, root->name);
    }
}

// Search Employee
void searchEmployee(struct node *root, int id)
{
    if (root == NULL)
        printf("Employee not found.\n");
    else if (id == root->empId)
        printf("ID: %d Name: %s\n", root->empId, root->name);
    else if (id < root->empId)
        searchEmployee(root->left, id);
    else
        searchEmployee(root->right, id);
}

// Main Function
int main()
{
    int ch, id;
    char name[50];

    while (1)
    {
        printf("\n1.Insert\n2.Inorder\n3.Preorder\n");
        printf("4.Postorder\n5.Search\n6.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter ID and Name: ");
                scanf("%d", &id);
                scanf(" %49[^\n]", name);
                root = insertEmployee(root, id, name);
                break;

            case 2:
                inorder(root);
                break;

            case 3:
                preorder(root);
                break;

            case 4:
                postorder(root);
                break;

            case 5:
                printf("Enter Employee ID: ");
                scanf("%d", &id);
                searchEmployee(root, id);
                break;

            case 6:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}