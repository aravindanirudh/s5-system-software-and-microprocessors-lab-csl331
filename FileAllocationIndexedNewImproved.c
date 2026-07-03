#include<stdio.h>
#define max 50
int main () {
    int diskBlocks[max]={0}, indexBlockList[max] , fileLengthList[max];
    int i, j, choice, indexBlock, fileLength, dataBlock, fileCount=0;

    do {
        // Enter index block number
        printf("Enter the index block of file %d : ",fileCount+1);
        scanf("%d",&indexBlock);
        
        // Check if that index block is already allocated
        if(diskBlocks[indexBlock]==1) {
            printf("Error: Block %d is already allocated! Try again.\n", indexBlock);
            continue;
        }
        
        // Allocate the index block
        diskBlocks[indexBlock] = 1;
        indexBlockList[fileCount] = indexBlock ;
        printf("Block %d has been allocated as index block for file %d\n",indexBlock , fileCount+1);

        // Ask for file length (number of blocks the file will occupy
        printf("Enter the number of blocks occupied by the file %d : ",fileCount+1);
        scanf("%d",&fileLength);
        fileLengthList[fileCount] = fileLength;
        
        // Enter data block numbers
        printf("Enter the blocks : \n");
        for(i=0;i<fileLength;i++) {
            scanf("%d",&dataBlock);
            // Handle already allocated data blocks
            while(diskBlocks[dataBlock]==1) {
                printf("Block %d is already allocated\n", dataBlock);
                printf("Enter another block: ");
                scanf("%d",&dataBlock);
            }
            diskBlocks[dataBlock] = 1;
        }
        
        printf("File Allocation Successful\n");
        fileCount++;
        
        printf("do you want to enter more file (if yes = 1 otherwise 0)? :: ");
        scanf("%d",&choice);
    } while(choice==1);
    
    printf("%-10s%-15s%-10s\n","file","indexBlock","fileLength");
    for(j=0;j<fileCount;j++) {
        printf("%-10d%-15d%-10d\n",j+1,indexBlockList[j],fileLengthList[j]);
    }
    return 0;
}

/* Output
Enter the index block of file 1 : 3
Block 3 has been allocated as index block for file 1
Enter the number of blocks occupied by the file 1 : 3
Enter the blocks : 
1
2
3
Block 3 is already allocated
Enter another block: 4
File Allocation Successful
do you want to enter more file (if yes = 1 otherwise 0)? :: 0
file      indexBlock     fileLength
1         3              3     
*/