#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct information
{
    char nom[50];
    char prenom[50];
    int age;
    char adresse[50];
    char niveau[50];
    char mention[50];
};

void saisir(struct information eleve[], int *n);
void f_affichage(struct information eleve[], int n);
void recuperer(struct information etudiant[]);
void choix(struct information eleve[], struct information etudiant[], int n);

int main()
{
    int n;
    struct information eleve[100];
    struct information etudiant[100];
    choix(eleve,etudiant,n);
    return 0;
}

void choix(struct information eleve[], struct information etudiant[], int n)
{
    int choix;
    printf("=====================================\n");
    printf("   GESTION DES INFORMATIONS ELEVE\n");
    printf("=====================================\n\n");
    printf("1 -> Enregistrer des eleves\n");
    printf("2 -> Afficher la liste triee dans le fichier\n\n");
    printf("Votre choix : ");
    scanf("%d", &choix);
    while (getchar() != '\n');

    if (choix == 1)
    {
        saisir(eleve,&n);
        f_affichage(eleve,n);
    }
    else if (choix == 2)
    {
        recuperer(etudiant);
    }
}

void saisir(struct information eleve[], int *n)
{
    int i;
    printf("\nNombre d'eleves a enregistrer : ");
    scanf("%d", n);
    while (getchar() != '\n');

    for (i = 0; i < *n; i++)
    {
        printf("\n--- Eleve %d ---\n", i + 1);

        printf("Nom : ");
        fgets(eleve[i].nom, sizeof(eleve[i].nom), stdin);
        eleve[i].nom[strcspn(eleve[i].nom, "\n")] = '\0';

        printf("Prenom : ");
        fgets(eleve[i].prenom, sizeof(eleve[i].prenom), stdin);
        eleve[i].prenom[strcspn(eleve[i].prenom, "\n")] = '\0';

        printf("Age : ");
        scanf("%d", &eleve[i].age);
        while (getchar() != '\n');

        printf("Adresse : ");
        fgets(eleve[i].adresse, sizeof(eleve[i].adresse), stdin);
        eleve[i].adresse[strcspn(eleve[i].adresse, "\n")] = '\0';

        printf("Niveau : ");
        fgets(eleve[i].niveau, sizeof(eleve[i].niveau), stdin);
        eleve[i].niveau[strcspn(eleve[i].niveau, "\n")] = '\0';

        printf("Mention : ");
        fgets(eleve[i].mention, sizeof(eleve[i].mention), stdin);
        eleve[i].mention[strcspn(eleve[i].mention, "\n")] = '\0';
        printf("\n");
    }
    printf("\nLes informations ont ete enregistrees avec succes dans list.csv\n\n");
}

void f_affichage(struct information eleve[], int n)
{
    int i;
    FILE *info;
    info = fopen("list.csv", "a");
    if (info == NULL)
    {
        printf("[ERREUR D'OUVERTURE]\n");
        exit (1);
    }
    for (i = 0; i < n; i++)
    {
        fprintf(info, "%s,%s,%d,%s,%s,%s\n", eleve[i].nom,eleve[i].prenom,eleve[i].age,eleve[i].adresse,eleve[i].niveau,eleve[i].mention);
    }
    fclose(info);
}

void recuperer(struct information etudiant[])
{
    int i,j,n=0;
    char ligne[500];
    FILE *list;
    list = fopen("list.csv", "r");
    if (list == NULL)
    {
        printf("[ERREUR D'OUVERTURE]\n");
        exit (1);
    }
    fgets(ligne, sizeof(ligne), list);
    while (fgets(ligne, sizeof(ligne), list))
    {
        int k = sscanf(ligne, "%[^,],%[^,],%d,%[^,],%[^,],%[^,]", etudiant[n].nom, etudiant[n].prenom, &etudiant[n].age, etudiant[n].adresse, etudiant[n].niveau, etudiant[n].mention);
        if (k != 6) 
        {
            printf("Erreur : format invalide.\n");
            exit (1);
        }
    n++;
    }
    fclose(list);
    // ordre decroissant suivant age
    for(i=0;i<n;i++)
        {
            for(j=i+1;j<n;j++)
            {
                if (etudiant[i].age < etudiant[j].age)
                {
                    struct information tom = etudiant[i];
                    etudiant[i] = etudiant[j];
                    etudiant[j] = tom;
                }
            }   

        }
    printf("\n");
    printf("Voici la liste triee par ordre decroissant suivant l'age :\n");
    for(i=0;i<n;i++) 
        {
            printf("\n");
            printf("Nom : %s\n", etudiant[i].nom);
            printf("Prenom : %s\n", etudiant[i].prenom);
            printf("Age : %d\n", etudiant[i].age);
            printf("Adresse : %s\n", etudiant[i].adresse);
            printf("Niveau : %s\n", etudiant[i].niveau);
            printf("Mention : %s\n", etudiant[i].mention);
            printf("\n");
        }
}