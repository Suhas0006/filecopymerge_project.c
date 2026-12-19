#include <stdio.h>
#include <string.h>

#define SIZE 1000

// Function to copy a file
void copyFile()
{
    FILE *src, *dest;
    int ch;

    src = fopen("source.txt", "r");

    if (src == NULL)
    {
        printf("Error opening source file!\n");
        return;
    }

    dest = fopen("copy.txt", "w");

    if (dest == NULL)
    {
        printf("Error opening destination file!\n");
        fclose(src);
        return;
    }

    while ((ch = fgetc(src)) != EOF)
    {
        if (fputc(ch, dest) == EOF)
        {
            printf("Writing error!\n");
            fclose(src);
            fclose(dest);
            return;
        }
    }

    if (ferror(src))
        printf("Reading error!\n");
    else
        printf("File copied successfully!\n");

    fclose(src);
    fclose(dest);
}

// Function to merge files
void mergeFiles()
{
    FILE *f1, *f2, *out;
    char line[SIZE];
    int error = 0;
    char last = '\n';

    f1 = fopen("file1.txt", "r");
    f2 = fopen("file2.txt", "r");

    if (f1 == NULL || f2 == NULL)
    {
        printf("Error opening input files!\n");

        if (f1 != NULL) fclose(f1);
        if (f2 != NULL) fclose(f2);
        return;
    }

    out = fopen("merged.txt", "w");

    if (out == NULL)
    {
        printf("Error creating merged file!\n");
        fclose(f1);
        fclose(f2);
        return;
    }

    while (fgets(line, SIZE, f1) != NULL)
    {
        if (fputs(line, out) == EOF)
        {
            error = 1;
            break;
        }
        last = line[strlen(line) - 1];
    }

    if (ferror(f1))
        error = 1;

    // Add a newline if file1 does not end with one.
    if (!error && last != '\n')
    {
        if (fputc('\n', out) == EOF)
            error = 1;
    }

    while (!error && fgets(line, SIZE, f2) != NULL)
    {
        if (fputs(line, out) == EOF)
        {
            error = 1;
            break;
        }
    }

    if (ferror(f2) || ferror(out))
        error = 1;

    if (error)
        printf("Error reading or writing files!\n");
    else
        printf("Files merged successfully!\n");

    fclose(f1);
    fclose(f2);
    fclose(out);
}

// Function to display line numbers
void lineNumberViewer()
{
    FILE *fp;
    char line[SIZE];
    int count = 1;
    int startOfLine = 1;

    fp = fopen("source.txt", "r");

    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    printf("\nLine Numbered Content:\n");

    while (fgets(line, SIZE, fp) != NULL)
    {
        if (startOfLine)
            printf("%d: ", count++);

        fputs(line, stdout);

        // The next chunk starts a new line only if this chunk has a newline.
        startOfLine = (strchr(line, '\n') != NULL);
    }

    if (!startOfLine)
        printf("\n");

    if (ferror(fp))
        printf("\nReading error!\n");

    fclose(fp);
}

int main()
{
    int choice;
    int c;

    do
    {
        printf("\n===== FILE UTILITY PROJECT =====\n");
        printf("1. Copy File\n");
        printf("2. Merge Files\n");
        printf("3. Line Numbered Viewer\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");
            while ((c = getchar()) != '\n' && c != EOF)
                ;

            if (c == EOF)
                return 1;

            choice = 0;
            continue;
        }

        switch (choice)
        {
            case 1:
                copyFile();
                break;

            case 2:
                mergeFiles();
                break;

            case 3:
                lineNumberViewer();
                break;

            case 4:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}
