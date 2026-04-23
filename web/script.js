// Fonction principale pour mettre à jour l'écran
async function rafraichirEtat() {
    try {
        const response = await fetch('http://localhost:8080/api/etat');
        const data = await response.json();

        const container = document.getElementById('caisses-list');
        container.innerHTML = ''; // On vide avant de recréer

        data.caisses.forEach((caisse, index) => {
            const isExpress = (index === 0);
            const hasClients = caisse.nombreClients > 0;
            
            // Création de la colonne Bootstrap (1/3 de la largeur)
            const col = document.createElement('div');
            col.className = 'col-md-4'; 
            
            col.innerHTML = `
                <div class="card caisse-card h-100 p-3">
                    <div class="d-flex align-items-center border-bottom pb-2 mb-3">
                        <span class="status-dot ${isExpress ? 'dot-express' : 'dot-standard'}"></span>
                        <span class="fw-bold text-secondary small">${isExpress ? 'CAISSE EXPRESS' : 'CAISSE STANDARD'}</span>
                        <span class="ms-auto text-muted small">#${caisse.id}</span>
                    </div>
                    
                    <div class="text-center mb-4 mt-2">
                        <h1 class="display-4 fw-bold mb-0 text-dark">${caisse.nombreClients}</h1>
                        <span class="text-muted small">Clients en attente</span>
                    </div>
                    
                    <div class="d-flex justify-content-between align-items-center bg-light rounded p-2 mb-3">
                        <span class="text-muted small"><i class="far fa-clock me-1"></i> Attente estimée</span>
                        <span class="fw-bold">${caisse.tempsAttente}s</span>
                    </div>
                    
                    <button class="btn ${hasClients ? 'btn-primary' : 'btn-light disabled'} w-100 btn-action fw-bold" 
                            onclick="servir(${index})">
                        Servir le client
                    </button>
                </div>
            `;
            container.appendChild(col);
        });

        document.getElementById('total-servis').innerText = data.totalClientsServis + " clients servis";
    } catch (error) {
        console.error("Impossible de contacter le serveur C++.");
    }
}

// Fonction pour ajouter un client
async function ajouterClient() {
    await fetch('http://localhost:8080/api/ajouter_client');
    rafraichirEtat();
}

// Fonction pour servir une caisse
async function servir(index) {
    const response = await fetch(`http://localhost:8080/api/servir/${index}`);
    const resText = await response.text();
    
    if(resText.includes("ERREUR")) {
        alert(resText);
    }
    
    rafraichirEtat();
}

// Lancement automatique au démarrage et toutes les 2 secondes
rafraichirEtat();
setInterval(rafraichirEtat, 2000);