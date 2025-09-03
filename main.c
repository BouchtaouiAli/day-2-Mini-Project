#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIVRES 100
#define MAX_TITRE 100
#define MAX_AUTEUR 100

int main() {
    char titres[MAX_LIVRES][MAX_TITRE];
    char auteurs[MAX_LIVRES][MAX_AUTEUR];
    float prix[MAX_LIVRES];
    int quantites[MAX_LIVRES];
    int nombre_livres = 0;
    int choix;
    char titre_recherche[MAX_TITRE];
    int nouvelle_quantite;
    int index;
    int i;
    int total;
    float valeur_totale;
    char confirmation;

    printf("Bienvenue dans le systeme de gestion de stock de la librairie!\n");

    do {
        printf("\n=== SYSTEME DE GESTION DE STOCK - LIBRAIRIE ===\n");
        printf("1. Ajouter un livre au stock\n");
        printf("2. Afficher tous les livres\n");
        printf("3. Rechercher un livre par titre\n");
        printf("4. Mettre a jour la quantite dun livre\n");
        printf("5. Supprimer un livre du stock\n");
        printf("6. Afficher le nombre total de livres\n");
        printf("7. Quitter le programme\n");
        printf("Votre choix: ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                if (nombre_livres >= MAX_LIVRES) {
                    printf("Erreur: Le stock est plein! Impossible dajouter plus de livres.\n");
                    break;
                }

                printf("\n=== AJOUT DUN LIVRE ===\n");
                printf("Titre du livre: ");
                scanf(" %[^\n]", titres[nombre_livres]);

                printf("Auteur du livre: ");
                scanf(" %[^\n]", auteurs[nombre_livres]);

                printf("Prix du livre: ");
                scanf("%f", &prix[nombre_livres]);

                printf("Quantite en stock: ");
                scanf("%d", &quantites[nombre_livres]);

                nombre_livres++;
                printf("Livre ajoute avec succes!\n");
                break;

            case 2:
                printf("\n=== LISTE DE TOUS LES LIVRES ===\n");

                if (nombre_livres == 0) {
                    printf("Aucun livre en stock.\n");
                    break;
                }

                // Affichage en tableau avec bordures
                printf("+------+--------------------------------+-------------------------+----------+----------+\n");
                printf("|  ID  |             Titre              |         Auteur          |   Prix   | Quantite |\n");
                printf("+------+--------------------------------+-------------------------+----------+----------+\n");

                for (i = 0; i < nombre_livres; i++) {
                    printf("| %4d | %-30s | %-23s | %8.2f | %8d |\n",
                           i + 1,
                           titres[i],
                           auteurs[i],
                           prix[i],
                           quantites[i]);
                }
                printf("+------+--------------------------------+-------------------------+----------+----------+\n");
                break;

            case 3:
                printf("\n=== RECHERCHE DUN LIVRE ===\n");
                printf("Entrez le titre du livre a rechercher: ");
                scanf(" %[^\n]", titre_recherche);

                index = -1;
                for (i = 0; i < nombre_livres; i++) {
                    if (strcmp(titres[i], titre_recherche) == 0) {
                        index = i;
                        break;
                    }
                }

                if (index != -1) {
                    printf("\n=== DETAILS DU LIVRE ===\n");
                    printf("+------+--------------------------------+-------------------------+----------+----------+\n");
                    printf("|  ID  |             Titre              |         Auteur          |   Prix   | Quantite |\n");
                    printf("+------+--------------------------------+-------------------------+----------+----------+\n");
                    printf("| %4d | %-30s | %-23s | %8.2f | %8d |\n",
                           index + 1,
                           titres[index],
                           auteurs[index],
                           prix[index],
                           quantites[index]);
                    printf("+------+--------------------------------+-------------------------+----------+----------+\n");
                } else {
                    printf("Livre non trouve dans le stock.\n");
                }
                break;

            case 4:
                printf("\n=== MISE A JOUR DE LA QUANTITE ===\n");
                printf("Entrez le titre du livre: ");
                scanf(" %[^\n]", titre_recherche);

                index = -1;
                for (i = 0; i < nombre_livres; i++) {
                    if (strcmp(titres[i], titre_recherche) == 0) {
                        index = i;
                        break;
                    }
                }

                if (index != -1) {
                    printf("Quantite actuelle: %d\n", quantites[index]);
                    printf("Entrez la nouvelle quantite: ");
                    scanf("%d", &nouvelle_quantite);

                    if (nouvelle_quantite >= 0) {
                        quantites[index] = nouvelle_quantite;
                        printf("Quantite mise a jour avec succes!\n");
                    } else {
                        printf("Erreur: La quantite ne peut pas etre negative.\n");
                    }
                } else {
                    printf("Livre non trouve dans le stock.\n");
                }
                break;

            case 5:
                printf("\n=== SUPPRESSION DUN LIVRE ===\n");
                printf("Entrez le titre du livre a supprimer: ");
                scanf(" %[^\n]", titre_recherche);

                index = -1;
                for (i = 0; i < nombre_livres; i++) {
                    if (strcmp(titres[i], titre_recherche) == 0) {
                        index = i;
                        break;
                    }
                }

                if (index != -1) {
                    printf("Livre trouve:\n");
                    printf("\n=== DETAILS DU LIVRE ===\n");
                    printf("+------+--------------------------------+-------------------------+----------+----------+\n");
                    printf("|  ID  |             Titre              |         Auteur          |   Prix   | Quantite |\n");
                    printf("+------+--------------------------------+-------------------------+----------+----------+\n");
                    printf("| %4d | %-30s | %-23s | %8.2f | %8d |\n",
                           index + 1,
                           titres[index],
                           auteurs[index],
                           prix[index],
                           quantites[index]);
                    printf("+------+--------------------------------+-------------------------+----------+----------+\n");

                    printf("Etes-vous sur de vouloir supprimer ce livre? (o/n): ");
                    scanf(" %c", &confirmation);

                    if (confirmation == 'o' || confirmation == 'O') {
                        for (i = index; i < nombre_livres - 1; i++) {
                            strcpy(titres[i], titres[i + 1]);
                            strcpy(auteurs[i], auteurs[i + 1]);
                            prix[i] = prix[i + 1];
                            quantites[i] = quantites[i + 1];
                        }
                        nombre_livres--;
                        printf("Livre supprime avec succes!\n");
                    } else {
                        printf("Suppression annulee.\n");
                    }
                } else {
                    printf("Livre non trouve dans le stock.\n");
                }
                break;

            case 6:
                total = 0;
                for (i = 0; i < nombre_livres; i++) {
                    total += quantites[i];
                }

                printf("\n=== STATISTIQUES DU STOCK ===\n");
                printf("+--------------------------------+----------+\n");
                printf("|            Statistique         |  Valeur  |\n");
                printf("+--------------------------------+----------+\n");
                printf("| Nombre de titres differents    | %8d |\n", nombre_livres);
                printf("| Nombre total de livres         | %8d |\n", total);

                if (nombre_livres > 0) {
                    valeur_totale = 0;
                    for (i = 0; i < nombre_livres; i++) {
                        valeur_totale += prix[i] * quantites[i];
                    }
                    printf("| Valeur totale du stock (euros) | %8.2f |\n", valeur_totale);
                }
                printf("+--------------------------------+----------+\n");
                break;

            case 7:
                printf("Merci davoir utilise le systeme de gestion de stock!\n");
                break;

            default:
                printf("Choix invalide! Veuillez entrer un nombre entre 1 et 7.\n");
        }

        if (choix != 7) {
            printf("\nAppuyez sur Entree pour continuer...");
            getchar();
            getchar();
        }

    } while (choix != 7);

    return 0;
}
