#include <iostream>
#include <string>
#include <vector>
#include <cstdlib> // Pour la simulation de free/delete

// --- 1. Structure du Noeud ---
struct NoeudD {
    int donnee;
    NoeudD* precedent;
    NoeudD* suivant;

    // Constructeur C++ pour faciliter la création des noeuds
    NoeudD(int val) : donnee(val), precedent(nullptr), suivant(nullptr) {}
};

// --- 2. Classe de la Liste Doublement Chaînée ---
class ListeDouble {
public:
    NoeudD* tete;
    NoeudD* queue;
    int taille;
    bool estCirculaire;

    // Constructeur pour initialiser la liste (similaire à Initialiser)
    ListeDouble() : tete(nullptr), queue(nullptr), taille(0), estCirculaire(false) {}

    // Destructeur (pour nettoyer la mémoire automatiquement)
    ~ListeDouble() {
        nettoyer();
    }

    // --- Fonctions de Base ---

    bool estVide() const {
        return tete == nullptr;
    }

    void nettoyer() {
        NoeudD* courant = tete;
        NoeudD* suivant = nullptr;
        // On s'assure de ne pas entrer dans une boucle infinie si la liste est circulaire
        if (estCirculaire) {
            queue->suivant = nullptr; 
            tete->precedent = nullptr;
            estCirculaire = false;
        }

        while (courant != nullptr) {
            suivant = courant->suivant;
            delete courant; // Libération de la mémoire
            courant = suivant;
        }
        tete = nullptr;
        queue = nullptr;
        taille = 0;
    }

    // --- Fonctions d'Insertion ---

    void insererDebut(int val) {
        NoeudD* nouveauNoeud = new NoeudD(val);
        if (estVide()) {
            tete = nouveauNoeud;
            queue = nouveauNoeud;
        } else {
            nouveauNoeud->suivant = tete;
            tete->precedent = nouveauNoeud;
            tete = nouveauNoeud;
        }
        taille++;
    }

    void insererFin(int val) {
        NoeudD* nouveauNoeud = new NoeudD(val);
        if (estVide()) {
            tete = nouveauNoeud;
            queue = nouveauNoeud;
        } else {
            nouveauNoeud->precedent = queue;
            queue->suivant = nouveauNoeud;
            queue = nouveauNoeud;
        }
        taille++;
    }

    // --- Fonction de Suppression (simplifiée) ---

    bool supprimerDebut() {
        if (estVide()) {
            return false;
        }
        NoeudD* aSupprimer = tete;
        if (tete == queue) { // Un seul élément
            tete = nullptr;
            queue = nullptr;
        } else {
            tete = tete->suivant;
            if (tete != nullptr) {
                tete->precedent = nullptr;
            }
        }
        delete aSupprimer;
        taille--;
        return true;
    }

    // --- Fonction de Recherche (simplifiée) ---

    NoeudD* rechercherValeur(int val) {
        NoeudD* courant = tete;
        while (courant != nullptr) {
            if (courant->donnee == val) {
                return courant;
            }
            courant = courant->suivant;
        }
        return nullptr;
    }
};

// ============================================================================
// LOGIQUE DE TEST SIMPLIFIÉE (Méthode Manuelle)
// ============================================================================

// Fonction d'assertion simple
void assert_equal(int attendu, int actuel, const std::string& message) {
    if (attendu != actuel) {
        std::cerr << " Échec: " << message << ". Attendu: " << attendu << ", Obtenu: " << actuel << std::endl;
    } else {
        std::cout << " Succès: " << message << std::endl;
    }
}

void assert_true(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << " Échec: " << message << std::endl;
    } else {
        std::cout << " Succès: " << message << std::endl;
    }
}

// Fonction de Test 1: Création et Initialisation
void test_initialisation() {
    std::cout << "\n--- Test 1: Initialisation et Base ---\n";
    ListeDouble liste;

    assert_true(liste.tete == nullptr, "La tête devrait être NULL");
    assert_true(liste.queue == nullptr, "La queue devrait être NULL");
    assert_equal(0, liste.taille, "La taille devrait être 0");
    assert_true(liste.estVide(), "La liste devrait être vide");
}

// Fonction de Test 2: Insertion au Début
void test_insertion_debut() {
    std::cout << "\n--- Test 2: Insertion au Début ---\n";
    ListeDouble liste;

    liste.insererDebut(10);
    assert_equal(10, liste.tete->donnee, "Tête après premier élément doit être 10");
    assert_equal(1, liste.taille, "Taille doit être 1");

    liste.insererDebut(20);
    assert_equal(20, liste.tete->donnee, "Nouvelle tête doit être 20");
    assert_equal(10, liste.queue->donnee, "La queue doit rester 10");
    assert_equal(2, liste.taille, "Taille doit être 2");
    
    // Vérification cruciale du double chaînage
    assert_true(liste.tete->suivant == liste.queue, "Lien suivant de la tête vérifié");
    assert_true(liste.queue->precedent == liste.tete, "Lien précédent de la queue vérifié");
}

// Fonction de Test 3: Insertion à la Fin
void test_insertion_fin() {
    std::cout << "\n--- Test 3: Insertion à la Fin ---\n";
    ListeDouble liste;

    liste.insererFin(10);
    liste.insererFin(20);
    
    assert_equal(10, liste.tete->donnee, "Tête doit rester 10");
    assert_equal(20, liste.queue->donnee, "Nouvelle queue doit être 20");
    assert_equal(2, liste.taille, "Taille doit être 2");
    
    // Vérification cruciale du double chaînage
    assert_true(liste.tete->suivant == liste.queue, "Lien suivant de la tête vérifié");
    assert_true(liste.queue->precedent == liste.tete, "Lien précédent de la queue vérifié");
}

// Fonction de Test 4: Suppression au Début
void test_suppression_debut() {
    std::cout << "\n--- Test 4: Suppression au Début ---\n";
    ListeDouble liste;
    liste.insererFin(10);
    liste.insererFin(20);
    liste.insererFin(30); // Liste: [10, 20, 30]

    liste.supprimerDebut(); // Liste: [20, 30]
    assert_equal(20, liste.tete->donnee, "La nouvelle tête doit être 20");
    assert_equal(2, liste.taille, "Taille doit être 2");

    liste.supprimerDebut(); // Liste: [30]
    liste.supprimerDebut(); // Liste: []

    assert_true(liste.estVide(), "La liste doit être vide après suppression des éléments");
}

// Fonction de Test 5: Recherche
void test_recherche() {
    std::cout << "\n--- Test 5: Recherche ---\n";
    ListeDouble liste;
    liste.insererFin(10);
    liste.insererFin(20);
    liste.insererFin(30);

    NoeudD* trouve20 = liste.rechercherValeur(20);
    assert_true(trouve20 != nullptr, "La valeur 20 devrait être trouvée");
    if (trouve20 != nullptr) {
        assert_equal(20, trouve20->donnee, "La donnée du nœud trouvé doit être 20");
    }

    NoeudD* trouve99 = liste.rechercherValeur(99);
    assert_true(trouve99 == nullptr, "La valeur 99 ne devrait pas être trouvée");
}

// ============================================================================
// MAIN
// ============================================================================

int main() {
    std::cout << ">>> Démarrage des tests de la Liste Doublement Chaînée (Style Étudiant C++) <<<" << std::endl;

    test_initialisation();
    test_insertion_debut();
    test_insertion_fin();
    test_suppression_debut();
    test_recherche();

    std::cout << "\n>>> Fin des tests <<<" << std::endl;
    return 0;
}