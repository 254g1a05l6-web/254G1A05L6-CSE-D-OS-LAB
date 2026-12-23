# exp1b
## UNIX COMMANDS
### CP,LS,GREP COMMANDS


#include <stdio.h>
#include <dirent.h>
#include <string.h>

int main()
{
    int ch;
    char src[100], dest[100], word[100];
    char line[500];
    FILE *fp, *fp1;
    DIR *d;
    struct dirent *dir;

    printf("\n1. LS\n2. CP\n3. GREP");
    printf("\n4. TOUCH\n5. CAT");
    printf("\nEnter choice: ");
    scanf("%d", &ch);

    switch(ch)
    {
        case 1:
            d = opendir(".");
            if(d)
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
                printf("Source file not found");
                break;
            }

            fp1 = fopen(dest, "w");
            if(fp1 == NULL)
            {
                printf("Cannot create destination file");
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
                if(strstr(line, word))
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