
#include <stdio.h>
#include <dirent.h>
#include <string.h>

int main()
{
    int choice, ch;
    char src[100], dest[100], word[100];
    char line[500];
    FILE *fp, *fp1;
    DIR *d;
    struct dirent *dir;

    printf("\n1. ls");
    printf("\n2. cp");
    printf("\n3. grep");
    printf("\n4. touch");
    printf("\n5. cat");
    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            d = opendir(".");
            if(d != NULL)
            {
                while((dir = readdir(d)) != NULL)
                    printf("%s\n", dir->d_name);
                closedir(d);
            }
            break;

        case 2:
            printf("Enter source file: ");
            scanf("%99s", src);

            printf("Enter destination file: ");
            scanf("%99s", dest);

            fp = fopen(src, "r");
            if(fp == NULL)
            {
                printf("File not found");
                break;
            }

            fp1 = fopen(dest, "w");
            if(fp1 == NULL)
            {
                printf("Cannot create file");
                fclose(fp);
                break;
            }

            while((ch = fgetc(fp)) != EOF)
                fputc(ch, fp1);

            fclose(fp);
            fclose(fp1);
            printf("File copied successfully");
            break;

        case 3:
            printf("Enter filename: ");
            scanf("%99s", src);

            printf("Enter word to search: ");
            scanf("%99s", word);

            fp = fopen(src, "r");
            if(fp == NULL)
            {
                printf("File not found");
                break;
            }

            while(fgets(line, sizeof(line), fp))
            {
                if(strstr(line, word) != NULL)
                    printf("%s", line);
            }

            fclose(fp);
            break;

        case 4:
            printf("Enter filename: ");
            scanf("%99s", src);

            fp = fopen(src, "a");
            if(fp != NULL)
            {
                fclose(fp);
                printf("File created successfully");
            }
            else
                printf("File creation failed");
            break;

        case 5:
            printf("Enter filename: ");
            scanf("%99s", src);

            fp = fopen(src, "r");
            if(fp == NULL)
            {
                printf("File not found");
                break;
            }

            while(fgets(line, sizeof(line), fp))
                printf("%s", line);

            fclose(fp);
            break;

        default:
            printf("Invalid choice");
    }

    return 0;
}

