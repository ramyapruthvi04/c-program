#include <stdio.h>
#define MAX 5

struct Order {
    int orderId, itemCode;
};

struct Order q[MAX];
int front = -1, rear = -1;

void placeOrder()
{
    int id, code;

    if ((rear + 1) % MAX == front)
    {
        printf("Queue Overflow! Queue is full.\n");
        return;
    }

    printf("Enter Order ID and Item Code: ");
    scanf("%d%d", &id, &code);

    if (front == -1)
        front = 0;

    rear = (rear + 1) % MAX;

    q[rear].orderId = id;
    q[rear].itemCode = code;

    printf("Order placed successfully!\n");
}

void serveNext()
{
    if (front == -1)
    {
        printf("Queue Underflow! No pending orders.\n");
        return;
    }

    printf("Serving Order ID: %d\n", q[front].orderId);
    printf("Item Code: %d\n", q[front].itemCode);

    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % MAX;
}

int queueLength()
{
    if (front == -1)
        return 0;

    return (rear - front + MAX) % MAX + 1;
}

void peekNext()
{
    if (front == -1)
    {
        printf("Queue is empty! No next order.\n");
        return;
    }

    printf("Next Order ID: %d\n", q[front].orderId);
    printf("Item Code: %d\n", q[front].itemCode);
}

int main()
{
    int ch;

    while (1)
    {
        printf("\n--- Bakery Order Counter ---\n");
        printf("1. Place Order\n");
        printf("2. Serve Next Order\n");
        printf("3. Queue Length\n");
        printf("4. Peek Next Order\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                placeOrder();
                break;

            case 2:
                serveNext();
                break;

            case 3:
                printf("Pending Orders: %d\n", queueLength());
                break;

            case 4:
                peekNext();
                break;

            case 5:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}