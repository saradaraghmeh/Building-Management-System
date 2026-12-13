#include <stdlib.h>
#include <stdio.h>
//to list the buildings in alphabitical order since avl is a BST
#include <string.h>

//create struct building to store them in the avl tree
struct Building {
    char name[100];
    int number;
    char address[100];
    int apartments;
    int year;
    char fees[4]; // "yes" or "no"
};

void printB(struct Building b) {
    printf("Name: %s\n", b.name);
    printf("Number: %d\n", b.number);
    printf("Address: %s\n", b.address);
    printf("Apartments: %d\n", b.apartments);
    printf("Year: %d\n", b.year);
    printf("Fees: %s\n", b.fees);
};

typedef struct AVLnode *AVLNode;

//avl node that stores buildings
struct AVLnode
{
    struct Building B;
    AVLNode Left;
    AVLNode Right;
    int Height; //Balance information
};

//delets an avl tree
AVLNode MakeEmpty( AVLNode T )
{
    if( T != NULL )
    {
        MakeEmpty( T->Left );
        MakeEmpty( T->Right );
        free( T );
    }
    return NULL;
}

//finding a node in the tree
AVLNode Find( char * str, AVLNode T )
{
    // T is null, couldn't find the node and can't search further
    if( T == NULL )
        return NULL;
    //if less than go left
    int x = strcmp ( str, T->B.name );
    if ( x < 0 )
        return Find( str, T->Left );
    //if greater than go right
    else if( x > 0)
        return Find( str, T->Right );
    //none of the above means the element is found
    else
        return T;
}

//finds the smallest element in the tree with recursion
AVLNode FindMin( AVLNode T )
{
    //the tree is empty, there's no min
    if( T == NULL )
        return NULL;
    //the left is null, no element is smaller than T, return T
    else if( T->Left == NULL )
        return T;
    //keep searching in LHS until the smallest element is found
    else
        return FindMin( T->Left );
}

//finds the largest element in the tree without recursion
AVLNode FindMax( AVLNode T )
{
    //while the tree isn't null and the RHS isn't null, keep searching in RHS until you find the
    //greatest element
    if( T != NULL )
        while( T->Right != NULL )
            T = T->Right;
    return T; //returns the maximum element
}

//finds the hight of a node using recursion
int Height( AVLNode P )
{
    //if the node is null it can't have a height cause it doesn't exist
    if( P == NULL )
        return -1;
    else
        return P->Height;
}

//finds the largest height
int Max( int Lhs, int Rhs )
{
    //if LHS>RHS return LHS else return RHS
    return Lhs > Rhs ? Lhs : Rhs;
}

//single rotation to the left, can only be called when k2 has a left child
AVLNode SingleRotateWithLeft( AVLNode K2 )
{
    AVLNode K1;

    //rotation operation
    K1 = K2->Left;
    K2->Left = K1->Right;
    K1->Right = K2;
    //assigning heights
    K2->Height = Max( Height( K2->Left ), Height( K2->Right ) ) + 1;
    K1->Height = Max( Height( K1->Left ), K2->Height ) + 1;

    return K1; //new root
}

//single rotation to the right, can only be called when k1 has a right child
AVLNode SingleRotateWithRight( AVLNode K1 )
{
    AVLNode K2;
    //rotation operation
    K2 = K1->Right;
    K1->Right = K2->Left;
    K2->Left = K1;
    //assigning heights
    K1->Height = Max( Height( K1->Left ), Height( K1->Right ) ) + 1;
    K2->Height = Max( Height( K2->Right ), K1->Height ) + 1;

    return K2; //new root
}

/* This function can be called only if K3 has a left */
/* child and K3's left child has a right child */
/* Do the left-right double rotation */
/* Update heights, then return new root */

AVLNode DoubleRotateWithLeft( AVLNode K3 )
{
    /* Rotate between K1 and K2 */
    K3->Left = SingleRotateWithRight( K3->Left );

    /* Rotate between K3 and K2 */
    return SingleRotateWithLeft( K3 );
}

/* This function can be called only if K1 has a right */
/* child and K1's right child has a left child */
/* Do the right-left double rotation */
/* Update heights, then return new root */

AVLNode DoubleRotateWithRight( AVLNode K1 )
{
    /* Rotate between K3 and K2 */
    K1->Right = SingleRotateWithLeft( K1->Right );

    /* Rotate between K1 and K2 */
    return SingleRotateWithRight( K1 );
}

//insert a node in the avl tree
AVLNode Insert( struct Building X, AVLNode T )
{
    if( T == NULL )
    {
    /* Create and return a one-node tree */
    T = malloc( sizeof( struct AVLnode ) );
    if( T == NULL )
    printf( "Out of space!!!" );
    else
    {
    T->B = X;
    T->Height = 0;
    T->Left = T->Right = NULL;
    }
    }
    else if( strcmp(X.name , T->B.name) < 0 )
    {
        T->Left = Insert( X, T->Left );
        if( Height( T->Left ) - Height( T->Right ) == 2 )
            if( strcmp(X.name, T->Left->B.name) < 0 )
                T = SingleRotateWithLeft( T );
            else
                T = DoubleRotateWithLeft( T );
    }
    else if( strcmp(X.name , T->B.name) > 0 )
    {
        T->Right = Insert( X, T->Right );
        if( Height( T->Right ) - Height( T->Left ) == 2 )
            if( strcmp(X.name, T->Right->B.name) > 0 )
                T = SingleRotateWithRight( T );
            else
                T = DoubleRotateWithRight( T );
    }

    T->Height = Max( Height( T->Left ), Height( T->Right ) ) + 1;
    return T;
}
/* END */

//delete a node from the tree (based on building name since we sorted according to it)
AVLNode Delete(char *name, AVLNode T) {
    if (T == NULL)
    return NULL;

    int cmp = strcmp(name, T->B.name);

    //if less than go left
    if (cmp < 0)
        T->Left = Delete(name, T->Left);

    //if greater than go right
    else if (cmp > 0)
        T->Right = Delete(name, T->Right);

    //otherwise, you found the node
    else {
        // 0 or 1 children
        if (T->Left == NULL || T->Right == NULL) {
            //temp equals the child
            AVLNode temp = T->Left ? T->Left : T->Right;
            free(T);
            //to replace the parent with the child/ null if no children
            return temp;
        } else {
            // 2 children: replace with the data of the smalllest child
            AVLNode successor = FindMin(T->Right);
            T->B = successor->B;
            //delete the child we copied its data
            T->Right = Delete(successor->B.name, T->Right);
        }
    }

    // Update height
    T->Height = Max(Height(T->Left), Height(T->Right)) + 1;

    // balancing
    int balance = Height(T->Left) - Height(T->Right);

    //balancing is wrong in left
    if (balance == 2) {
        //if left left do single rotation
        if (Height(T->Left->Left) >= Height(T->Left->Right))
            return SingleRotateWithLeft(T);
        //if left right do double rotation
        else
            return DoubleRotateWithLeft(T);
    }
    //balancing is wrong in right
    if (balance == -2) {
        //if right right do single rotation
        if (Height(T->Right->Right) >= Height(T->Right->Left))
            return SingleRotateWithRight(T);
        //if right left do double rotation
        else
            return DoubleRotateWithRight(T);
    }
    //return tree after deleting the node
    return T;
}

//in-order print to see the elements
void PrintInOrder( AVLNode t)
{
    if( t != NULL)
    {
        PrintInOrder( t->Left );
        printB(t->B);
        PrintInOrder( t->Right );
    }
}

//prints the info of buldings that has more than n apartments using recursion
void FindN (AVLNode T , int n) {
    if (T==NULL)
    return;
    if (T->B.apartments > n)
    printB(T->B);
    //must chack lefta nd right cause the buildings are sorted alphabitically not by apartment number
    FindN(T->Left , n);
    FindN(T->Right , n);
}

//prints the info of all buildings that hasn't paid their fees
void NoFees (AVLNode T) {
    if (T==NULL)
    return;
    if (strcmp(T->B.fees , "no") == 0)
    printB(T->B);
    NoFees(T->Right);
    NoFees(T->Left);
}

//saves the tree to file inorder using recursion
void SaveToFile(AVLNode T, FILE *fp) {
    //if null return (nothing to save)
    if (T == NULL)
    return;
    //save the left side of tree
    SaveToFile(T->Left, fp);
    //save the current node
    fprintf(fp, "%s:%d:%s:%d:%d:%s\n",
            T->B.name, T->B.number, T->B.address,
            T->B.apartments, T->B.year, T->B.fees);
    //saves the right side of tree
    SaveToFile(T->Right, fp);
}

//size of hash table
int size = 13;

//number of elements\occupied slots in the hash table
int elements = 0;

//pointer to create an array of buildings for hashing
struct Building *hashTable;

// 0=empty, 1=occupied, 2=deleted
int *status;

//prevents adding the same buildings to hash table multiple times
int hashLoaded = 0;

//makes all hash cells empty
void InitHashTable() {
    //malloc the hashTable and status
    hashTable = malloc(size * sizeof(struct Building));
    status = malloc(size * sizeof(int));
    //initalize table
    for (int i = 0; i < size; i++)
    status[i] = 0;
    elements = 0;
}

//takes the name of building and returns it's position in the hash array
//comutes the position by adding the ASCII of the first 4 chars multiplied by 27^pos
int Hash(char *name) {
    //checks if the name is less than 4 characters
    int a = (name[0] ? (int)name[0] : 0);
    int b = (name[1] ? (int)name[1] : 0);
    int c = (name[2] ? (int)name[2] : 0);
    int d = (name[3] ? (int)name[3] : 0);
    return (a + b * 27 + c * 729 + d * 19683) % size;
}

//decleration of HashInsert because Rehash uses it
void HashInsert(struct Building b);

//retruns 1 in number is prime
int isPrime(int n) {
    //check up to √n because it's faster
    for (int i = 2; i * i <= n; i++)
    //if a factor is found it's not prime
        if (n % i == 0)
        return 0;
    return 1;
}

//finds the next prime number from a number n
int findNextPrime (int n) {
    //if it's not prime keep searching forwards
    while (!isPrime(n)) {
        n++;
    }
    //when a prime number if found, return it
    return n;
}

//rehashing incase the table gets too full, to improve performance
void Rehash() {
    int oldSize = size;
    //the old hash table
    struct Building *oldTable = malloc(oldSize * sizeof(struct Building));
    //the old status (needed for elements order)
    int *oldStatus = malloc(oldSize * sizeof(int));

    // copy old table into new variables
    for (int i = 0; i < oldSize; i++) {
        oldTable[i] = hashTable[i];
        oldStatus[i] = status[i];
    }

    // double the size (ex : next prime after 2*13 = 26 is 29)
    size = findNextPrime(size*2);
    //delete old data, and create the table with new size
    free(hashTable);
    free(status);
    //initalize the new table
    InitHashTable();
    elements = 0;

    // reinsert all occupied slots
    for (int i = 0; i < oldSize; i++) {
        if (oldStatus[i] == 1)
            HashInsert(oldTable[i]);
    }
    printf("Rehashing done, new size: %d\n", size);
    free(oldTable);
    free(oldStatus);
}

//insert a building into hash table
void HashInsert(struct Building b) {
    //find position of building in the hash table
    int index = Hash(b.name);
    int i = 0;

    // linear probing to find an empty or deleted slot
    while (status[(index + i) % size] == 1) {
        i++;
        if (i == size) {
            printf("Hash table is full!\n");
            return;
        }
    }

    int finalIndex = (index + i) % size;
    //save building into hash table
    hashTable[finalIndex] = b;
    //the elements count increases after insertion
    elements++;
    //status = 1 meaning it's occupied now
    status[finalIndex] = 1;
    //if the table is 70% full, collisions become frequent so the performance becomes too slow
    if ((float)elements / size > 0.7)
    //rehashing to solve the issue
        Rehash();
}

//creates a hash table using the data from hash.txt
void LoadHashTable() {
    //read from file
    FILE *fp = fopen("hash.txt", "r");
    //if null return
    if (fp == NULL) {
        printf("hash.txt not found! you must save the buildings to hash.txt first!!\n");
        return;
    }
    char line[300];
    //read from file
    while (fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\n")] = '\0';
        struct Building b;
        //copy the contents of a line in fp into the char string ling
        sscanf(line, "%[^:]:%d:%[^:]:%d:%d:%s",
               b.name, &b.number, b.address, &b.apartments, &b.year, b.fees);
        //insert into hash table
        HashInsert(b);
    }
    //close file
    fclose(fp);
}

//prints the contents of hash table
void PrintHashTable() {
    for (int i = 0; i < size; i++) {
        if (status[i] == 1)
            printB(hashTable[i]);
        else
            printf("Slot %d: [empty]\n", i);
    }
}

//finds a building in the hash table and prints the number of collisions to	reach the building 
void HashSearch(char *name) {
    //find initial position in the hash table where the building should be
    int index = Hash(name);
    int i = 0;
    int collisions = 0;
    //while the cell isn't empty
    while (status[(index + i) % size] != 0) {
        //if the cell is occupied and the building in it is the one we're looking for,print building
        if (status[(index + i) % size] == 1 && 
            strcmp(hashTable[(index + i) % size].name, name) == 0) {
            printf("Building found!\n");
            printB(hashTable[(index + i) % size]);
            //prints collisions
            printf("Collisions: %d\n", collisions);
            return;
        }
        //increase collisions and i after every check
        collisions++;
        i++;
    }
    // if we reach an empty cell, the building we're looking for doesn't exist.
    printf("Building not found!\n");
    printf("Collisions: %d\n", collisions);
}

//delete a building from table
void HashDelete(char *name) {
    //find initial position in the hash table where the building should be
    int index = Hash(name);
    int i = 0;
    //loop until reach an empty cell
    while (status[(index + i) % size] != 0) {
        /*if i equals the size we will return to the first index cell, meaning all the possible
        collisions has been done and the building doesn't exist*/
        if (i == size) {
            printf("Building not found!\n");
            return;
        }
        //if the cell is occupied and the building in it is the one we're looking for,delete building
        if (status[(index + i) % size] == 1 &&
            strcmp(hashTable[(index + i) % size].name, name) == 0) {
            // mark as deleted
            status[(index + i) % size] = 2;
            //decrease elements
            elements--;
            printf("Building deleted successfully!\n");
            return;
        }
        //keep increasing i
        i++;
    }
    //reached an empty cell, building we want to delete doesn't exist in hash table
    printf("Building not found!\n");
}

//checks if the entered number is a valid year
int ValidYear (int x) {
    x/=10000;
    if (x>1)
    return 0;
    return 1;
}

int main () {
    //create avl tree to store the buildings
    AVLNode T = NULL;
    FILE *fp = fopen("info.txt", "r");
    InitHashTable();
    if (fp == NULL) {
        printf("File not found!\n");
        return 1;
    }
    //create a string to store the input data
    char line[300];
    //while there are still lines, keep reading 1 line at a time

    while (fgets(line, sizeof(line), fp)) {
        //get rid of \n at the end of every line
        line[strcspn(line, "\n")] = '\0';
        //create a building node
        struct Building b;
        //read from file and fill the building input feilds
        sscanf(line, "%[^:]:%d:%[^:]:%d:%d:%s",
               b.name, &b.number, b.address, &b.apartments, &b.year, b.fees);
        //insert the building into avl tree
        T = Insert(b, T);
    }
    int x =0;
    while (x!=9) {
        printf("Enter the number of the option you want:\n"
                "Menu:\n"
                "1. Insert a building\n"
                "2. Find/Update a building\n"
                "3. List all buildings (alphabetical)\n"
                "4. List buildings with apartments > N\n"
                "5. List buildings with unpaid fees\n"
                "6. Delete a building\n"
                "7. Save to hash.txt\n"
                "8. Hash table manu\n"
                "9. Exit\n");
        struct Building b;
        scanf("%d",&x);
        //to get rid of the \n that scanf leaves in the buffer\ so the next fgets doesn't read \n
        getchar();
        switch (x) {
            case 1 : {
                char temp [4];
                printf("\nbuilding name :\n");
                fgets(b.name, 100, stdin);
                //to get rif of \n
                b.name[strcspn(b.name, "\n")] = '\0';
                printf("building number : \n");
                scanf("%d" , &b.number);
                //to get rid of the \n that scanf leaves in the buffer
                getchar();
                printf("address : \n");
                fgets(b.address, 100, stdin);
                b.address[strcspn(b.address, "\n")] = '\0';
                printf("number of apartments : \n");
                scanf("%d" , &b.apartments);
                getchar();
                int yearr;
                printf("year : \n");
                scanf("%d" , &yearr);
                while (!ValidYear(yearr)) {
                    printf("error! enter the year again : ");
                    scanf("%d" , &yearr);
                    getchar();
                }
                b.year = yearr;
                getchar();
                printf("are the fees paid? (enter yes or no) : \n");
                fgets(temp, 4, stdin);
                temp[strcspn(temp, "\n")] = '\0';
                //to ensure the input is correct
                while (strcmp(temp,"yes") !=0 && strcmp(temp,"no") !=0) {
                    printf("\nwrong input, enter \"yes\" if the fees are paid and \"no\" if not :");
                    fgets(temp, 4, stdin);
                    temp[strcspn(temp, "\n")] = '\0';
                }
                strcpy(b.fees, temp);
                T = Insert(b,T);
                break;
            }
            case 2 : {
                char temp [100];
                printf("\nenter the name of building you want to find :");
                fgets(temp, 100, stdin);
                temp[strcspn(temp, "\n")] = '\0';
                AVLNode node;
                node = Find(temp , T);
                if ( node ) {
                    int update;
                    printf("building is found !\n");
                    printB(node->B);
                    printf("\ndo you want to update the building? (enter 1 if yes, and 0 if no.) :");
                    scanf("%d" , &update);
                    getchar();
                    if (update) {
                        char temp2 [4];
                        printf("\nenter new building number : \n");
                        scanf("%d" , &node->B.number);
                        getchar();
                        printf("enter new address : \n");
                        fgets(node->B.address, 100, stdin);
                        node->B.address[strcspn(node->B.address, "\n")] = '\0';
                        printf("enter new number of apartments : \n");
                        scanf("%d" , &node->B.apartments);
                        getchar();
                        printf("are the fees paid? (enter yes or no) : \n");
                        fgets(temp2, 4, stdin);
                        temp2[strcspn(temp2, "\n")] = '\0';
                        while (strcmp(temp2,"yes") !=0 && strcmp(temp2,"no") !=0) {
                            printf("\nwrong input, enter \"yes\" if the fees are paid and \"no\" if not :");
                            fgets(temp2, 4, stdin);
                            temp2[strcspn(temp2, "\n")] = '\0';
                        }
                        strcpy(node->B.fees, temp2);
                    }
                }
                else
                printf ("building not found !!!!");
                break;
            }
            case 3 : {
                PrintInOrder(T);
                break;
            }
            case 4 : {
                int n;
                printf("enter the number of apartments :");
                scanf("%d" , &n);
                getchar();
                printf("the buildings that have more than %d apartements are :" , n);
                FindN(T, n);
                break;
            }
            case 5 : {
                NoFees(T);
                break;
            }
            case 6 : {
                char tempp [100];
                printf("enter the name of building you want to delete :");
                fgets(tempp, 100, stdin);
                tempp[strcspn(tempp, "\n")] = '\0';
                if (!Find(tempp,T))
                printf("building doesn't exist!!");
                else {
                    T = Delete(tempp,T);
                    printf("building deleted successfully!!");
                }
                break;
            }
            case 7 : {
                //creates a file named hash.txt (or overrides it if it exists)
                FILE *s = fopen("hash.txt", "w");
                //saves tree to file
                SaveToFile(T, s);
                //close file
                fclose(s);
                printf("Saved to hash.txt\n");
                break;
            }
            case 8 : {
                int y=0;
                //if the buildings were never hashed before, load into hash table
                if (!hashLoaded){
                    LoadHashTable();
                    //make it 1 to avoid duplicated buildings
                    hashLoaded = 1;
                }
                while (y!=6) {
                printf( "hash table menu\n"
                        "enter the number of the option you want to use :\n"
                        "1. Print entire hash table\n"
                        "2. Print size and load factor\n"
                        "3. Insert a new building\n"
                        "4. Search for a building\n"
                        "5. Delete a building\n"
                        "6. Exit and save to hash.txt\n");
                scanf("%d" , &y);
                getchar();
                switch (y) {
                    case 1 : {
                        PrintHashTable();
                        break;
                    }
                    case 2 : {
                        float load = (float)elements / size;
                        printf ("\nsize of hash table : %d ,load factor : %.2f" , size , load);
                        break;
                    }
                    case 3: {
                        struct Building b;
                        char temp[4];
                        printf("building name: ");
                        fgets(b.name, 100, stdin);
                        b.name[strcspn(b.name, "\n")] = '\0';
                        printf("building number: ");
                        scanf("%d", &b.number);
                        getchar();
                        printf("address: ");
                        fgets(b.address, 100, stdin);
                        b.address[strcspn(b.address, "\n")] = '\0';
                        printf("number of apartments: ");
                        scanf("%d", &b.apartments);
                        getchar();
                        printf("year: ");
                        scanf("%d", &b.year);
                        getchar();
                        printf("fees paid? (yes/no): ");
                        fgets(temp, 4, stdin);
                        temp[strcspn(temp, "\n")] = '\0';
                        while (strcmp(temp,"yes") != 0 && strcmp(temp,"no") != 0) {
                            printf("wrong input, enter yes or no: ");
                            fgets(temp, 4, stdin);
                            getchar();
                            temp[strcspn(temp, "\n")] = '\0';
                        }
                        strcpy(b.fees, temp);
                        HashInsert(b);
                        break;
                    }
                    case 4: {
                        char temp[100];
                        printf("enter building name: ");
                        fgets(temp, 100, stdin);
                        temp[strcspn(temp, "\n")] = '\0';
                        HashSearch(temp);
                        break;
                    }
                    case 5: {
                        char temp[100];
                        printf("enter building name to delete: ");
                        fgets(temp, 100, stdin);
                        temp[strcspn(temp, "\n")] = '\0';
                        HashDelete(temp);
                        break;
                    }
                    case 6: {
                        //overwrite into file hash.txt
                        FILE *fp = fopen("hash.txt", "w");
                        //if the cell is occupied, write it's info into file
                        for (int i = 0; i < size; i++) {
                            if (status[i] == 1)
                                fprintf(fp, "%s:%d:%s:%d:%d:%s\n",
                                    hashTable[i].name, hashTable[i].number, hashTable[i].address,
                                    hashTable[i].apartments, hashTable[i].year, hashTable[i].fees);
                        }
                        //close file
                        fclose(fp);
                        printf("Saved to hash.txt\n");
                        break;
                    }
                }
                }
                break;
            }
            default : {
                printf("wrong input");
                break;
            }
        }
    }
    printf("\nprogram closed");
    //dispose avl tree, hashTable and status
    MakeEmpty(T);
    free(hashTable);
    free(status);
    //close file
    fclose(fp);
    return 0;
}
