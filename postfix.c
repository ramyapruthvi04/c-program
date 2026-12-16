
#include <stdio.h>
#include <math.h>
#include <ctype.h>
#define MAX 100

int s[MAX], top = -1;

void evaluatePostfix(char exp[])
{
    int i, a, b, r;
    char c;

    for (i = 0; exp[i] != '\0'; i++)
    {
        c = exp[i];

        if (isdigit(c))
            s[++top] = c - '0';

        else if (c == '+' || c == '-' || c == '*' ||
                 c == '/' || c == '^')
        {
            if (top < 1)
            {
                printf("Error: Insufficient operands\n");
                return;
            }

            b = s[top--];
            a = s[top--];

            switch (c)
            {
                case '+': r = a + b; break;
                case '-': r = a - b; break;
                case '*': r = a * b; break;

                case '/':
                    if (b == 0)
                    {
                        printf("Error: Division by zero\n");
                        return;
                    }
                    r = a / b;
                    break;

                case '^': r = pow(a, b); break;
            }

            s[++top] = r;
        }
        else
        {
            printf("Error: Invalid character\n");
            return;
        }
    }

    if (top == 0)
        printf("Result = %d\n", s[top]);
    else
        printf("Error: Too many operands\n");
}

int main()
{
    char exp[MAX];

    printf("Enter postfix expression: ");
    scanf("%99s", exp);

    evaluatePostfix(exp);

    return 0;
}
