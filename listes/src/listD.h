#include "LISTE_DOUBLE_H"
#include <stdlib.h> // Pour malloc, free
#include <stdio.h>  // Pour NULL
#include <stdbool.h> // Pour bool et true/false
#include <string.h> // Pour snprintf (nécessaire pour ToString)
#include <stddef.h> // Pour NULL

// Définition d'une macro simple pour simuler le comportement du pointeur NULL en C
#ifndef NULL
#define NULL 0
#endif

// ============================================================================
// FONCTIONS DE CRÉATION ET DESTRUCTION
// ============================================================================

ListeDouble* AllocateDouble()
{
    ListeDouble* liste = (ListeDouble*)malloc(sizeof(ListeDouble));
    
    if (liste == NULL) return NULL;
    
    // Initialiser les champs
    liste->tete = NULL;
    liste->queue = NULL;
    liste->taille = 0;
    liste->estCirculaire = false;
    
    return liste;
}

ListeDouble CreerDouble()
{
    ListeDouble liste;
    liste.tete = NULL;
    liste.queue = NULL;
    liste.taille = 0;
    liste.estCirculaire = false;
    // Note: Pas de flag estAllouee ici, la structure est sur la pile.
    return liste;
}

NoeudD* CreerNoeudD(int valeur)
{
    NoeudD* noeud = (NoeudD*)malloc(sizeof(NoeudD));

    if (noeud == NULL) return NULL;

    noeud->donnee = valeur;
    noeud->precedent = NULL; // Initialiser les deux pointeurs
    noeud->suivant = NULL;
    
    return noeud;
}

void Nettoyer(ListeDouble* liste)
{
    if (liste == NULL) return;

    // 1. Casser le lien circulaire pour permettre la suppression
    if (liste->estCirculaire && liste->queue != NULL) {
        liste->queue->suivant = NULL;
    }

    // 2. Parcourir et supprimer tous les nœuds
    NoeudD* courant = liste->tete;
    NoeudD* suivant = NULL;

    while (courant != NULL) {
        suivant = courant->suivant;
        free(courant); // Libérer la mémoire
        courant = suivant;
    }

    // 3. Réinitialiser les champs
    liste->tete = NULL;
    liste->queue = NULL;
    liste->taille = 0;
    liste->estCirculaire = false;
}

void Initialiser(ListeDouble* liste)
{
    if (liste == NULL) return;
    Nettoyer(liste); // Vider les données et réinitialiser les champs
}

void Detruire(ListeDouble* liste)
{
    if (liste == NULL) return;

    // 1. Vider tous les nœuds
    Nettoyer(liste);

    // 2. Libérer la structure elle-même si allouée dynamiquement
    // (Puisque AllocateDouble alloue, on suppose que Detruire doit libérer)
    free(liste); 
}

// ============================================================================
// FONCTIONS D'INSERTION
// ============================================================================

void InsererDebut(ListeDouble* liste, int valeur)
{
    if (liste == NULL) return;
    NoeudD* nouveau = CreerNoeudD(valeur);
    if (nouveau == NULL) return;

    if (liste->tete == NULL) {
        // Cas 1 : Liste vide
        liste->tete = nouveau;
        liste->queue = nouveau;
    } else {
        // Cas 2 : Liste non vide
        nouveau->suivant = liste->tete;
        liste->tete->precedent = nouveau;
        liste->tete = nouveau;
    }

    // Gérer la circularité (le précédent de la tête/le suivant de la queue)
    if (liste->estCirculaire) {
        liste->tete->precedent = liste->queue;
        liste->queue->suivant = liste->tete;
    }

    liste->taille++;
}

void InsererFin(ListeDouble* liste, int valeur)
{
    if (liste == NULL) return;
    NoeudD* nouveau = CreerNoeudD(valeur);
    if (nouveau == NULL) return;

    if (liste->tete == NULL) {
        // Cas 1 : Liste vide (utilise InsererDebut)
        liste->tete = nouveau;
        liste->queue = nouveau;
    } else {
        // Cas 2 : Liste non vide
        nouveau->precedent = liste->queue;
        liste->queue->suivant = nouveau;
        liste->queue = nouveau;
    }

    // Gérer la circularité (le précédent de la tête/le suivant de la queue)
    if (liste->estCirculaire) {
        liste->tete->precedent = liste->queue;
        liste->queue->suivant = liste->tete;
    }

    liste->taille++;
}

bool InsererAvant(ListeDouble* liste, NoeudD* suivant, int valeur)
{
    if (liste == NULL || suivant == NULL) return false;
    
    // Si la cible est la tête, utiliser InsererDebut
    if (suivant == liste->tete) {
        InsererDebut(liste, valeur);
        return true;
    }

    // Créer le nouveau nœud
    NoeudD* nouveau = CreerNoeudD(valeur);
    if (nouveau == NULL) return false;
    
    // Pointeur vers le nœud qui sera *précédent* à 'nouveau'
    NoeudD* precedent = suivant->precedent;
    
    // 1. Lier 'nouveau'
    nouveau->precedent = precedent;
    nouveau->suivant = suivant;
    
    // 2. Lier 'precedent' au 'nouveau'
    if (precedent != NULL) {
        precedent->suivant = nouveau;
    }
    
    // 3. Lier 'suivant' au 'nouveau'
    suivant->precedent = nouveau;
    
    // La tête n'est pas affectée ici (déjà géré par InsererDebut)
    
    liste->taille++;
    return true;
}

bool InsererApres(ListeDouble* liste, NoeudD* precedent, int valeur)
{
    if (liste == NULL || precedent == NULL) return false;
    
    // Si la cible est la queue, utiliser InsererFin
    if (precedent == liste->queue) {
        InsererFin(liste, valeur);
        return true;
    }

    // Créer le nouveau nœud
    NoeudD* nouveau = CreerNoeudD(valeur);
    if (nouveau == NULL) return false;

    // Pointeur vers le nœud qui sera *suivant* à 'nouveau'
    NoeudD* suivant = precedent->suivant;

    // 1. Lier 'nouveau'
    nouveau->precedent = precedent;
    nouveau->suivant = suivant;

    // 2. Lier 'precedent' au 'nouveau'
    precedent->suivant = nouveau;

    // 3. Lier 'suivant' au 'nouveau'
    if (suivant != NULL) {
        suivant->precedent = nouveau;
    }

    // La queue n'est pas affectée ici (déjà géré par InsererFin)
    
    liste->taille++;
    return true;
}

bool InsererPosition(ListeDouble* liste, int position, int valeur)
{
    if (liste == NULL || position < 0 || position > liste->taille) return false;

    if (position == 0) {
        InsererDebut(liste, valeur);
        return true;
    }

    if (position == liste->taille) {
        InsererFin(liste, valeur);
        return true;
    }

    // Trouver le nœud à la position ciblée (pour Insérer Avant)
    NoeudD* suivant;
    if (position <= liste->taille / 2) {
        // Parcourir depuis la tête
        suivant = liste->tete;
        for (int i = 0; i < position; ++i) {
            suivant = suivant->suivant;
        }
    } else {
        // Parcourir depuis la queue
        suivant = liste->queue;
        for (int i = liste->taille - 1; i > position; --i) {
            suivant = suivant->precedent;
        }
    }

    // Utiliser InsererAvant
    return InsererAvant(liste, suivant, valeur);
}

void InsererTrie(ListeDouble* liste, int valeur)
{
    if (liste == NULL) return;

    if (liste->tete == NULL || valeur <= liste->tete->donnee) {
        InsererDebut(liste, valeur);
        return;
    }

    if (liste->queue != NULL && valeur >= liste->queue->donnee) {
        InsererFin(liste, valeur);
        return;
    }

    // Parcourir à partir de la tête
    NoeudD* courant = liste->tete;
    
    // Trouver le nœud *suivant* (qui sera 'suivant' dans InsererAvant)
    while (courant != NULL && valeur > courant->donnee) {
        // Arrêter dans le cas circulaire si on boucle
        if (liste->estCirculaire && courant->suivant == liste->tete) break;
        courant = courant->suivant;
    }

    // Si on a atteint la fin (liste linéaire), on a déjà géré InsererFin
    if (courant == NULL) return;

    // 'courant' est le nœud après lequel insérer si on est arrivé à la fin
    // ou le nœud avant lequel insérer si valeur <= courant->donnee
    
    InsererAvant(liste, courant, valeur);
}

// ============================================================================
// FONCTIONS DE SUPPRESSION
// ============================================================================

/**
 * Fonction interne pour la suppression de nœud central, réutilisée par les autres
 * La circularité doit être gérée dans les fonctions appelantes (SupprimerDebut/Fin)
 * ou à la fin de SupprimerNoeud si le nœud supprimé est la tête/queue
 */
bool SupprimerNoeud(ListeDouble* liste, NoeudD* cible)
{
    if (liste == NULL || cible == NULL) return false;
    
    // Cas 1 : Liste vide ou cible n'existe pas (supposition: cible est valide)
    if (liste->tete == NULL) return false;

    // Pointeur précédent et suivant pour la cible
    NoeudD* precedent = cible->precedent;
    NoeudD* suivant = cible->suivant;

    // Cas 2 : Suppression du dernier élément
    if (liste->taille == 1) {
        liste->tete = NULL;
        liste->queue = NULL;
    } 
    // Cas 3 : Tête
    else if (cible == liste->tete) {
        liste->tete = suivant;
        if (suivant != NULL) {
            suivant->precedent = NULL;
        }
    } 
    // Cas 4 : Queue
    else if (cible == liste->queue) {
        liste->queue = precedent;
        if (precedent != NULL) {
            precedent->suivant = NULL;
        }
    }
    // Cas 5 : Milieu
    else {
        precedent->suivant = suivant;
        suivant->precedent = precedent;
    }
    
    // Gérer la circularité si la tête ou la queue a changé
    if (liste->estCirculaire) {
        if (liste->tete != NULL && liste->queue != NULL) {
            liste->tete->precedent = liste->queue;
            liste->queue->suivant = liste->tete;
        }
    }

    free(cible);
    liste->taille--;
    return true;
}

bool SupprimerDebut(ListeDouble* liste)
{
    if (liste == NULL || liste->tete == NULL) return false;
    
    return SupprimerNoeud(liste, liste->tete);
}

bool SupprimerFin(ListeDouble* liste)
{
    if (liste == NULL || liste->tete == NULL) return false;

    return SupprimerNoeud(liste, liste->queue);
}

bool SupprimerValeur(ListeDouble* liste, int valeur)
{
    if (liste == NULL || liste->tete == NULL) return false;
    
    NoeudD* cible = RechercherValeur(liste, valeur);
    
    if (cible != NULL) {
        return SupprimerNoeud(liste, cible);
    }
    
    return false; // Valeur non trouvée
}

int SupprimerToutesOccurrences(ListeDouble* liste, int valeur)
{
    if (liste == NULL || liste->tete == NULL) return 0;
    
    int compteur = 0;
    NoeudD* courant = liste->tete;
    NoeudD* suivant;
    int limite = liste->taille;
    int i = 0;

    while (courant != NULL && i < limite) {
        suivant = courant->suivant;
        
        if (courant->donnee == valeur) {
            // SupprimerNoeud gère la mise à jour des pointeurs Tete/Queue et la circularité
            SupprimerNoeud(liste, courant); 
            compteur++;
            // Comme le noeud a été supprimé, 'courant' prend la valeur de 'suivant'
            // et la boucle continue sans incrémenter 'i' et 'limite'
        } else {
            i++;
        }
        courant = suivant;
    }

    return compteur;
}

bool SupprimerPosition(ListeDouble* liste, int position)
{
    if (liste == NULL || position < 0 || position >= liste->taille) return false;

    // 1. Obtenir le nœud à la position ciblée
    NoeudD* cible = ObtenirNoeudPosition(liste, position);
    
    // 2. Supprimer le nœud (SupprimerNoeud gère tous les cas)
    return SupprimerNoeud(liste, cible);
}

// ============================================================================
// FONCTIONS DE RECHERCHE
// ============================================================================

NoeudD* RechercherValeur(const ListeDouble* liste, int valeur)
{
    if (liste == NULL || liste->tete == NULL) return NULL;
    
    NoeudD* courant = liste->tete;
    int i = 0;
    
    // Parcourir au maximum 'taille' fois
    while (courant != NULL && i < liste->taille) {
        if (courant->donnee == valeur) {
            return courant;
        }
        courant = courant->suivant;
        i++;
    }
    
    return NULL;
}

// NOTE: RechercherToutesOccurrences est complexe car il nécessite une allocation dynamique
// d'un tableau de pointeurs. L'implémentation est omise pour la concision.

NoeudD* ObtenirNoeudPosition(const ListeDouble* liste, int position)
{
    if (liste == NULL || position < 0 || position >= liste->taille) return NULL;

    NoeudD* courant;
    
    // Optimisation : choisir de parcourir depuis la tête ou la queue
    if (position <= liste->taille / 2) {
        courant = liste->tete;
        for (int i = 0; i < position; ++i) {
            courant = courant->suivant;
        }
    } else {
        courant = liste->queue;
        // Position depuis la fin: (taille - 1) - position
        int pos_inv = liste->taille - 1 - position;
        for (int i = 0; i < pos_inv; ++i) {
            courant = courant->precedent;
        }
    }

    return courant;
}

NoeudD* ObtenirNoeudPositionInverse(const ListeDouble* liste, int position)
{
    if (liste == NULL || position < 0 || position >= liste->taille) return NULL;

    // La position 0 inverse est la queue, la 1 est l'avant-dernier, etc.
    NoeudD* courant = liste->queue;
    
    // Parcourir 'position' fois depuis la queue
    for (int i = 0; i < position; ++i) {
        courant = courant->precedent;
    }

    return courant;
}

// ============================================================================
// FONCTIONS D'INFORMATION
// ============================================================================

std::string ToString(const NoeudD* noeud)
{
    if (noeud == NULL) return "[]";
    char buffer[20];
    snprintf(buffer, sizeof(buffer), "[%d]", noeud->donnee);
    return std::string(buffer);
}

std::string ToString(const ListeDouble* liste)
{
    if (liste == NULL) return "Erreur: Liste NULL";
    if (liste->tete == NULL) return "[]";

    std::string result = "";
    NoeudD* courant = liste->tete;
    int compte = 0;

    while (courant != NULL && compte < liste->taille) {
        if (!result.empty()) {
            result += " <-> ";
        }
        result += ToString(courant);
        courant = courant->suivant;
        compte++;
    }

    if (liste->estCirculaire) {
        result += " <-> [TETE]";
    }

    return result;
}

int CompterElements(const ListeDouble* liste)
{
    if (liste == NULL) return -1;
    return liste->taille;
}

bool EstVide(const ListeDouble* liste)
{
    if (liste == NULL) return true;
    return liste->tete == NULL;
}

// NOTE: ContientCycle n'est pas nécessaire pour une liste doublement chaînée standard
// car le précédent de la tête est NULL et le suivant de la queue est NULL (si non circulaire).
// Si on vérifiait un cycle *mal formé* (e.g. noeud pointant ailleurs), on utiliserait
// l'algorithme du Lièvre et de la Tortue sur le pointeur 'suivant'.
bool ContientCycle(const ListeDouble* liste)
{
    if (liste == NULL) return false;
    // Si la liste est vide ou marquée circulaire, l'état est clair
    if (liste->estCirculaire) return true;
    if (liste->taille <= 1) return false;
    
    // Dans une liste doublement chaînée linéaire correctement formée:
    // tete->precedent == NULL et queue->suivant == NULL.
    // On peut vérifier les deux extrémités:
    if (liste->tete->precedent != NULL || liste->queue->suivant != NULL) {
        // Cela indique une mauvaise formation ou un cycle non marqué
        return true; 
    }
    return false;
}

// ============================================================================
// FONCTIONS DE CONVERSION ET TRANSFORMATION
// ============================================================================

void RendreCirculaire(ListeDouble* liste)
{
    if (liste == NULL || liste->taille < 1 || liste->estCirculaire) return;
    
    // Lier la tête à la queue et la queue à la tête
    liste->queue->suivant = liste->tete;
    liste->tete->precedent = liste->queue;
    
    liste->estCirculaire = true;
}

void RendreLineaire(ListeDouble* liste)
{
    if (liste == NULL || !liste->estCirculaire) return;
    
    // Casser les liens de la tête et de la queue
    liste->queue->suivant = NULL;
    liste->tete->precedent = NULL;
    
    liste->estCirculaire = false;
}

void Inverser(ListeDouble* liste)
{
    if (liste == NULL || liste->taille < 2) return;

    // Gérer temporairement la circularité
    bool etaitCirculaire = liste->estCirculaire;
    if (etaitCirculaire) RendreLineaire(liste);

    NoeudD* temp = NULL;
    NoeudD* courant = liste->tete;

    // Parcourir et échanger les pointeurs 'precedent' et 'suivant' de chaque nœud
    while (courant != NULL) {
        temp = courant->precedent;       // Sauvegarder 'precedent'
        courant->precedent = courant->suivant; // 'precedent' devient 'suivant'
        courant->suivant = temp;       // 'suivant' devient l'ancien 'precedent'
        courant = courant->precedent;    // Avancer (note: l'ancien suivant est maintenant le precedent!)
    }

    // Échanger la tête et la queue de la liste
    temp = liste->tete;
    liste->tete = liste->queue;
    liste->queue = temp;

    // Restaurer la circularité
    if (etaitCirculaire) RendreCirculaire(liste);
}

void Trier(ListeDouble* liste)
{
    // L'implémentation d'un tri efficace (e.g., Tri par Fusion) est complexe.
    // Pour une implémentation simple de base (Tri par insertion):
    if (liste == NULL || liste->taille < 2) return;

    // Gérer temporairement la circularité
    bool etaitCirculaire = liste->estCirculaire;
    if (etaitCirculaire) RendreLineaire(liste);

    // Initialiser une liste triée (juste la tête de la liste originale)
    NoeudD* trie = liste->tete->suivant;
    liste->tete->suivant = NULL;
    liste->queue = liste->tete; // La nouvelle queue est la tête

    while (trie != NULL) {
        NoeudD* courant = trie;
        trie = trie->suivant;
        
        // Trouver la position d'insertion dans la liste triée
        NoeudD* search = liste->tete;
        while (search != NULL && courant->donnee > search->donnee) {
            search = search->suivant;
        }

        // Insérer 'courant' avant 'search'
        if (search == liste->tete) {
            // Insertion au début
            courant->suivant = liste->tete;
            courant->precedent = NULL;
            liste->tete->precedent = courant;
            liste->tete = courant;
        } else if (search == NULL) {
            // Insertion à la fin
            courant->precedent = liste->queue;
            courant->suivant = NULL;
            liste->queue->suivant = courant;
            liste->queue = courant;
        } else {
            // Insertion au milieu
            courant->suivant = search;
            courant->precedent = search->precedent;
            search->precedent->suivant = courant;
            search->precedent = courant;
        }
    }
    
    // Restaurer la circularité
    if (etaitCirculaire) RendreCirculaire(liste);
}