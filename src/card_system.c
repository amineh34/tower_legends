#include "card_system.h"
#include <stdio.h>
#include <string.h>
#include "arrow.h"
#include "wave.h"
#include "tower.h"
#include "raylib.h"
#include "raymath.h"


void UpdateTowerSpotSelection(CardDeck *deck);
bool TryPlaceTowerFromCard(CardDeck *deck, Player *player, Texture2D towerTexture);
void DrawTowerPlacementIndicator(CardDeck *deck);

// Positions pré-définies où les joueurs peuvent construire (slots fixes sur la map)
static Vector2 player1TowerSpots[6] = {
    {190, 280}, {315, 280},
    {190, 380}, {315, 380},
    {190, 480}, {315, 480}
};
static Vector2 player2TowerSpots[6] = {
    {980, 280}, {1105, 280},
    {980, 380}, {1105, 380},
    {980, 480}, {1105, 480}
};

// Mémorise quel spot est actuellement visé par chaque joueur
static int selectedTowerSpotIndex[2] = {0, 0};


// Définition des données de chaque carte (Nom, Coût, Image)
static const struct {
    const char *name;
    int cost;
    CardContentType contentType;
    const char *BluetexturePath; // chemin adresse des textures
    const char *RedtexturePath;
} cardData[CARD_COUNT] = {
    {
        .name = "Archer",
        .cost = 500,
        .contentType = CARD_CONTENT_UNIT,
        .BluetexturePath = "assets/textures/cards/bluearcher.png",
        .RedtexturePath = "assets/textures/cards/redarcher.png"
    },
    {
        .name = "Warrior",
        .cost = 75,
        .contentType = CARD_CONTENT_UNIT,
        .BluetexturePath = "assets/textures/cards/bluewarrior.png",
        .RedtexturePath = "assets/textures/cards/redwarrior.png"
    },
    {
        .name = "Lancer",
        .cost = 60,
        .contentType = CARD_CONTENT_UNIT,
        .BluetexturePath = "assets/textures/cards/bluelancer.png",
        .RedtexturePath = "assets/textures/cards/redlancer.png"
    },
    {
        .name = "Tour Archer",
        .cost = 100,
        .contentType = CARD_CONTENT_TOWER,
        .BluetexturePath = "assets/textures/cards/CarteArcherTowerBlue.png",
        .RedtexturePath = "assets/textures/cards/CarteArcherTowerRed.png"
    },
    {
        .name = "Inibiteur",
        .cost = 500,
        .contentType = CARD_CONTENT_TOWER,
        .BluetexturePath = "assets/textures/cards/CarteBlueInib.png",
        .RedtexturePath = "assets/textures/cards/CarteRedInib.png"
    }
};


// Initialisation du deck d'un joueur au début de la partie
void InitCardDeck(CardDeck *deck, Vector2 position, int playerID) {
    deck->position = position;
    deck->selectedCardIndex = -1;
    deck->highlightedCardIndex = 0; // par defaut la premiere carte est survolée
    deck->texturesLoaded = false;
    deck->playerID = playerID;

    //largeur et espacement des tours
    float cardWidth = 100;
    float cardHeight = 195;
    float spacing = -25; // Chevauchement pour le style

    // Boucle pour créer les objets "Carte"
    for (int i = 0; i < CARD_COUNT; i++) {
        Card *card = &deck->cards[i]; // pointeur vers la carte actuelle
        card->type = (CardType) i;
        card->contentType = cardData[i].contentType;
        card->towerType = (i == 0) ? TOWER_ARCHER : INIBITEUR;
        // assigner le type de tour si le index est 0 tours archer sinon inibiteur
        card->name = cardData[i].name;
        card->cost = cardData[i].cost;
        card->selected = false;
        card->level = 0;

        // Assigner le type de tour/unité correspondant
        if (card->contentType == CARD_CONTENT_TOWER) {
            if (i == 3) card->towerType = TOWER_ARCHER;
            else if (i == 4) card->towerType = INIBITEUR;
        }

        // Position de la carte avec une boucle pour les coller les unes aux autres
        float x = position.x + i * (cardWidth + spacing);
        float y = position.y;

        card->bounds = (Rectangle){x, y, cardWidth * 0.6f, cardHeight * 0.6f}; // zone de la carte
        card->tint = WHITE; // Couleur par défaut
    }

    TraceLog(LOG_INFO, "Deck de cartes joueur '%d' initialisé !", playerID + 1);
}


void LoadCardTextures(CardDeck *deck) {
    for (int i = 0; i < CARD_COUNT; i++) {
        // 1. Texture de la carte (UI) - selon le joeur (Code 2)
        const char* cardTexturePath = (deck->playerID == 0) ?
            cardData[i].BluetexturePath :
            cardData[i].RedtexturePath;

        deck->cards[i].texture = LoadTexture(cardTexturePath);
        if (deck->cards[i].texture.id > 0) {
            TraceLog(LOG_INFO, "Textures de la carte '%s' chargées !", cardData[i].name);
        } else {
            TraceLog(LOG_ERROR, "Impossible de charger la texture de la carte '%s' !", cardData[i].name);
        }

        // 2. Texture du bâtiment (L'image qui sera posée sur la map)
        // On distingue J1 (Bleu) et J2 (Rouge) pour charger les bons assets
        const char *assetPath = NULL;
        if (strcmp(deck->cards[i].name, "Tour Archer") == 0) {
            if (deck->playerID == 0) {
                // J1 Blue
                assetPath = "assets/V1/batiment/ArcherTower/niv1bluetowerarcher.png";
            } else {
                // J2 red
                assetPath = "assets/V1/batiment/ArcherTower/niv1redtowerarcher.png";
            }
        }

        if (strcmp(deck->cards[i].name, "Inibiteur") == 0) {
            if (deck->playerID == 0) {
                // J1 Blue
                assetPath = "assets/V1/batiment/InibTower/BlueInib.png";
            } else {
                // J2 red
                assetPath = "assets/V1/batiment/InibTower/RedInib.png";
            }
        }

        if (assetPath != NULL) {
            deck->cards[i].assetTexture = LoadTexture(assetPath);
        } else {
            deck->cards[i].assetTexture = (Texture2D){0};
        }
    }
    deck->texturesLoaded = true;
}

void UnloadCardTextures(CardDeck *deck) {
    if (!deck->texturesLoaded) return;

    for (int i = 0; i < CARD_COUNT; i++) {
        // Décharge UI
        if (deck->cards[i].texture.id > 0) {
            UnloadTexture(deck->cards[i].texture);
        }
        // Décharge Asset Tour
        if (deck->cards[i].assetTexture.id > 0) {
            UnloadTexture(deck->cards[i].assetTexture);
        }
    }
    deck->texturesLoaded = false;
    TraceLog(LOG_INFO, "Textures des cartes déchargées !");
}

void highlightCard(CardDeck *deck, int index) {
    if (index < 0 || index >= CARD_COUNT) return;
    deck->highlightedCardIndex = index;
}

// fonction pour selectionner une carte
void SelectCard(CardDeck *deck, int index) {
    if (index < 0 || index >= CARD_COUNT) return;

    // Désélectionner la carte précédemment sélectionnée
    DeselectAllCards(deck);

    // Sélectionner la nouvelle carte
    deck->selectedCardIndex = index;
    deck->cards[index].selected = true;
    deck->cards[index].tint = (Color){255, 255, 150, 255}; // Couleur de sélection (jaune dorée)
    TraceLog(LOG_INFO, "Carte '%s' sélectionnée.", deck->cards[index].name);
}


// Le gros morceau : quand le joueur valide son achat
void ConfirmSelection(CardDeck *deck, Player *player) {
    if (deck->selectedCardIndex < 0 && deck->highlightedCardIndex >= CARD_COUNT) return;

    // Si pas de sélection explicite, on prend celle survolée
    int targetIndex = (deck->selectedCardIndex != -1) ? deck->selectedCardIndex : deck->highlightedCardIndex;
    Card *card = &deck->cards[targetIndex];

    // On check d'abord le porte-monnaie via player.c
    if (player->gold < card->cost) {
        TraceLog(LOG_INFO, "J%d: Pas assez d'or pour '%s' (Besoin: %d$, Possède: %d$)", deck->playerID + 1, card->name,
                 card->cost, player->gold);
        return;
    }

    // Cas 1 : C'est une UNITÉ (Soldat, Archer...)
    if (card->contentType == CARD_CONTENT_UNIT) {
        if (card->level >= 10) {
            TraceLog(LOG_INFO, "J%d: Niveau max atteint pour les archers !", deck->playerID + 1);
            return; // On empêche l'achat
        }

        // le cout d'achat augemante de 500 à chaque fois
        int currentCost = card->cost + (card->level * 500);

        if (player->gold >= currentCost) {
            SpendGold(player, currentCost); // On paye

            // Augmenter le niveau
            card->level++;
            if (card->type == CARD_ARCHER) {
                IncreaseArrowDamage(deck->playerID, 25);
            }else {
                IncreaseUnitHp(deck->playerID,card->type-1,50);
            }

        } else {
            TraceLog(LOG_INFO, "Pas assez d'or pour améliorer l'archer (Coût: %d)", currentCost);
        }
        DeselectAllCards(deck);
        return;
    }

    SelectCard(deck, targetIndex);
    TraceLog(LOG_INFO, "J%d: Tour '%s' prête à être placée. Choisissez un emplacement !",
             deck->playerID + 1, card->name);
}

void DeselectAllCards(CardDeck *deck) {
    for (int i = 0; i < CARD_COUNT; i++) {
        deck->cards[i].selected = false;
        deck->cards[i].tint = WHITE; // Couleur par défaut
    }
    deck->selectedCardIndex = -1;
    TraceLog(LOG_INFO, "Toutes les cartes ont été désélectionnées.");
}

// Getters
CardType GetSelectedCard(CardDeck *deck) {
    if (deck->selectedCardIndex < 0) return CARD_NONE;
    return deck->cards[deck->selectedCardIndex].type;
}

CardContentType GetSelectedCardContentType(CardDeck *deck) {
    if (deck->selectedCardIndex < 0) return CARD_CONTENT_TOWER;
    return deck->cards[deck->selectedCardIndex].contentType;
}

bool HasCardSelected(CardDeck *deck) {
    return deck->selectedCardIndex != -1;
}


// Mise à jour de la logique du deck (navigation clavier)
void UpdateCardDeck(CardDeck *deck, Player *player) {
    if (!player->isAlive) return;

    // --- A. MODE PLACEMENT (Une tour est sélectionnée) ---
    if (HasCardSelected(deck) && deck->cards[deck->selectedCardIndex].contentType == CARD_CONTENT_TOWER) {
        // Protection index
        if (deck->selectedCardIndex < 0 || deck->selectedCardIndex >= CARD_COUNT) {
            DeselectAllCards(deck);
            return;
        }

        UpdateTowerSpotSelection(deck);

        // Annulation (J1: S, J2: BAS)
        if ((deck->playerID == 0 && IsKeyPressed(KEY_S)) ||
            (deck->playerID == 1 && IsKeyPressed(KEY_DOWN))) {
            DeselectAllCards(deck);
            TraceLog(LOG_INFO, "J%d: Annulation du placement.", deck->playerID + 1);
            return;
        }

        // Confirmation Placement (J1: ESPACE, J2: ENTRÉE)
        if ((deck->playerID == 0 && IsKeyPressed(KEY_SPACE)) ||
            (deck->playerID == 1 && IsKeyPressed(KEY_ENTER))) {
            Player *targetPlayer = player;
            if (targetPlayer) {
                Texture2D towerTex = deck->cards[deck->selectedCardIndex].assetTexture;
                // On essaie de poser la tour
                bool placed = TryPlaceTowerFromCard(deck, targetPlayer, towerTex);
                if (placed) TraceLog(LOG_INFO, "Tour placée !");
            }
            return;
        }
        return; // On bloque la navigation normale pendant le placement
    }

    // --- B. MODE NAVIGATION (On choisit une carte) ---

    // Pour les commandes du Joueur 1 (Q/D/Espace)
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
        }
    }
    // Pour les commandes du Joueur 2 (Flèches/Entrée)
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
        }
    }
}

// --- DESSIN ---

void DrawCardDeck(CardDeck *deck, Player *player) {
    for (int i = 0; i < CARD_COUNT; i++) {
        Card *card = &deck->cards[i];

        bool canAfford = (player->gold >= card->cost);
        bool isHighlighted = (i == deck->highlightedCardIndex);
        bool isSelected = card->selected;

        //couleur pour la bordure
        Color borderColor = BLACK;
        float thickness = 2;

        // Gestion des bordures pour montrer la sélection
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
        Color bgColor = isHighlighted ? (Color){70, 70, 70, 220} : (Color){40, 40, 40, 200};
        DrawRectangleRec(card->bounds, bgColor);

        // Texture de la carte
        if (card->texture.id > 0) {
            Rectangle source = {0, 0, (float) card->texture.width, (float) card->texture.height};
            // Petit ajustement de position pour centrer l'image
            Rectangle dest = {
                card->bounds.x - 15,
                card->bounds.y - 12,
                card->bounds.width + 30,
                card->bounds.height + 180
            };
            DrawTexturePro(card->texture, source, dest, (Vector2){0, 0}, 0.0f, WHITE);
        } else {
            // Fallback si pas d'image
            Vector2 center = {
                card->bounds.x + card->bounds.width / 2,
                card->bounds.y + 50
            };
            Color circleColor = (i == 0) ? GREEN : DARKGRAY;
            DrawCircleV(center, 30, circleColor);
        }

        // Bordure finale
        DrawRectangleLinesEx(card->bounds, thickness, borderColor);
        
        // Affichage des barres de niveau pour l'Archer
        if (card->contentType == CARD_CONTENT_UNIT) {
            int maxLevel = 10;
            float barWidth = (card->bounds.width - 10) / maxLevel;
            float barHeight = 10;
            float startX = card->bounds.x + 5;
            float startY = card->bounds.y - 15;

            for (int j = 0; j < maxLevel; j++) {
                Rectangle barRec = {startX + j * barWidth, startY, barWidth - 2, barHeight};
                Color barColor = (j < card->level) ? GREEN : DARKGRAY;

                if (card->level >= 10) barColor = GOLD;

                DrawRectangleRec(barRec, barColor);
                DrawRectangleLinesEx(barRec, 1, BLACK);
            }
        }

        // Nom de la carte
        int textWidth = MeasureText(card->name, 1);
        int textX = card->bounds.x + (card->bounds.width - textWidth) / 2;
        DrawText(card->name, textX, card->bounds.y + card->bounds.height - 30, 1, WHITE);

        // Affichage du prix
        int displayCost = card->cost;
        const char *costText;

        if(card->contentType == CARD_CONTENT_UNIT)  {
            if (card->level >= 10) {
                costText = "MAX";
            } else {
                // Prix augmenté de 500 par niveau
                displayCost = card->cost + (card->level * 500);
                costText = TextFormat("%d$", displayCost);
            }
        } else {
            costText = TextFormat("%d$", card->cost);
        }

        // Vérification si on a assez d'or (couleur verte ou rouge du prix)
        bool canAffordDynamic = (player->gold >= displayCost) && (card->level < 10 || card->type != CARD_ARCHER);

        int costWidth = MeasureText(costText, 14);
        int costX = card->bounds.x + (card->bounds.width - costWidth) / 2;
        Color costColor = canAffordDynamic ? LIME : RED;

        if (card->type == CARD_ARCHER && card->level >= 10) costColor = GOLD;

        DrawText(costText, costX, card->bounds.y + card->bounds.height - 15, 12, costColor);
    }

    // Affiche les instructions clavier
    const char *controls = (deck->playerID == 0)
                               ? "J1: Q/A - Gauche/Droite | Espace - Confirmer | S - Annuler"
                               : "J2: <-/-> - Gauche/Droite | Entrée - Confirmer | Bas - Annuler";

    int controlsWidth = MeasureText(controls, 14);
    float controlsX = deck->position.x + (400 - controlsWidth) / 2;

    if (HasCardSelected(deck)) {
        DrawText("Carte sélectionnée ! Choisissez l'emplacement",
                 controlsX, deck->position.y - 40, 14, YELLOW);
        DrawText(controls, controlsX, deck->position.y - 22, 12, LIGHTGRAY);

        // --- AJOUT : Indicateur de placement (le fantôme de la tour) ---
        if (GetSelectedCardContentType(deck) == CARD_CONTENT_TOWER) {
            DrawTowerPlacementIndicator(deck);
        }
    } else if (deck->highlightedCardIndex >= 0) {
        DrawText(controls, controlsX, deck->position.y - 25, 12, WHITE);
    }
}

// --- LOGIQUE PLACEMENT ---

void UpdateTowerSpotSelection(CardDeck *deck) {
    if (!HasCardSelected(deck) || deck->cards[deck->selectedCardIndex].contentType != CARD_CONTENT_TOWER)
        return;

    int playerIdx = deck->playerID;

    // --- JOUEUR 1 ---
    if (playerIdx == 0) {
        if (IsKeyPressed(KEY_Q)) {
            selectedTowerSpotIndex[playerIdx]--;
            if (selectedTowerSpotIndex[playerIdx] < 0) selectedTowerSpotIndex[playerIdx] = 5;
        }
        if (IsKeyPressed(KEY_D)) {
            selectedTowerSpotIndex[playerIdx]++;
            if (selectedTowerSpotIndex[playerIdx] > 5) selectedTowerSpotIndex[playerIdx] = 0;
        }
    }
    // --- JOUEUR 2 ---
    else {
        if (IsKeyPressed(KEY_LEFT)) {
            selectedTowerSpotIndex[playerIdx]--;
            if (selectedTowerSpotIndex[playerIdx] < 0) selectedTowerSpotIndex[playerIdx] = 5;
        }
        if (IsKeyPressed(KEY_RIGHT)) {
            selectedTowerSpotIndex[playerIdx]++;
            if (selectedTowerSpotIndex[playerIdx] > 5) selectedTowerSpotIndex[playerIdx] = 0;
        }
    }
}

// Essaie de valider la position de la tour
bool TryPlaceTowerFromCard(CardDeck *deck, Player *player, Texture2D towerTexture) {
    if (!deck || !player) return false;
    if (deck->selectedCardIndex < 0 || deck->selectedCardIndex >= CARD_COUNT) return false;

    Card *card = &deck->cards[deck->selectedCardIndex];
    if (card->contentType != CARD_CONTENT_TOWER) return false;

    // Re-vérification de l'or
    if (!CanAffordTower(player, card->towerType)) {
        TraceLog(LOG_INFO, "J%d: Pas assez d'or pour acheter %s", player->id + 1, card->name);
        return false;
    }

    int playerIdx = player->id;
    Vector2 *spots = (playerIdx == 0) ? player1TowerSpots : player2TowerSpots;
    int spotIdx = selectedTowerSpotIndex[playerIdx];
    if (spotIdx < 0 || spotIdx >= 6) return false;

    Vector2 placementPos = spots[spotIdx];

    // Vérifier collision : y'a t-il déjà une tour ici ?
    for (int i = 0; i < MAX_TOWERS; i++) {
        if (player->towers[i].active) {
            float d = Vector2Distance(player->towers[i].position, placementPos);
            if (d < 40.0f) {
                TraceLog(LOG_INFO, "Spot occupé !");
                return false;
            }
        }
    }

    // Tout est bon, on appelle BuyTower dans player.c
    if (BuyTower(player, card->towerType, placementPos, towerTexture)) {
        DeselectAllCards(deck);
        return true;
    }
    return false;
}


// Dessine le "fantôme" de la tour pendant qu'on choisit où la mettre
void DrawTowerPlacementIndicator(CardDeck *deck) {
    // 1. Vérifications de base
    if (!HasCardSelected(deck)) return;

    Card *card = &deck->cards[deck->selectedCardIndex];
    if (card->contentType != CARD_CONTENT_TOWER) return;

    int playerIdx = deck->playerID;
    int idx = selectedTowerSpotIndex[playerIdx];

    if (idx < 0 || idx >= 6) return;

    // 2. Récupération de la position
    Vector2 *spots = (playerIdx == 0) ? player1TowerSpots : player2TowerSpots;
    Vector2 pos = spots[idx];

    // 3. CRÉATION D'UNE "FAUSSE" TOUR TEMPORAIRE
    // On crée une structure Tower vide juste pour la passer à la fonction de dessin
    Tower previewTower = {0};

    // On remplit les infos vitales pour DrawTower
    previewTower.active = true; // Important, sinon DrawTower ne dessine rien !
    previewTower.type = card->towerType; // Pour savoir si c'est Roi ou Autre
    previewTower.position = pos; // La position du curseur
    previewTower.texture = card->assetTexture; // L'image chargée dans la carte

    // 4. APPEL DE LA FONCTION DE TOWER.C
    // On utilise une couleur un peu transparente (Fade) pour montrer que c'est un "fantôme"
    DrawTower(&previewTower, Fade(WHITE, 0.7f));

    // 5. Indicateur de sélection au sol (le cercle vert)
    DrawCircleLines(pos.x, pos.y, 25, GREEN);
}