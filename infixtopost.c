
#include <stdio.h>
#define MAX 100

char stack[MAX], post[MAX];
int top = -1;

int prec(char c)
{
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

int main()
{
    char infix[MAX], c;
    int i, j = 0, valid = 1;

    printf("Enter infix expression: ");
    scanf("%99s", infix);

    for (i = 0; infix[i] != '\0'; i++)
    {
        c = infix[i];

        if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
            post[j++] = c;

        else if (c == '(')
            stack[++top] = c;

        else if (c == ')')
        {
            while (top != -1 && stack[top] != '(')
                post[j++] = stack[top--];

            if (top == -1)
            {
                printf("Error: Mismatched parentheses\n");
                valid = 0;
                break;
            }
            top--;
        }

        else if (c == '+' || c == '-' || c == '*' ||
                 c == '/' || c == '^')
        {
            while (top != -1 && stack[top] != '(' &&
                  (prec(stack[top]) > prec(c) ||
                  (prec(stack[top]) == prec(c) && c != '^')))
                post[j++] = stack[top--];

            stack[++top] = c;
        }

        else
        {
            printf("Error: Invalid character '%c'\n", c);
            valid = 0;
            break;
        }
    }

    if (valid)
    {
        for (i = 0; i <= top; i++)
        {
            if (stack[i] == '(')
            {
                printf("Error: Mismatched parentheses\n");
                valid = 0;
                break;
            }
        }
    }

    if (valid)
    {
        while (top != -1)
            post[j++] = stack[top--];

        post[j] = '\0';

        printf("Postfix expression: %s\n", post);
    }

    return 0;
}
