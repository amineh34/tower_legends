#include "card_system.h"
#include <stdio.h>
#include "tower.h"
#include "raylib.h"
#include "raymath.h"

// Prototypes pour fonctions internes utilisées dans ce fichier
void UpdateTowerSpotSelection(CardDeck* deck);
bool TryPlaceTowerFromCard(CardDeck* deck, Player* player, Texture2D towerTexture);
void DrawTowerPlacementIndicator(CardDeck* deck);

// Positions fixes pour les tours de chaque joueur
static Vector2 player1TowerSpots[6] = {
    {150, 300}, {150, 400}, 
    {250, 300}, {250, 400},
    {350, 300}, {350, 400} 
};
static Vector2 player2TowerSpots[6] = {
    {1030, 300}, {1030, 400}, 
    {1130, 300}, {1130, 400},
    {1230, 300}, {1230, 400} 
};

// Index de la position sélectionnée pour chaque joueur
static int selectedTowerSpotIndex[2] = {0, 0}; // 0 = joueur1, 1 = joueur2

static const struct {
    const char* name;
    int cost;
    CardContentType contentType;
    const char* texturePath; // chemin adresse des textures
} cardData[CARD_COUNT] = {
    {
        .name = "Archer",
        .cost = 50,
        .contentType = CARD_CONTENT_UNIT,
        .texturePath = "assets/textures/cards/bluearcher.png"
    },
    {
        .name = "Warrior",
        .cost = 75,
        .contentType = CARD_CONTENT_UNIT,
        .texturePath = "assets/textures/cards/bluewarrior.png"
    },
    {
        .name = "Lancer",
        .cost = 60,
        .contentType = CARD_CONTENT_UNIT,
        .texturePath = "assets/textures/cards/bluelancer.png"
    },
    {
        .name = "Tour Archer",
        .cost = 100,
        .contentType = CARD_CONTENT_TOWER,
        .texturePath = "assets/V1/batiment/blue/ArcherTower.png"
    },
    {
        .name = "Tour Cannon",
        .cost = 200,
        .contentType = CARD_CONTENT_TOWER,
        .texturePath = "assets/V1/batiment/blue/CannonTower.png"
    }
};

// Initialiser le deck de cartes pour un joueur
void InitCardDeck(CardDeck* deck, Vector2 position, int playerID) {
    deck->position = position;
    deck->selectedCardIndex = -1;
    deck ->highlightedCardIndex = 0; // par defaut la premiere carte est survolée
    deck->texturesLoaded = false;
    deck->playerID = playerID;

    //largeur et espacement des cartes
    float cardWidth = 100;
    float cardHeight = 195;
    float spacing = -25;

    // Initialiser chaque carte 
    for (int i = 0; i < CARD_COUNT; i++) {
        Card* card = &deck->cards[i]; // pointeur vers la carte actuelle
        card->type = (CardType)i;
        card->contentType = cardData[i].contentType;
        card->towerType = (i == 0) ? TOWER_ARCHER : TOWER_CANNON; // assigner le type de tour si le index est 0 tours archer sinon tour cannon
        card->name = cardData[i].name;
        card->cost = cardData[i].cost;
        card->selected = false;

        // Assigner le type de tour/unité correspondant
        if (card->contentType == CARD_CONTENT_TOWER) {
            if (i == 3) card->towerType = TOWER_ARCHER;
            else if (i == 4) card->towerType = TOWER_CANNON;
        } else if (card->contentType == CARD_CONTENT_UNIT) {
            if (i == 0) {
                card->UnitClass = ARCHER;
                card->unitRole = defendre;
            } else if (i == 1) {
                card->UnitClass = WARRIOR;
                card->unitRole = attaquer;
            } else if (i == 2) {
                card->UnitClass = LANCER;
                card->unitRole = defendre;
            }
        }

        // Position de la carte avec une boucle pour les coller les unes aux autres
        float x = position.x + i * (cardWidth + spacing);
        float y = position.y;

        card-> bounds = (Rectangle){ x, y, cardWidth*0.6, cardHeight*0.6 }; // zone de la carte
        card->tint = WHITE; // Couleur par défaut
    }

    TraceLog(LOG_INFO, "Deck de cartes joueur '%d' initialisé !", playerID+1); // +1 pour afficher correctement J1 et J2
}

// Charger les textures des cartes en bouclant sur chaque carte
void LoadCardTextures(CardDeck* deck) {
    for (int i = 0; i < CARD_COUNT; i++) {
        // 1. Charger l'image de la CARTE (celle du bas, l'interface)
        // (On garde le chemin défini dans cardData)
        deck->cards[i].texture = LoadTexture(cardData[i].texturePath);

        // 2. Charger l'image de la TOUR (celle à placer sur le terrain)
        const char* assetPath = NULL;

        // Si c'est une carte de type TOUR
        if (deck->cards[i].contentType == CARD_CONTENT_TOWER) {
            
            // --- JOUEUR 1 (ROUGE) ---
            if (deck->playerID == 0) {
                // On met le chemin rouge pour les deux tours (pour tester)
                assetPath = "/Users/ismailtaaissat/projet_c/projet_c/assets/V1/batiment/ArcherTower/niv1redtowerarcher.png";
            }
            // --- JOUEUR 2 (BLEU) ---
            else {
                // On met le chemin bleu pour les deux tours
                assetPath = "/Users/ismailtaaissat/projet_c/projet_c/assets/V1/batiment/ArcherTower/niv1bluetowerarcher.png";
            }
        }

        // Chargement effectif de la texture Asset
        if (assetPath != NULL) {
            deck->cards[i].assetTexture = LoadTexture(assetPath);
            // Petit log pour vérifier que ça charge bien
            if (deck->cards[i].assetTexture.id > 0) {
                TraceLog(LOG_INFO, "Asset chargé pour J%d : %s", deck->playerID + 1, assetPath);
            } else {
                TraceLog(LOG_ERROR, "ERREUR chargement asset : %s", assetPath);
            }
        } else {
            deck->cards[i].assetTexture = (Texture2D){0}; // Texture vide pour les unités
        }
    }
    deck->texturesLoaded = true;
}


// Meme idée unload en bouclant sur chaque carte
void UnloadCardTextures(CardDeck* deck) {
    if (!deck->texturesLoaded) return;

    for (int i = 0; i < CARD_COUNT; i++) {
        // 1. Décharger l'image de la carte (UI)
        if (deck->cards[i].texture.id > 0) {   
            UnloadTexture(deck->cards[i].texture);
        }

        // 2. Décharger l'image du bâtiment (Asset) <--- C'EST ICI QU'ON AJOUTE
        if (deck->cards[i].assetTexture.id > 0) {
            UnloadTexture(deck->cards[i].assetTexture);
        }
    }
    
    deck->texturesLoaded = false;
    TraceLog(LOG_INFO, "Textures des cartes déchargées !");
}

void highlightCard(CardDeck* deck, int index) {
    if (index <0 || index >= CARD_COUNT) return;
    deck->highlightedCardIndex = index;
}

// fonction pour selectionner une carte
void SelectCard(CardDeck* deck, int index) {
    if (index < 0 || index >= CARD_COUNT) return;

    // Désélectionner la carte précédemment sélectionnée
    DeselectAllCards(deck); // ou sinon faire une boucle sur les cartes et toute mettre false

    // Sélectionner la nouvelle carte
    deck->selectedCardIndex = index;
    deck->cards[index].selected = true;
    deck->cards[index].tint = (Color){255,255,150,255}; // Couleur de sélection (jaune dorée)
    TraceLog(LOG_INFO, "Carte '%s' sélectionnée.", deck->cards[index].name);
}

void ConfirmSelection(CardDeck* deck, Player* player) {
    if (deck->selectedCardIndex < 0 && deck ->highlightedCardIndex >= CARD_COUNT) return;

    Card* card = &deck->cards[deck->highlightedCardIndex];

    //verifier si le joueur a assez d'argent
    if (player->gold < card->cost) {
        TraceLog(LOG_INFO, "J%d: Pas assez d'or pour '%s' (Besoin: %d$, Possède: %d$)", deck->playerID + 1, card->name, card->cost, player->gold);
        return;
    }

    //Si c'est une unité spawn directement au milieu
    if (card->contentType == CARD_CONTENT_UNIT) {
        // Position de spawn selon le joueur
        Vector2 spawnPos;
        if (deck->playerID == 0) {
            //TODO : faire en sorte que quand le personnage est defenseur il spawn a coté du chateau
            //sinon il spawn aux milieu de la map
            spawnPos = (Vector2){200, 400}; // spawn pres du chateau gauche
        } else {
            spawnPos = (Vector2){1080, 400}; // spawn pres du chateau droit
        }

        // Créer l'unité (vous devrez adapter selon votre système)
        // TODO: Appeler votre système de spawn d'unités
        // SpawnUnit(player, card->unitClass, card->unitRole, spawnPos);

        // Déduire l'argent
        SpendGold(player, card->cost);

        TraceLog(LOG_INFO, "J%d: Unité '%s' spawn à (%.0f, %.0f) pour %d$",
        deck->playerID + 1, card->name, spawnPos.x, spawnPos.y, card->cost);

        // Pas de sélection persistante pour les unités
        DeselectAllCards(deck);
    }
    // Si c'est une TOUR -> Sélection pour placement manuel
    else if (card->contentType == CARD_CONTENT_TOWER) {
        SelectCard(deck, deck->highlightedCardIndex);
        TraceLog(LOG_INFO, "J%d: Tour '%s' prête à être placée. Cliquez sur la map !",
        deck->playerID +1, card->name);
    }
}

void DeselectAllCards(CardDeck* deck) {
    for (int i = 0; i < CARD_COUNT; i++) {
        deck->cards[i].selected = false;
        deck->cards[i].tint = WHITE; // Couleur par défaut
    }
    deck->selectedCardIndex = -1;
    TraceLog(LOG_INFO, "Toutes les cartes ont été désélectionnées.");
}

// obtenir le type de la carte selectionnée
CardType GetSelectedCard(CardDeck* deck) {
    if (deck->selectedCardIndex < 0) return CARD_NONE;
    return deck->cards[deck->selectedCardIndex].type;
}

// obtenir le type de carte qu'on a selectionné
CardContentType GetSelectedCardContentType(CardDeck* deck) {
    if (deck->selectedCardIndex < 0) return CARD_CONTENT_TOWER;
    return deck->cards[deck->selectedCardIndex].contentType;
}

// verifier si une carte est selectionnée
bool HasCardSelected(CardDeck* deck) {
    return deck->selectedCardIndex != -1;
}

// le coté uptade

void UpdateCardDeck(CardDeck* deck, Player* player) {
    if (!player->isAlive) return;

    // --- MODE PLACEMENT (si une carte TOUR est sélectionnée) ---
    if (HasCardSelected(deck) && deck->cards[deck->selectedCardIndex].contentType == CARD_CONTENT_TOWER) {
        // Protection anti-crash : s'assurer que l'index est valide
        if (deck->selectedCardIndex < 0 || deck->selectedCardIndex >= CARD_COUNT) {
            TraceLog(LOG_ERROR, "UpdateCardDeck: selectedCardIndex invalide = %d", deck->selectedCardIndex);
            DeselectAllCards(deck);
            return;
        }

        // On ne laisse que la navigation entre les emplacements (QZSD / flèches)
        UpdateTowerSpotSelection(deck);

        // Cancel placement : J1 => S, J2 => DOWN (comme tu voulais précédemment)
        if ((deck->playerID == 0 && IsKeyPressed(KEY_S)) ||
            (deck->playerID == 1 && IsKeyPressed(KEY_DOWN))) {
            DeselectAllCards(deck);
            TraceLog(LOG_INFO, "J%d: Annulation du placement.", deck->playerID + 1);
            return;
        }

        // Confirm placement : J1 => SPACE, J2 => ENTER (tu l'avais demandé)
        if ((deck->playerID == 0 && IsKeyPressed(KEY_SPACE)) ||
            (deck->playerID == 1 && IsKeyPressed(KEY_ENTER))) {

            // Sécurité : récupérer le pointeur joueur via les getters du game
            Player* targetPlayer = (deck->playerID == 0) ? GetPlayer1() : GetPlayer2();
            if (!targetPlayer) {
                TraceLog(LOG_ERROR, "UpdateCardDeck: GetPlayer%d() returned NULL", deck->playerID + 1);
                DeselectAllCards(deck);
                return;
            }

            // Texture à passer à TryPlaceTowerFromCard
            Texture2D towerTex = deck->cards[deck->selectedCardIndex].assetTexture;
            // Tenter le placement
            bool placed = TryPlaceTowerFromCard(deck, targetPlayer, towerTex);
            if (placed) {
                TraceLog(LOG_INFO, "J%d: Tour placée avec succès.", deck->playerID + 1);
            } else {
                TraceLog(LOG_INFO, "J%d: Placement échoué (spot occupé ou pas assez d'or).", deck->playerID + 1);
            }

            return; // on reste en mode placement jusqu'à ce qu'on deselect (TryPlaceTowerFromCard fait DeselectOnSuccess)
        }

        // Tant qu'on est en mode placement on bloque tout le reste (navigation cartes)
        return;
    }

    // --- MODE NAVIGATION/SELECTION (normal) ---
    // Pour les commandes du Joueur 1
    if (deck->playerID == 0) {
        if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_A)) {
            deck->highlightedCardIndex--;
            if (deck->highlightedCardIndex < 0) deck->highlightedCardIndex = CARD_COUNT - 1;
        }
        if (IsKeyPressed(KEY_D)) {
            deck->highlightedCardIndex++;
            if (deck->highlightedCardIndex >= CARD_COUNT) deck->highlightedCardIndex = 0;
        }

        if (IsKeyPressed(KEY_SPACE)) {
            ConfirmSelection(deck, player);
        }

        if (IsKeyPressed(KEY_S)) {
            DeselectAllCards(deck);
            TraceLog(LOG_INFO, "J1 a annulé la sélection de la carte.");
        }
    }
    // Pour les commandes du Joueur 2
    else if (deck->playerID == 1) {
        if (IsKeyPressed(KEY_LEFT)) {
            deck->highlightedCardIndex--;
            if (deck->highlightedCardIndex < 0) deck->highlightedCardIndex = CARD_COUNT - 1;
        }
        if (IsKeyPressed(KEY_RIGHT)) {
            deck->highlightedCardIndex++;
            if (deck->highlightedCardIndex >= CARD_COUNT) deck->highlightedCardIndex = 0;
        }

        if (IsKeyPressed(KEY_ENTER)) {
            ConfirmSelection(deck, player);
        }

        if (IsKeyPressed(KEY_DOWN)) {
            DeselectAllCards(deck);
            TraceLog(LOG_INFO, "J2 a annulé la sélection de la carte.");
        }
    }
}

// maintenant coté du dessin

void DrawCardDeck(CardDeck* deck, Player* player) {
    for (int i = 0; i < CARD_COUNT; i++) {
        Card* card = &deck->cards[i];
        
        bool canAfford = (player->gold >= card->cost);
        bool isHighlighted = (i == deck->highlightedCardIndex);
        bool isSelected = card->selected;

        //couleur pour la bordure
        Color borderColor = BLACK;
        float thickness = 2;

        if (isSelected) {
            borderColor = GOLD;
            thickness = 5;
        } else if (isHighlighted) {
            borderColor = SKYBLUE;
            thickness = 4;
        } else if (!canAfford) {
            borderColor = RED;
        }

        // Fond de la carte
        Color bgColor = isHighlighted ? (Color) {70, 70, 70, 220} : (Color) {40, 40, 40, 200}; // si survolée la couleur est plus claire
        DrawRectangleRec(card->bounds, bgColor);

        // Texture de la carte
        if (card->texture.id > 0) {
            Rectangle source = {0, 0, (float)card->texture.width, (float)card->texture.height};
            Rectangle dest = {
                card->bounds.x - 15,
                card->bounds.y-12,
                card->bounds.width + 30,
                card->bounds.height + 180
            };
            DrawTexturePro(card->texture, source, dest, (Vector2){0, 0}, 0.0f, WHITE);
        } else { //si la texture n'est pas chargé on met un rond vert
            Vector2 center = {
                card->bounds.x + card->bounds.width / 2,
                card->bounds.y + 50
            };
            Color circleColor = (i == 0) ? GREEN : DARKGRAY;
            DrawCircleV(center, 30, circleColor);
        }

        // Bordure
        DrawRectangleLinesEx(card->bounds, thickness, borderColor);

        // Nom de la carte
        int textWidth = MeasureText(card->name, 1); // mesurer la largeur du texte
        int textX = card->bounds.x + (card->bounds.width - textWidth) / 2; // centrer le texte
        DrawText(card->name, textX, card->bounds.y + card->bounds.height - 30, 1, WHITE);

        // Coût de la carte
        const char* costText = TextFormat("%d$", card->cost);
        int costWidth = MeasureText(costText, 14); // mesurer la largeur du texte
        int costX = card->bounds.x + (card->bounds.width - costWidth) / 2; // centrer le texte
        Color costColor = canAfford ? LIME : RED;
        DrawText(costText, costX, card->bounds.y + card->bounds.height - 15, 12, costColor); 
    }

    // les commandes des joueurs
    const char* controls = (deck->playerID == 0) ?
        "J1: Q/A - Gauche/Droite | Espace - Confirmer | S - Annuler" :
        "J2: <-/-> - Gauche/Droite | Entrée - Confirmer | Bas - Annuler";

    int controlsWidth = MeasureText(controls, 14);
    float controlsX = deck->position.x + (400 - controlsWidth) / 2;

    if (HasCardSelected(deck)) {
        DrawText("Carte sélectionnée ! Cliquez pour placer", 
        controlsX, deck->position.y - 40, 14, YELLOW);
        DrawText(controls, controlsX, deck->position.y - 22, 12, LIGHTGRAY);

    // Dessiner l’indicateur de placement si c’est une carte de tour ---
    if (GetSelectedCardContentType(deck) == CARD_CONTENT_TOWER) {
        DrawTowerPlacementIndicator(deck);  // <-- ici
    }
    } else if (deck->highlightedCardIndex >= 0) {
        DrawText(controls, controlsX, deck->position.y - 25, 12, WHITE);
    }
}

//CODE POUR LE PLACEMENT DES TOURS VIA LES CARTES


void UpdateTowerSpotSelection(CardDeck* deck) {
    // Si aucune carte sélectionnée ou si ce n'est pas une tour, on sort
    if (!HasCardSelected(deck) || deck->cards[deck->selectedCardIndex].contentType != CARD_CONTENT_TOWER)
        return;
    
    int playerIdx = deck->playerID;

    // --- JOUEUR 1 ---
    if (playerIdx == 0) { 
        // Aller à gauche
        if (IsKeyPressed(KEY_Q)) {
            selectedTowerSpotIndex[playerIdx]--; 
            if (selectedTowerSpotIndex[playerIdx] < 0) {
                selectedTowerSpotIndex[playerIdx] = 5; 
            }
        }
        // Aller à droite
        if (IsKeyPressed(KEY_D)) {
            selectedTowerSpotIndex[playerIdx]++;
            if (selectedTowerSpotIndex[playerIdx] > 5) { 
                selectedTowerSpotIndex[playerIdx] = 0; 
            }
        }
    } 
    // --- JOUEUR 2 ---
    else { 
        // Aller à gauche
        if (IsKeyPressed(KEY_LEFT)) {
            selectedTowerSpotIndex[playerIdx]--;
            if (selectedTowerSpotIndex[playerIdx] < 0) {
                selectedTowerSpotIndex[playerIdx] = 5; 
            }
        }
        // Aller à droite
        if (IsKeyPressed(KEY_RIGHT)) {
            selectedTowerSpotIndex[playerIdx]++;
            if (selectedTowerSpotIndex[playerIdx] > 5) { 
                selectedTowerSpotIndex[playerIdx] = 0; 
            }
        }
    }
}

// Placement effectif d'une tour via la carte
bool TryPlaceTowerFromCard(CardDeck* deck, Player* player, Texture2D towerTexture) {
    if (!deck || !player) return false;
    if (deck->selectedCardIndex < 0 || deck->selectedCardIndex >= CARD_COUNT) return false;

    Card* card = &deck->cards[deck->selectedCardIndex];

    if (card->contentType != CARD_CONTENT_TOWER) return false;

    // Vérifier si le joueur peut acheter la tour (BuyTower fera aussi SpendGold)
    if (!CanAffordTower(player, card->towerType)) {
        TraceLog(LOG_INFO, "J%d: Pas assez d'or pour acheter %s (coût %d)", player->id + 1, card->name, card->cost);
        return false;
    }

    int playerIdx = player->id;
    Vector2* spots = (playerIdx == 0) ? player1TowerSpots : player2TowerSpots;
    int spotIdx = selectedTowerSpotIndex[playerIdx];
    if (spotIdx < 0 || spotIdx >= 6) {
        TraceLog(LOG_WARNING, "TryPlaceTowerFromCard: spotIdx invalide = %d", spotIdx);
        return false;
    }
    Vector2 placementPos = spots[spotIdx];

    // Vérifier si le spot est déjà occupé : parcourir MAX_TOWERS (sécurisé)
    for (int i = 0; i < MAX_TOWERS; i++) {
        if (player->towers[i].active) {
            float d = Vector2Distance(player->towers[i].position, placementPos);
            if (d < 40.0f) { // seuil raisonnable (40 px)
                TraceLog(LOG_INFO, "J%d: Spot déjà occupé (distance %.1f) pour '%s'", player->id + 1, d, card->name);
                return false;
            }
        }
    }

    // Acheter/placer la tour via BuyTower (il déduira l'argent)
    if (BuyTower(player, card->towerType, placementPos, towerTexture)) {
        // réussite
        DeselectAllCards(deck); // désélectionner après placement
        return true;
    } else {
        TraceLog(LOG_INFO, "J%d: BuyTower a échoué pour '%s' (peut-être limite de tours).", player->id + 1, card->name);
        return false;
    }
}


void DrawTowerPlacementIndicator(CardDeck* deck) {
    if (!HasCardSelected(deck)) return;

    Card* card = &deck->cards[deck->selectedCardIndex];
    if (card->contentType != CARD_CONTENT_TOWER) return;

    int playerIdx = deck->playerID;
    int idx = selectedTowerSpotIndex[playerIdx];

    // Sécurité pour tes 6 positions
    if (idx < 0 || idx >= 6) return;

    Vector2* spots = (playerIdx == 0) ? player1TowerSpots : player2TowerSpots;
    Vector2 pos = spots[idx];

    // Utilise l'image du BÂTIMENT (chargée selon la couleur du joueur)
    Texture2D towerSprite = card->assetTexture;

    if (towerSprite.id > 0) {
        // Centrer l'image
        Vector2 drawPos = { 
            pos.x - (towerSprite.width / 2.0f), 
            pos.y - (towerSprite.height / 2.0f) 
        };
        
        // Affiche l'image 
        DrawTextureV(towerSprite, drawPos, WHITE); 
    } else {
        DrawCircleV(pos, 20, RED); // Erreur si image non trouvée
    }
}