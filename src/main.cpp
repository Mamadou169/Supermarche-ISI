#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "../lib/httplib.h" 
#include "Supermarche.h"

using namespace std;

int main() {
    // Initialisation de l'aléatoire pour les clients
    srand(time(0));

    Supermarche monSupermarche;
    httplib::Server serveur;

    cout << "===========================================" << endl;
    cout << "   SERVEUR SUPERMARCHE ISI LANCE (8080)    " << endl;
    cout << "===========================================" << endl;

    // ROUTE : Obtenir l'état complet au format JSON
    serveur.Get("/api/etat", [&](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_content(monSupermarche.getEtatJSON(), "application/json");
    });

    // ROUTE : Ajouter un client (Cerveau de tri)
    serveur.Get("/api/ajouter_client", [&](const httplib::Request& req, httplib::Response& res) {
        int id = rand() % 900 + 100; 
        int articles = rand() % 15 + 1;
        monSupermarche.dirigerClient(Client(id, articles));
        
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_content("Client ajoute", "text/plain");
    });

    // ROUTE DYNAMIQUE : Servir une caisse spécifique
    // (\d+) capture le numéro envoyé (0, 1 ou 2)
    serveur.Get(R"(/api/servir/(\d+))", [&](const httplib::Request& req, httplib::Response& res) {
        res.set_header("Access-Control-Allow-Origin", "*");
        try {
            int index = stoi(req.matches[1]); // On convertit le texte capturé en chiffre
            monSupermarche.servirClientEnCaisse(index);
            res.set_content("OK", "text/plain");
        } catch (const exception& e) {
            // Renvoie l'erreur (ex: caisse vide) pour l'afficher dans une alerte JS
            res.set_content(string("ERREUR : ") + e.what(), "text/plain");
        }
    });

    serveur.listen("localhost", 8080);
    return 0;
}