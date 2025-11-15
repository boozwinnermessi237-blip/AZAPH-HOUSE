#include "ListS.h"
#include <stdlib.h> // Pour malloc, free
#include <stdio.h>  // Pour NULL
#include <stdbool.h> // Pour bool et true/false
#include <string.h> // Pour sprintf
#include <stddef.h> // Pour NULL

// ============================================================================
// FONCTIONS DE CRÉATION ET DESTRUCTION
// ============================================================================

ListeSimple CreerSimple()
{
    // ALGORITHME :
    // 1. Déclarer une variable ListeSimple
    ListeSimple liste;

    // 2. Initialiser tous les champs (tete, queue à NULL, taille à 0, estAllouee à false)
    liste.tete = NULL;
    liste.queue = NULL;
    liste.taille = 0;
    liste.estCirculaire = false;
    liste.estAllouee = false;

    // 3. Retourner la liste
    return liste;
}

void Nettoyer(ListeSimple* liste)
{
    // ALGORITHME :
    // 1. Vérifier si le pointeur liste est valide
    if (liste == NULL) return;
    
    // Casser le lien circulaire s'il existe
    if (liste->estCirculaire && liste->queue != NULL) {
        liste->queue->suivant = NULL;
    }

    // 2. Parcourir tous les nœuds de la liste et les supprimer un par un
    NoeudS* courant = liste->tete;
    NoeudS* suivant;
    
    while (courant != NULL) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }

    // 3. Réinitialiser tete et queue à NULL, taille à 0
    liste->tete = NULL;
    liste->queue = NULL;
    liste->taille = 0;
    
    // 4. Conserver les autres propriétés
    liste->estCirculaire = false; // Par définition, une liste vide n'est pas circulaire.
}

void Initialiser(ListeSimple* liste)
{
    // ALGORITHME :
    // 1. Vérifier si le pointeur liste est valide
    if (liste == NULL) return;

    // 2. Si la liste contient des éléments, les supprimer tous
    Nettoyer(liste);

    // 3. Réinitialiser tous les champs
    liste->estCirculaire = false;
    // La propriété estAllouee est conservée
}

void Detruire(ListeSimple* liste)
{
    // ALGORITHME :
    // 1. Vérifier si le pointeur liste est valide
    if (liste == NULL) return;

    // 2. Appeler Nettoyer pour supprimer tous les nœuds
    Nettoyer(liste);

    // 3. Si la liste était allouée dynamiquement, libérer la mémoire de la structure
    if (liste->estAllouee) {
        free(liste);
    }
}

// ============================================================================
// FONCTIONS D'INSERTION
// ============================================================================

void InsererDebut(ListeSimple* liste, int valeur)
{
    if (liste == NULL) return;
    NoeudS* nouveau = CreerNoeudS(valeur);
    if (nouveau == NULL) return;

    if (liste->tete == NULL) {
        // Cas 1 : Liste vide
        liste->tete = nouveau;
        liste->queue = nouveau;
        // nouveau->suivant est déjà NULL
    } else {
        // Cas 2 : Liste non vide
        nouveau->suivant = liste->tete; // Nouveau pointe vers l'ancienne tête
        liste->tete = nouveau;           // Le nouveau devient la tête
    }

    // Gérer la circularité si nécessaire
    if (liste->estCirculaire) {
        liste->queue->suivant = liste->tete;
    }

    liste->taille++;
}

void InsererFin(ListeSimple* liste, int valeur)
{
    if (liste == NULL) return;
    NoeudS* nouveau = CreerNoeudS(valeur);
    if (nouveau == NULL) return;

    if (liste->tete == NULL) {
        // Cas 1 : Liste vide (utilise InsererDebut)
        liste->tete = nouveau;
        liste->queue = nouveau;
    } else {
        // Cas 2 : Liste non vide
        liste->queue->suivant = nouveau; // Ancienne queue pointe vers le nouveau
        liste->queue = nouveau;           // Le nouveau devient la queue
    }

    // Gérer la circularité
    if (liste->estCirculaire) {
        liste->queue->suivant = liste->tete;
    } else {
        nouveau->suivant = NULL; // Assurer la terminaison pour la liste linéaire
    }

    liste->taille++;
}

bool InsererApres(ListeSimple* liste, NoeudS* precedent, int valeur)
{
    if (liste == NULL || precedent == NULL) return false;
    
    // S'assurer que 'precedent' appartient bien à la liste (simplification : on suppose qu'il y appartient)

    NoeudS* nouveau = CreerNoeudS(valeur);
    if (nouveau == NULL) return false;
    
    // 4. Nouveau nœud->suivant = precedent->suivant
    nouveau->suivant = precedent->suivant;

    // 5. precedent->suivant = nouveau nœud
    precedent->suivant = nouveau;
    
    // 6. Si precedent était la queue, mettre à jour queue
    if (precedent == liste->queue) {
        liste->queue = nouveau;
        // Gérer la circularité
        if (liste->estCirculaire) {
            liste->queue->suivant = liste->tete;
        }
    }
    
    // 7. Incrémenter la taille
    liste->taille++;

    // 8. Retourner true
    return true;
}

bool InsererAvant(ListeSimple* liste, NoeudS* suivant, int valeur)
{
    if (liste == NULL || suivant == NULL) return false;
    
    // 3. Si suivant est la tête, utiliser InsererDebut
    if (suivant == liste->tete) {
        InsererDebut(liste, valeur);
        return true;
    }

    // 4. Sinon : Trouver le nœud précédent de suivant
    NoeudS* precedent = TrouverPrecedent(liste, suivant);

    if (precedent == NULL) {
        // La cible n'a pas de précédent (elle n'est pas dans la liste ou est la tête)
        return false;
    }
    
    // 4. (suite) Utiliser InsererApres avec le précédent trouvé
    return InsererApres(liste, precedent, valeur);
}

bool InsererPosition(ListeSimple* liste, int position, int valeur)
{
    if (liste == NULL || position < 0 || position > liste->taille) {
        return false;
    }

    // 3. Si position == 0, utiliser InsererDebut
    if (position == 0) {
        InsererDebut(liste, valeur);
        return true;
    }

    // 4. Si position == taille, utiliser InsererFin
    if (position == liste->taille) {
        InsererFin(liste, valeur);
        return true;
    }

    // 5. Sinon : Parcourir la liste jusqu'au nœud à position-1 (le précédent)
    NoeudS* precedent = liste->tete;
    for (int i = 0; i < position - 1; ++i) {
        precedent = precedent->suivant;
    }

    // 5. (suite) Utiliser InsererApres avec ce nœud
    return InsererApres(liste, precedent, valeur);
}

void InsererTrie(ListeSimple* liste, int valeur)
{
    if (liste == NULL) return;

    // 2. Si liste vide ou valeur <= tête->donnee, utiliser InsererDebut
    if (liste->tete == NULL || valeur <= liste->tete->donnee) {
        InsererDebut(liste, valeur);
        return;
    }

    // 3. Si valeur >= queue->donnee, utiliser InsererFin
    // (Cette vérification est optionnelle mais optimise l'insertion en fin)
    if (liste->queue != NULL && valeur >= liste->queue->donnee) {
        InsererFin(liste, valeur);
        return;
    }

    // 4. Sinon : Parcourir la liste jusqu'à trouver la position d'insertion
    NoeudS* courant = liste->tete;

    // Parcourir tant qu'on a un suivant et que la valeur est plus grande
    // que la donnée du nœud suivant
    while (courant->suivant != NULL && valeur > courant->suivant->donnee) {
        // Arrêter dans le cas circulaire pour éviter une boucle infinie
        if (liste->estCirculaire && courant->suivant == liste->tete) break;
        courant = courant->suivant;
    }

    // Insérer après 'courant'
    InsererApres(liste, courant, valeur);
}

// ============================================================================
// FONCTIONS DE SUPPRESSION
// ============================================================================

bool SupprimerDebut(ListeSimple* liste)
{
    if (liste == NULL || liste->tete == NULL) return false;

    // 2. Sauvegarder l'ancienne tête
    NoeudS* aSupprimer = liste->tete;

    // 3. Si un seul élément
    if (liste->tete == liste->queue) {
        liste->tete = NULL;
        liste->queue = NULL;
    } 
    // 4. Sinon
    else {
        liste->tete = liste->tete->suivant; // Nouvelle tête
        
        // Gérer la circularité
        if (liste->estCirculaire) {
            liste->queue->suivant = liste->tete;
        }
    }

    // 5. Détruire l'ancienne tête
    free(aSupprimer);

    // 6. Décrémenter la taille
    liste->taille--;
    
    // 7. Retourner true
    return true;
}

bool SupprimerFin(ListeSimple* liste)
{
    if (liste == NULL || liste->tete == NULL) return false;

    // 2. Si un seul élément
    if (liste->tete == liste->queue) {
        return SupprimerDebut(liste);
    }
    
    // 3. Sinon : Trouver l'avant-dernier nœud (précédent de queue)
    NoeudS* courant = liste->tete;
    while (courant->suivant != liste->queue) {
        courant = courant->suivant;
    }

    NoeudS* aSupprimer = liste->queue;

    // Mettre à jour queue pour pointer vers l'avant-dernier
    liste->queue = courant;
    
    // Casser le lien et mettre à jour la circularité
    if (liste->estCirculaire) {
        liste->queue->suivant = liste->tete;
    } else {
        liste->queue->suivant = NULL;
    }

    // Détruire le nœud queue
    free(aSupprimer);

    // 4. Décrémenter la taille
    liste->taille--;

    // 5. Retourner true
    return true;
}

bool SupprimerNoeud(ListeSimple* liste, NoeudS* cible)
{
    if (liste == NULL || cible == NULL) return false;

    // 2. Si cible est tête
    if (cible == liste->tete) {
        return SupprimerDebut(liste);
    }
    
    // 4. Sinon : Trouver le nœud précédent de cible
    NoeudS* precedent = TrouverPrecedent(liste, cible);
    
    if (precedent == NULL) {
        // Le nœud n'est pas dans la liste ou est la tête (déjà géré)
        return false;
    }
    
    // Rebrancher la chaîne
    precedent->suivant = cible->suivant;

    // 3. Si cible est queue
    if (cible == liste->queue) {
        liste->queue = precedent;
        // Gérer la circularité si la queue est changée
        if (liste->estCirculaire) {
            liste->queue->suivant = liste->tete;
        }
    }
    
    // Détruire cible
    free(cible);
    
    // 5. Décrémenter la taille
    liste->taille--;
    
    // 6. Retourner true
    return true;
}

bool SupprimerValeur(ListeSimple* liste, int valeur)
{
    if (liste == NULL || liste->tete == NULL) return false;
    
    // 2. Rechercher la première occurrence de la valeur
    // Gérer le cas de la tête
    if (liste->tete->donnee == valeur) {
        return SupprimerDebut(liste);
    }

    // Parcourir pour trouver le précédent du nœud cible
    NoeudS* precedent = liste->tete;
    NoeudS* cible = liste->tete->suivant;
    
    // Compteur pour les listes circulaires
    int compte = 0;
    int limite = liste->taille; 

    while (cible != NULL && compte < limite) {
        if (cible->donnee == valeur) {
            // 3. Si trouvée, utiliser SupprimerNoeud
            return SupprimerNoeud(liste, cible);
        }
        precedent = cible;
        cible = cible->suivant;
        compte++;
    }

    // 4. Retourner false si valeur non trouvée
    return false;
}

int SupprimerToutesOccurrences(ListeSimple* liste, int valeur)
{
    if (liste == NULL || liste->tete == NULL) return 0;
    
    int compteur = 0;
    
    // 1. Gérer la suppression en tête (qui pourrait se répéter)
    while (liste->tete != NULL && liste->tete->donnee == valeur) {
        SupprimerDebut(liste);
        compteur++;
        if (liste->tete == NULL) return compteur;
    }

    // 2. Parcourir le reste de la liste
    NoeudS* courant = liste->tete;
    NoeudS* aSupprimer = NULL;
    int limite = liste->taille; 

    for (int i = 0; i < limite && courant != NULL; ) {
        // Vérifier si le SUIVANT est la valeur cible
        if (courant->suivant != NULL && courant->suivant->donnee == valeur) {
            aSupprimer = courant->suivant;
            
            // Rebrancher la chaîne
            courant->suivant = aSupprimer->suivant;
            
            // Mettre à jour la queue si on a supprimé l'ancienne
            if (aSupprimer == liste->queue) {
                liste->queue = courant;
                if (liste->estCirculaire) {
                    liste->queue->suivant = liste->tete;
                }
            }
            
            free(aSupprimer);
            liste->taille--;
            compteur++;
            limite = liste->taille; // Réajuster la limite pour la boucle
            // Ne pas avancer 'courant' car son nouveau suivant doit être vérifié
        } else {
            // Avancer 'courant'
            courant = courant->suivant;
            i++;
            // Arrêter en cas de circulaire si on revient à la tête (déjà gérée)
            if (liste->estCirculaire && courant == liste->tete) break;
        }
    }
    
    return compteur;
}

bool SupprimerPosition(ListeSimple* liste, int position)
{
    if (liste == NULL || position < 0 || position >= liste->taille) return false;

    // 3. Si position == 0, utiliser SupprimerDebut
    if (position == 0) {
        return SupprimerDebut(liste);
    }

    // 4. Si position == taille-1, utiliser SupprimerFin
    if (position == liste->taille - 1) {
        return SupprimerFin(liste);
    }

    // 5. Sinon : Parcourir jusqu'au nœud à la position précédente
    NoeudS* precedent = liste->tete;
    for (int i = 0; i < position - 1; ++i) {
        precedent = precedent->suivant;
    }

    // 5. (suite) Utiliser SupprimerNoeud avec le nœud cible (le suivant du précédent)
    return SupprimerNoeud(liste, precedent->suivant);
}

// ============================================================================
// FONCTIONS DE RECHERCHE
// ============================================================================

NoeudS* RechercherValeur(const ListeSimple* liste, int valeur)
{
    if (liste == NULL || liste->tete == NULL) return NULL;
    
    // 2. Parcourir la liste du début à la fin
    NoeudS* courant = liste->tete;
    int compte = 0;

    while (courant != NULL && compte < liste->taille) {
        // 3. Comparer donnee avec valeur
        if (courant->donnee == valeur) {
            // 4. Si trouvé, retourner le pointeur du nœud
            return courant;
        }
        courant = courant->suivant;
        compte++;
    }
    
    // 5. Si fin de liste atteinte, retourner NULL
    return NULL;
}

NoeudS* ObtenirNoeudPosition(const ListeSimple* liste, int position)
{
    if (liste == NULL || position < 0 || position >= liste->taille) return NULL;

    // 3. Parcourir la liste jusqu'à la position demandée
    NoeudS* courant = liste->tete;
    for (int i = 0; i < position; ++i) {
        courant = courant->suivant;
    }

    // 4. Retourner le pointeur vers le nœud à cette position
    return courant;
}

NoeudS* TrouverPrecedent(const ListeSimple* liste, const NoeudS* cible)
{
    if (liste == NULL || liste->tete == NULL || cible == NULL || cible == liste->tete) {
        // Si cible est la tête, il n'y a pas de précédent
        return NULL;
    }

    // 3. Parcourir la liste pour trouver le précédent
    NoeudS* courant = liste->tete;
    int compte = 0;

    // Parcourir tant que le SUIVANT n'est pas la CIBLE
    while (courant->suivant != cible) {
        courant = courant->suivant;
        
        // Arrêter si on boucle dans une liste circulaire sans trouver (signifie que cible n'est pas dans la liste)
        compte++;
        if (liste->estCirculaire && compte >= liste->taille) return NULL;
        
        // Arrêter si on arrive à NULL (fin de liste linéaire)
        if (courant == NULL) return NULL; 
    }
    
    // 4. Quand courant->suivant == cible, retourner courant
    return courant;
}

// ============================================================================
// FONCTIONS D'INFORMATION
// ============================================================================

std::string ToString(const NoeudS* noeud)
{
    if (noeud == NULL) return "[]";
    // Utilisation de snprintf pour convertir int en char* puis en std::string (C++11+)
    char buffer[20];
    snprintf(buffer, sizeof(buffer), "[%d]", noeud->donnee);
    return std::string(buffer);
}

std::string ToString(const ListeSimple* liste)
{
    if (liste == NULL) return "Erreur: Liste NULL";
    if (liste->tete == NULL) return "[]";

    std::string result = "";
    NoeudS* courant = liste->tete;
    int compte = 0;

    while (courant != NULL && compte < liste->taille) {
        if (!result.empty()) {
            result += " -> ";
        }
        result += ToString(courant);
        courant = courant->suivant;
        compte++;
    }

    // 5. Si circulaire, ajouter "-> [tête]" à la fin
    if (liste->estCirculaire) {
        result += " -> [TETE]";
    }

    return result;
}

int CompterElements(const ListeSimple* liste)
{
    if (liste == NULL) return -1;
    // 2. Retourner simplement liste->taille
    return liste->taille;
}

bool EstVide(const ListeSimple* liste)
{
    if (liste == NULL) return true; // Considérer une liste NULL comme vide
    // 2. Retourner vrai si liste->tete == NULL ou liste->taille == 0
    return liste->tete == NULL; // La tête est la condition suffisante
}

bool ContientCycle(const ListeSimple* liste)
{
    if (liste == NULL || liste->tete == NULL || liste->tete->suivant == NULL) {
        return false;
    }

    // Si le flag est à true, c'est déjà un cycle intentionnel
    if (liste->estCirculaire) return true;

    // 3. Initialiser deux pointeurs : lent (tête) et rapide (tête->suivant)
    NoeudS* lent = liste->tete;
    NoeudS* rapide = liste->tete->suivant;

    // 4. Tant que rapide != NULL et rapide->suivant != NULL
    while (rapide != NULL && rapide->suivant != NULL) {
        // Si lent == rapide, cycle détecté -> retourner true
        if (lent == rapide) return true;

        // lent avance d'un pas, rapide avance de deux pas
        lent = lent->suivant;
        rapide = rapide->suivant->suivant;
    }

    // 5. Retourner false si fin de liste atteinte
    return false;
}

// ============================================================================
// FONCTIONS DE CONVERSION ET TRANSFORMATION
// ============================================================================

void RendreCirculaire(ListeSimple* liste)
{
    if (liste == NULL || liste->taille < 1 || liste->estCirculaire) return;
    
    // 2. Si liste non vide et pas déjà circulaire :
    //    - queue->suivant = tete
    liste->queue->suivant = liste->tete;
    
    //    - liste->estCirculaire = true
    liste->estCirculaire = true;
}

void RendreLineaire(ListeSimple* liste)
{
    if (liste == NULL || !liste->estCirculaire) return;
    
    // 2. Si liste circulaire :
    //    - queue->suivant = NULL
    liste->queue->suivant = NULL;
    
    //    - liste->estCirculaire = false
    liste->estCirculaire = false;
}

void Inverser(ListeSimple* liste)
{
    if (liste == NULL || liste->taille < 2) return;

    // Gérer temporairement la circularité
    bool etaitCirculaire = liste->estCirculaire;
    if (etaitCirculaire) RendreLineaire(liste);

    // Initialiser trois pointeurs
    NoeudS* prev = NULL;
    NoeudS* curr = liste->tete;
    NoeudS* next = NULL;
    
    // Échanger tete et queue au début de la fonction
    // (Mais les garder en tête pour la fin de la boucle)
    NoeudS* ancienne_queue = liste->queue;

    while (curr != NULL) {
        next = curr->suivant;      // Sauvegarder le suivant
        curr->suivant = prev;      // Inverser le pointeur
        prev = curr;               // Avancer 'prev'
        curr = next;               // Avancer 'curr'
    }

    // Mettre à jour la tête et la queue
    liste->queue = liste->tete; // L'ancienne tête est maintenant la queue
    liste->tete = prev;         // Le dernier 'prev' est la nouvelle tête

    // Restaurer la circularité
    if (etaitCirculaire) RendreCirculaire(liste);
}