#include <iostream>
#include <string>
#include <sstream> // Pour utiliser stringstream pour ToString
#include <vector>
#include <algorithm> // Pour std::find, si besoin pour d'autres fonctionnalités

// ============================================================================
// STRUCTURES C++ (Classes)
// ============================================================================

// --- 1. Structure du Noeud (Node) ---
struct Noeud {
    int donnee;
    Noeud* suivant;

    // Constructeur C++ pour initialiser le nœud facilement
    Noeud(int val) : donnee(val), suivant(nullptr) {}
};

// --- 2. Classe de la Liste Simplement Chaînée ---
class ListeSimple {
public:
    Noeud* tete;
    Noeud* queue;
    int taille;
    bool estCirculaire; // Maintenu pour le test de RendreCirculaire

    // Constructeur : Remplace AllocateSimple et Initialiser
    ListeSimple() : tete(nullptr), queue(nullptr), taille(0), estCirculaire(false) {}

    // Destructeur : Remplace Detruire (nettoie la mémoire automatiquement)
    ~ListeSimple() {
        nettoyer();
    }

    // --- Fonctions de Base (Méthodes) ---

    // Remplace EstVide
    bool estVide() const {
        return tete == nullptr;
    }

    // Remplace Nettoyer
    void nettoyer() {
        Noeud* courant = tete;
        
        // Casser la boucle si circulaire avant de nettoyer
        if (estCirculaire && queue != nullptr) {
            queue->suivant = nullptr;
            estCirculaire = false;
        }

        while (courant != nullptr) {
            Noeud* aSupprimer = courant;
            courant = courant->suivant;
            delete aSupprimer; // Libération de la mémoire
        }
        tete = nullptr;
        queue = nullptr;
        taille = 0;
    }

    // --- Fonctions d'Insertion (Simplifiées) ---

    // Remplace InsererDebut
    void insererDebut(int val) {
        Noeud* nouveauNoeud = new Noeud(val);
        if (estVide()) {
            tete = nouveauNoeud;
            queue = nouveauNoeud;
        } else {
            nouveauNoeud->suivant = tete;
            tete = nouveauNoeud;
        }
        taille++;
    }

    // Remplace InsererFin
    void insererFin(int val) {
        Noeud* nouveauNoeud = new Noeud(val);
        if (estVide()) {
            tete = nouveauNoeud;
            queue = nouveauNoeud;
        } else {
            queue->suivant = nouveauNoeud;
            queue = nouveauNoeud;
        }
        taille++;
    }

    // --- Fonctions de Suppression (Simplifiées) ---

    // Remplace SupprimerDebut
    bool supprimerDebut() {
        if (estVide()) {
            return false;
        }
        Noeud* aSupprimer = tete;
        tete = tete->suivant;
        
        if (tete == nullptr) { // Si la liste devient vide
            queue = nullptr;
        }
        
        delete aSupprimer;
        taille--;
        return true;
    }

    // --- Fonctions de Recherche (Simplifiées) ---

    // Remplace RechercherValeur
    Noeud* rechercherValeur(int val) const {
        Noeud* courant = tete;
        while (courant != nullptr) {
            if (courant->donnee == val) {
                return courant;
            }
            courant = courant->suivant;
        }
        return nullptr;
    }

    // --- Autres Fonctions (pour les tests) ---

    // Remplace RendreCirculaire
    void rendreCirculaire() {
        if (!estVide() && !estCirculaire) {
            queue->suivant = tete;
            estCirculaire = true;
        }
    }

    // Remplace ContientCycle (Algorithme du lièvre et de la tortue)
    bool contientCycle() const {
        if (estCirculaire) return true; // Optimisation pour notre propre marqueur
        
        Noeud* tortue = tete;
        Noeud* lievre = tete;

        while (lievre != nullptr && lievre->suivant != nullptr) {
            tortue = tortue->suivant;
            lievre = lievre->suivant->suivant;
            if (tortue == lievre) {
                return true;
            }
        }
        return false;
    }
    
    // Remplace ToString
    std::string toString() const {
        std::stringstream ss;
        ss << "Liste[";
        Noeud* courant = tete;
        // Gère la circularité pour éviter une boucle infinie dans l'affichage
        int limite = taille; 

        while (courant != nullptr && limite > 0) {
            ss << courant->donnee;
            courant = courant->suivant;
            if (courant != nullptr && limite > 1) {
                ss << ", ";
            }
            limite--;
        }
        
        if (estCirculaire) {
            ss << " ... (Circulaire)";
        }
        ss << "]";
        return ss.str();
    }
};

// ============================================================================
// LOGIQUE DE TEST SIMPLIFIÉE (Méthode Manuelle C++)
// ============================================================================

int testsPasses = 0;
int testsEchoues = 0;

void assert_equal(int attendu, int actuel, const std::string& message) {
    if (attendu != actuel) {
        std::cerr << " Échec (" << ++testsEchoues << "): " << message << ". Attendu: " << attendu << ", Obtenu: " << actuel << std::endl;
    } else {
        std::cout << " Succès: " << message << std::endl;
        testsPasses++;
    }
}

void assert_true(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << " Échec (" << ++testsEchoues << "): " << message << std::endl;
    } else {
        std::cout << " Succès: " << message << std::endl;
        testsPasses++;
    }
}

void assert_false(bool condition, const std::string& message) {
    assert_true(!condition, message);
}

void assert_null(void* pointeur, const std::string& message) {
    assert_true(pointeur == nullptr, message);
}

void assert_not_null(void* pointeur, const std::string& message) {
    assert_true(pointeur != nullptr, message);
}

// --- Fonctions de Test Remplaçant TEST_CASE ---

void test_initialisation_et_base() {
    std::cout << "\n--- Test 1: Initialisation et Base ---\n";
    
    // 1. Test du constructeur (remplace TestCreerListe/TestInitialiser)
    ListeSimple liste;

    assert_null(liste.tete, "La tête devrait être NULL après construction");
    assert_equal(0, liste.taille, "La taille devrait être 0");
    assert_true(liste.estVide(), "La liste devrait être vide");

    // 2. Test Insertion/Suppression (remplace EstVide)
    liste.insererDebut(10);
    assert_false(liste.estVide(), "Liste ne devrait pas être vide après insertion");
    assert_equal(1, liste.taille, "Taille doit être 1");

    liste.supprimerDebut();
    assert_true(liste.estVide(), "Liste devrait être vide après suppression");
    assert_equal(0, liste.taille, "Taille doit être 0");
}

void test_insertion_debut_fin() {
    std::cout << "\n--- Test 2: Insertion Début et Fin ---\n";
    ListeSimple liste;

    // Insertion Début (remplace TestInsererDebut)
    liste.insererDebut(10);
    liste.insererDebut(20); // Liste: [20, 10]
    assert_equal(20, liste.tete->donnee, "La tête devrait être 20");
    assert_equal(10, liste.queue->donnee, "La queue devrait être 10");
    assert_equal(2, liste.taille, "La taille devrait être 2");
    
    liste.nettoyer();

    // Insertion Fin (remplace TestInsererFin)
    liste.insererFin(10);
    liste.insererFin(20); // Liste: [10, 20]
    assert_equal(10, liste.tete->donnee, "La tête devrait rester 10");
    assert_equal(20, liste.queue->donnee, "La nouvelle queue devrait être 20");
    assert_equal(2, liste.taille, "La taille devrait être 2");

    // Vérification du lien pour le débutant
    assert_equal(20, liste.tete->suivant->donnee, "Le suivant de la tête doit être 20");

    liste.nettoyer();
}

void test_suppression_debut() {
    std::cout << "\n--- Test 3: Suppression Début ---\n";
    ListeSimple liste;
    liste.insererFin(10);
    liste.insererFin(20); // Liste: [10, 20]

    // Suppression du premier élément
    assert_true(liste.supprimerDebut(), "Suppression début devrait réussir");
    assert_equal(20, liste.tete->donnee, "La nouvelle tête devrait être 20");
    assert_equal(1, liste.taille, "La taille devrait être 1");

    // Suppression du dernier élément
    assert_true(liste.supprimerDebut(), "Suppression dernier élément devrait réussir");
    assert_true(liste.estVide(), "La liste devrait être vide");
}


void test_recherche() {
    std::cout << "\n--- Test 4: Recherche ---\n";
    ListeSimple liste;
    liste.insererFin(10);
    liste.insererFin(20);
    liste.insererFin(30); // Liste: [10, 20, 30]

    // Recherche de valeur existante (remplace TestRechercherValeur)
    Noeud* resultat20 = liste.rechercherValeur(20);
    assert_not_null(resultat20, "Devrait trouver la valeur 20");
    if (resultat20 != nullptr) {
        assert_equal(20, resultat20->donnee, "Le nœud trouvé devrait contenir 20");
    }

    // Recherche de valeur inexistante
    Noeud* resultat99 = liste.rechercherValeur(99);
    assert_null(resultat99, "Ne devrait pas trouver la valeur 99");
}

void test_circularite() {
    std::cout << "\n--- Test 5: Circularité ---\n";
    ListeSimple liste;
    liste.insererFin(1);
    liste.insererFin(2);
    liste.insererFin(3);
    
    // 1. Liste linéaire (remplace TestContientCycle)
    assert_false(liste.contientCycle(), "Liste linéaire ne devrait pas avoir de cycle");
    
    // 2. Rendre circulaire (remplace TestRendreCirculaire)
    liste.rendreCirculaire();
    assert_true(liste.estCirculaire, "Le flag circulaire devrait être true");
    assert_true(liste.queue->suivant == liste.tete, "La queue devrait pointer vers la tête");
    assert_true(liste.contientCycle(), "Liste circulaire devrait détecter un cycle");

    // Nettoyage sécurisé après circularité
    liste.nettoyer();
    assert_false(liste.estCirculaire, "Le flag circulaire devrait être false après nettoyage");
    assert_true(liste.estVide(), "La liste doit être vide après nettoyage");
}

void test_affichage() {
    std::cout << "\n--- Test 6: Affichage (ToString) ---\n";
    ListeSimple liste;
    liste.insererFin(10);
    liste.insererFin(20); // Liste: [10, 20]

    std::string s = liste.toString();
    std::cout << "Résultat ToString: " << s << std::endl;

    assert_true(s.find("10") != std::string::npos && s.find("20") != std::string::npos, "ToString devrait contenir 10 et 20");
    assert_true(s.find("Liste[10, 20]") != std::string::npos, "Le format est incorrect");
    
    liste.nettoyer();
    std::string s_vide = liste.toString();
    assert_true(s_vide.find("Liste[]") != std::string::npos, "ToString liste vide incorrect");
}

// ============================================================================
// MAIN
// ============================================================================

int main() {
    std::cout << ">>> Démarrage des tests de la Liste Simplement Chaînée (Style Étudiant C++) <<<" << std::endl;

    test_initialisation_et_base();
    test_insertion_debut_fin();
    test_suppression_debut();
    test_recherche();
    test_circularite();
    test_affichage();

    std::cout << "\n---------------------------------------------------" << std::endl;
    std::cout << "Résumé des Tests : " << testsPasses << " Succès, " << testsEchoues << " Échecs" << std::endl;
    std::cout << ">>> Fin des tests <<<" << std::endl;
    return (testsEchoues == 0) ? 0 : 1;
}