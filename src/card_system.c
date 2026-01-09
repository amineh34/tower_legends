#include "card_system.h"
#include <stdio.h>

#include "wave.h"

// les données des cartes ils vont être similiare à celle de towerStatsBase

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

    //largeur et espacement des tours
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
        deck->cards[i].texture = LoadTexture(cardData[i].texturePath);
        if (deck->cards[i].texture.id > 0) {
            TraceLog(LOG_INFO, "Textures de la carte '%s' chargées !", cardData[i].name);
        } else {
            TraceLog(LOG_ERROR, "Impossible de charger la texture de la carte '%s' !", cardData[i].name);
        }
    }
    deck->texturesLoaded = true;
}

// Meme idée unload en bouclant sur chaque carte
void UnloadCardTextures(CardDeck* deck) {
    if (!deck->texturesLoaded) return;

    for (int i = 0; i < CARD_COUNT; i++) {
        if (deck->cards[i].texture.id > 0) {   // verifier en cas ou si la texture est bien chargé
            UnloadTexture(deck->cards[i].texture);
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
        SpawnOneUnit(card->type, player->id,spawnPos);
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
    
    // Pour les commandes du Joueur 1
    if (deck->playerID == 0) {
        // Déplacement vers la gauche avec la touche Q ou A
        if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_A)) { // Gestion du qwerty ou azerty
            deck->highlightedCardIndex--;
            if (deck->highlightedCardIndex < 0) {
                deck->highlightedCardIndex = CARD_COUNT - 1; // boucle à la fin en revenant à la fin du deck
            }
        }
        // Déplacement vers la droite avec la touche D
        if (IsKeyPressed(KEY_D)) {
            deck->highlightedCardIndex++;
            if (deck->highlightedCardIndex >= CARD_COUNT) {
                deck->highlightedCardIndex = 0; // boucle au début
            }
        }

        // Confirmation de la sélection avec la touche espace
        if (IsKeyPressed(KEY_SPACE)) {
            ConfirmSelection(deck, player);
        }

        // S pour annuler la selection
        if (IsKeyPressed(KEY_S)) {
            DeselectAllCards(deck);
            TraceLog(LOG_INFO, "J1 a annulé la sélection de la carte.");
        }
    }

    // Pour les commandes du Joueur 2
    else if (deck->playerID == 1) {
        // Déplacement vers la gauche avec la touche flèche gauche
        if (IsKeyPressed(KEY_LEFT)) {
            deck->highlightedCardIndex--;
            if (deck->highlightedCardIndex < 0) {
                deck->highlightedCardIndex = CARD_COUNT - 1; // boucle à la fin
            }
        }
        // Déplacement vers la droite avec la touche flèche droite
        if (IsKeyPressed(KEY_RIGHT)) {
            deck->highlightedCardIndex++;
            if (deck->highlightedCardIndex >= CARD_COUNT) {
                deck->highlightedCardIndex = 0; // boucle au début
            }
        }
        // Confirmation de la sélection avec la touche entrée
        if (IsKeyPressed(KEY_ENTER)) {
            ConfirmSelection(deck, player);
        }

        // flèche du bas pour annuler la selection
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
    } else if (deck->highlightedCardIndex >= 0) {
        DrawText(controls, controlsX, deck->position.y - 25, 12, WHITE);
    }
}

// TODO : CODE POUR LE PLACEMENT DES TOURS VIA LES CARTES
// bool TryPlaceTowerFromCard(CardDeck* deck, Player* player, Vector2 position