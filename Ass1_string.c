#include <stdio.h>
int main()
{
    char a[100];
    fprintf(stdout, "enter a string: ");
    fscanf(stdin, "%s", a);

    fprintf(stdout, "\n you entered the following string :   %s", a);
    fprintf(stdout, "\n");
    return 0;
}
