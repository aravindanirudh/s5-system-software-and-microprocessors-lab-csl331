#include <stdio.h>
#include <string.h>
#include <stdlib.h>
void main() {
    FILE *fp;
    int i, staddr1, j;
    char line[50], staddr[10];
    fp = fopen("objcode.txt", "r");
    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return;
    }

    while (fscanf(fp, "%s", line) != EOF)
    {
        if (line[0] == 'T')
        {
            for (i = 2,
                j = 0;
                 i <
                     8 &&
                 j < 6;
                 i++, j++)
                staddr[j] = line[i];
            staddr[j] = '\0';
            staddr1 = strtol(staddr, NULL, 16);
            i = 12;
            while (line[i] != '$' && line[i] != '\0')
            {
                if (line[i] != '^')
                {
                    printf("%06X \t %c%c\n", staddr1,
                           line[i], line[i + 1]);
                    staddr1++;
                    i += 2;
                }
                else
                {
                    i++;
                }
            }
        }
        else if (line[0] == 'E')
        {
        }
    }
    fclose(fp);
}
