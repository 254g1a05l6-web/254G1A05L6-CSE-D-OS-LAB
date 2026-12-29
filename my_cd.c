#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./my_cd <directory>\n");
        return 1;
    }

    if (chdir(argv[1]) == 0)
    {
        printf("Directory changed successfully\n");
    }
    else
    {
        perror("cd");
    }

    return 0;
}
