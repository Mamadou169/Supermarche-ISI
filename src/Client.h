#ifndef CLIENT_H
#define CLIENT_H

#include <string> // NOUVEAU : Permet d'utiliser du texte avancé

class Client {
private:
    int id;
    int nombreArticles;

public:
    Client(int idClient, int nbArticles) {
        id = idClient;
        nombreArticles = nbArticles;
    }

    int getId() const { return id; }
    int getNombreArticles() const { return nombreArticles; }

    // NOUVEAU : La méthode pour générer une phrase de description propre
    std::string toString() const {
        return "Client " + std::to_string(id) + " (" + std::to_string(nombreArticles) + " articles)";
    }
};

#endif