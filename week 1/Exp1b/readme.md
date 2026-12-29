#include <stdio.h>
#include <dirent.h>

int main()
{
    DIR *d;
    struct dirent *dir;

    d = opendir(".");

    if (d == NULL)
    {
        printf("Unable to open directory");
        return 1;
    }

    while ((dir = readdir(d)) != NULL)
    {
        if (dir->d_name[0] != '.')
        {
            printf("%s\n", dir->d_name);
        }
    }

    closedir(d);
    return 0;
}

![output](ls.png)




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

![output](cd.png)

#include <stdio.h>
#include <string.h>

#define MAX_LINE 1024

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s <pattern> <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[2], "r");

    if (!fp)
    {
        perror("fopen");
        return 1;
    }

    char line[MAX_LINE];
    int line_num = 1;

    while (fgets(line, sizeof(line), fp))
    {
        if (strstr(line, argv[1]) != NULL)
        {
            printf("%d: %s", line_num, line);
        }

        line_num++;
    }

    fclose(fp);
    return 0;
}

![output](grep.png)