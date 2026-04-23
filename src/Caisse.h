#ifndef CAISSE_H
#define CAISSE_H

#include <queue>
#include <stdexcept>  // NOUVEAU : Permet de lever des erreurs de sécurité
#include <string>
#include "Client.h"

class Caisse {
private:
    int id;
    bool estOuverte;
    std::queue<Client> fileDAttente;
    int totalArticlesEnAttente; // NOUVEAU : Pour calculer le temps total

public:
    Caisse(int idCaisse) {
        id = idCaisse;
        estOuverte = true;
        totalArticlesEnAttente = 0; // Au début, il y a 0 article
    }

    int getId() const { return id; }
    bool getEstOuverte() const { return estOuverte; }
    int getNombreClients() const { return fileDAttente.size(); }

    // NOUVEAU : Calcul du temps d'attente (5 secondes par article)
    int getTempsAttente() const {
        return totalArticlesEnAttente * 5; 
    }

    // MODIFIE : Sécurité sur la fermeture
    void fermer() { 
        if (!fileDAttente.empty()) {
            // S'il y a du monde, on lève une erreur bloquante !
            throw std::runtime_error("ERREUR : Impossible de fermer la Caisse " + std::to_string(id) + ", des clients attendent !");
        }
        estOuverte = false; 
    }
    
    void ouvrir() { estOuverte = true; }

    // MODIFIE : On met à jour le compteur d'articles
    void ajouterClient(Client c) {
        fileDAttente.push(c);
        totalArticlesEnAttente += c.getNombreArticles(); // On additionne les articles
    }

    // MODIFIE : Sécurité sur le service
    void servirClient() {
        if (fileDAttente.empty()) {
            // Si la caisse est vide, on lève une erreur !
            throw std::runtime_error("ERREUR : La Caisse " + std::to_string(id) + " est deja vide !");
        }
        
        Client c = fileDAttente.front(); // On regarde le premier client
        totalArticlesEnAttente -= c.getNombreArticles(); // On soustrait ses articles du total
        fileDAttente.pop(); // On le fait sortir de la file
    }
};

#endif