#define _CRT_SECURE_NO_WARNINGS   // da Visual Studio ne javlja gresku za fopen
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10

// treePos je pokazivac na cvor, da ne pisemo stalno struct node*
typedef struct node* treePos;
typedef struct node {
    int value;
    treePos left;     // lijevo dijete (NULL ako ga nema)
    treePos right;    // desno dijete (NULL ako ga nema)
} Node;

treePos createNode(int value);
treePos insert(treePos root, int value, const char* put);
int replace(treePos root);
int writeInorder(FILE* f, treePos root);
treePos freeTree(treePos root);

int main(void)
{
    // put od korijena do mjesta kao na slici 1 (L = lijevo, R = desno)
    const char* putevi[N] = { "", "L", "LL", "LLL", "LLLL", "R", "LR", "LRR", "LRRL", "LLLR" };

    treePos root = NULL;
    FILE* f = NULL;
    int i, broj;

    srand((unsigned)time(NULL));   // seed, da su brojevi svaki put drugaciji

    // a) i c) ubacivanje u stablo
    for (i = 0; i < N; i++) {
        broj = rand() % 79 + 11;   // c) broj od 11 do 89, tj. <10, 90>

        root = insert(root, broj, putevi[i]);   // insert vraca korijen pa ga spremamo
        if (root == NULL)
            return EXIT_FAILURE;
    }

    f = fopen("stablo.txt", "w");
    if (f == NULL) {
        printf("Greska pri otvaranju datoteke!\n");
        root = freeTree(root);     // oslobodi stablo i kad dode do greske
        return EXIT_FAILURE;
    }

    // inorder nakon a)
    fprintf(f, "Nakon insert: ");
    writeInorder(f, root);
    fprintf(f, "\n");
    printf("Nakon insert: ");
    writeInorder(stdout, root);    // stdout = ispis na ekran
    printf("\n");

    // b) zamjena vrijednosti
    replace(root);   // povratna vrijednost (suma cijelog stabla) nam ovdje ne treba

    // inorder nakon b)
    fprintf(f, "Nakon replace: ");
    writeInorder(f, root);
    fprintf(f, "\n");
    printf("Nakon replace: ");
    writeInorder(stdout, root);
    printf("\n");

    fclose(f);
    root = freeTree(root);

    return EXIT_SUCCESS;
}

// stvara novi cvor bez djece
treePos createNode(int value)
{
    treePos newNode = (treePos)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return NULL;
    }
    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// a) ide po putu slovo po slovo i na prazno mjesto stavi novi cvor
// npr. put "LR": od korijena idi lijevo, pa desno i tu dodaj cvor
// roditelj mora vec postojati, zato je bitan redoslijed u polju putevi
treePos insert(treePos root, int value, const char* put)
{
    if (root == NULL)                 // dosli smo na prazno mjesto
        return createNode(value);     // novi cvor se spoji na roditelja

    if (*put == 'L')
        root->left = insert(root->left, value, put + 1);    // put + 1 = iduce slovo
    else
        root->right = insert(root->right, value, put + 1);

    return root;    // vracamo isti cvor da veza u stablu ostane
}

// b) cvor dobije sumu svih svojih potomaka
// rekurzija prvo ide do dna pa racuna prema gore (postorder)
// list nema djece pa dobije 0
int replace(treePos root)
{
    if (root == NULL)
        return 0;    // prazno podstablo ne dodaje nista u sumu

    int prevVal = root->value;   // zapamti staru vrijednost
    root->value = replace(root->left) + replace(root->right);   // suma lijevog + desnog podstabla

    // roditelju vracamo sumu potomaka + staru vrijednost ovog cvora
    return root->value + prevVal;
}

// inorder: lijevo, korijen, desno
// f je datoteka, a ako posaljemo stdout ispisuje na ekran
int writeInorder(FILE* f, treePos root)
{
    if (root == NULL)
        return 0;

    writeInorder(f, root->left);
    fprintf(f, "%d ", root->value);
    writeInorder(f, root->right);
    return 0;
}

// prvo oslobodi djecu pa onda cvor (postorder)
// da prvo oslobodimo cvor, izgubili bi pokazivace na djecu
// vraca NULL da root ne pokazuje na oslobodenu memoriju
treePos freeTree(treePos root)
{
    if (root == NULL)
        return NULL;

    freeTree(root->left);
    freeTree(root->right);
    free(root);
    return NULL;
}
