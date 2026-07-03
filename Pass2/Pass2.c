#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main() {
    char label[10], opcode[10], operand[10], symbol[10], code[10], mnemonic[10];
    int address, loc, i;
    FILE *fp1, *fp2, *fp3, *fp4, *fp5;
    fp1 = fopen("out.txt", "r");
    fp2 = fopen("optab.txt", "r");
    fp3 = fopen("symtbl.txt", "r");
    fp4 = fopen("objcode.txt", "w");
    fp5 = fopen("length.txt", "r");
    if (!fp1 || !fp2 || !fp3 || !fp4 || !fp5) {
        printf("Error opening one of the files.\n");
        return 1;
    }
    int startAddr, programLength;
    fscanf(fp1, "%s\t%s\t%s", label, opcode, operand);
    if (strcmp(opcode, "START") == 0) {
        startAddr = atoi(operand);
        fscanf(fp5, "%d", &programLength);
        fprintf(fp4, "H^%s^%06d^%06d\n", label,
                startAddr, programLength);
        fscanf(fp1, "%d\t%s\t%s\t%s", &loc,
               label, opcode, operand);
    }
    fprintf(fp4, "T^");
    int textStartAddr = loc;
    fprintf(fp4, "%06d^", textStartAddr);
    int byteCount = 0;
    long textRecordPos = ftell(fp4);
    fprintf(fp4, "XX^");
    while (strcmp(opcode, "END") != 0) {
        int found = 0;
        rewind(fp2);
        while (fscanf(fp2, "%s\t%s", code, mnemonic) != EOF)
        {
            if (strcmp(opcode, code) == 0)
            {
                rewind(fp3);
                while (fscanf(fp3, "%s\t%d", symbol, &address) != EOF)
                {
                    if (strcmp(operand, symbol) == 0)
                    {
                        fprintf(fp4, "%s%04d^", mnemonic, address);
                        byteCount += 3;
                        found = 1;
                        break;
                    }
                }
                break;
            }
        }
        if (!found)
        {
            if (strcmp(opcode, "WORD") == 0)
            {
                fprintf(fp4, "%06d^", atoi(operand));
                byteCount += 3;
            }
            else if (strcmp(opcode, "BYTE") ==
                     0)
            {
                if (operand[0] == 'C')
                {
                    for (i = 2; operand[i] != '\''; i++)
                    {
                        fprintf(fp4, "%02X", operand[i]);
                        byteCount += 1;
                    }
                    fprintf(fp4, "^");
                }
                else if (operand[0] == 'X')
                {
                    for (i = 2; operand[i] != '\''; i++)
                    {
                        fprintf(fp4, "%c", operand[i]);
                        byteCount += 1;
                    }
                    fprintf(fp4, "^");
                }
            }
        }
        fscanf(fp1, "%d\t%s\t%s\t%s", &loc,
               label, opcode, operand);
    }

    long endPos = ftell(fp4);
    fseek(fp4, textRecordPos, SEEK_SET);
    fprintf(fp4, "%02X", byteCount);
    fseek(fp4, endPos, SEEK_SET);

    fprintf(fp4, "\nE^%06d\n", startAddr);
    fclose(fp1);
    fclose(fp2);
    fclose(fp3);
    fclose(fp4);
    fclose(fp5);
    printf("Pass 2 complete. Object code generated in objcode.txt\n");
    return 0;
}