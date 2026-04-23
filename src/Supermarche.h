#ifndef SUPERMARCHE_H
#define SUPERMARCHE_H

#include <vector>
#include <iostream>
#include "Caisse.h"
#include "Client.h"

class Supermarche {
private:
    std::vector<Caisse> lesCaisses;
    int totalClientsServis; // NOUVEAU : Le compteur global

public:
    Supermarche() {
        lesCaisses.push_back(Caisse(1)); // Index 0 (Express)
        lesCaisses.push_back(Caisse(2)); // Index 1
        lesCaisses.push_back(Caisse(3)); // Index 2
        totalClientsServis = 0;
    }

    int getTotalClientsServis() const { return totalClientsServis; }

    void dirigerClient(Client c) {
        if (c.getNombreArticles() <= 5) {
            lesCaisses[0].ajouterClient(c);
            std::cout << "-> " << c.toString() << " dirige en Caisse 1 [EXPRESS]" << std::endl;
        } else {
            int indexCaisseChoisie = 1;
            if (lesCaisses[2].getNombreClients() < lesCaisses[1].getNombreClients()) {
                indexCaisseChoisie = 2;
            }
            lesCaisses[indexCaisseChoisie].ajouterClient(c);
            std::cout << "-> " << c.toString() << " dirige en Caisse " << lesCaisses[indexCaisseChoisie].getId() << " [ORDINAIRE]" << std::endl;
        }
    }

    // NOUVEAU : Une fonction pour faire travailler une caisse
    void servirClientEnCaisse(int indexCaisse) {
        lesCaisses[indexCaisse].servirClient();
        totalClientsServis++; // On ajoute +1 au compteur
        std::cout << "Un client a ete servi a la Caisse " << lesCaisses[indexCaisse].getId() << " !" << std::endl;
    }

    // NOUVEAU : Une fonction pour fermer une caisse
    void fermerCaisse(int indexCaisse) {
        lesCaisses[indexCaisse].fermer();
    }

    void afficherEtat() {
        std::cout << "\n--- ETAT DES CAISSES ---" << std::endl;
        for (int i = 0; i < lesCaisses.size(); i++) {
            std::cout << "Caisse " << lesCaisses[i].getId();
            if (i == 0) std::cout << " [EXPRESS]";
            std::cout << " : " << lesCaisses[i].getNombreClients() << " client(s) en attente. ";
            std::cout << "(Temps estime : " << lesCaisses[i].getTempsAttente() << " s)" << std::endl; // Affichage du temps !
        }
        std::cout << "Total clients servis aujourd'hui : " << totalClientsServis << std::endl;
        std::cout << "------------------------\n" << std::endl;
    }

    // NOUVEAU : Fonction pour générer l'état du supermarché au format JSON
    std::string getEtatJSON() {
        std::string json = "{";
        json += "\"totalClientsServis\": " + std::to_string(totalClientsServis) + ", ";
        json += "\"caisses\": [";
        
        for (int i = 0; i < lesCaisses.size(); i++) {
            json += "{";
            json += "\"id\": " + std::to_string(lesCaisses[i].getId()) + ", ";
            json += "\"nombreClients\": " + std::to_string(lesCaisses[i].getNombreClients()) + ", ";
            json += "\"tempsAttente\": " + std::to_string(lesCaisses[i].getTempsAttente());
            json += "}";
            
            // On ajoute une virgule s'il y a encore d'autres caisses après
            if (i < lesCaisses.size() - 1) {
                json += ", ";
            }
        }
        json += "]}";
        return json;
    }
};

#endif