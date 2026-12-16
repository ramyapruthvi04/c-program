#include <stdio.h>
#define MAX 10

int s[MAX], top = -1;

void loadPlate(int w)
{
    if (top == MAX-1)
        printf("Bar full. Cannot load more plates.\n");
    else s[++top] = w;
}

void removePlate()
{
    if (top == -1) printf("No plates on the bar.\n");
    else printf("Removed plate: %d kg\n", s[top--]);
}

void topPlate()
{
    if (top == -1) printf("Bar has no plates.\n");
    else printf("Outermost plate: %d kg\n", s[top]);
}

void display()
{
    int i, total = 20;
    if (top == -1) printf("Bar has no plates.\n");
    else {
        printf("Bar (outermost first): [");
        for (i = top; i >= 0; i--) {
            printf("%d", s[i]);
            total += s[i];
            if (i > 0) printf(", ");
        }
        printf("]\n");
    }
    printf("Total weight: %d kg\n", total);
}

int main()
{
    int ch, w;
    do {
        printf("\n1.Load  2.Remove  3.Top  4.Display  5.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1:
                printf("Enter plate weight: ");
                scanf("%d", &w);
                if (w <= 0) printf("Invalid weight.\n");
                else loadPlate(w);
                break;
            case 2: removePlate(); break;
            case 3: topPlate(); break;
            case 4: display(); break;
            case 5: printf("Exit\n"); break;
            default: printf("Invalid choice\n");
        }
    } while (ch != 5);

    return 0;
}