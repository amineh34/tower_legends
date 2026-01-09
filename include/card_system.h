#ifndef CARD_SYSTEM_H
#define CARD_SYSTEM_H

#include "raylib.h"
#include "tower.h"
#include "unit.h"
#include "player.h"
#include <stdbool.h>

#define MAX_CARDS 10 // nombre de type de cartes disponibles

//les differents type de carte
typedef enum {
    CARD_CONTENT_TOWER, // le type tour qui sera placé manuellement
    CARD_CONTENT_UNIT // Unité qui spawn automatiquement
} CardContentType;


// Les differentes cartes
typedef enum {
    CARD_NONE = -1,
    CARD_ARCHER,
    CARD_WARRIOR,
    CARD_LANCER,
    CARD_TOUR_ARCHER,
    CARD_TOUR_CANNON,
    CARD_COUNT // nombre de carte achetable
} CardType;

// Etat d'une carte
typedef struct {
    CardType type; // qu'elle est la carte
    CardContentType contentType; //type de la carte
    TowerType towerType; // type de tour si c'est une carte de tour
    UnitClass UnitClass; // pour les units la classe
    UnitRole unitRole; // pour les units leurs role attaque ou defense
    const char* name; // nom de la carte
    int cost; // cout en or de la carte
    bool selected; // si la carte est selectionnée
    Rectangle bounds; // zone cliquable de la carte
    Texture2D texture; // texture de la carte
    Texture2D assetTexture; //image de la tour sur la mappe
    Color tint; // couleur de la carte
} Card;

// Gestionnaire de cartes pour un joueur en gros le deck de cartes
typedef struct {
    Card cards[CARD_COUNT]; // tableau des cartes
    int selectedCardIndex; // index de la carte selectionnée
    int highlightedCardIndex; // index de la carte survolée
    Vector2 position; // position de départ pour dessiner les cartes
    bool texturesLoaded; // si les textures sont chargées
    int playerID; // ID du joueur propriétaire du deck 0 si c'est J1 et 1 si J2
} CardDeck;

// Initialiser le deck de cartes pour un joueur
void InitCardDeck(CardDeck* deck, Vector2 position, int playerID);
void LoadCardTextures(CardDeck* deck);
void UnloadCardTextures(CardDeck* deck);

// Mettre à jour le deck de cartes (gestion des sélections)
void UpdateCardDeck(CardDeck* deck, Player* player);
void DrawCardDeck(CardDeck* deck, Player* player);

// les fonction de selection des cartes
void SelectCard(CardDeck* deck, int index);
void DeselectAllCards(CardDeck* deck);
void HighlightCard(CardDeck* deck, int index);
void ConfirmSelection(CardDeck* deck, Player* player); // confirmer la selection de la carte
CardType GetSelectedCard(CardDeck* deck);
bool HasCardSelected(CardDeck* deck);
CardContentType GetSelectedCardContentType(CardDeck* deck);


// Placement de tours et units via les cartes
//bool TryPlaceTowerFromCard(CardDeck* deck, Player* player, Vector2 position, Texture2D towerTexture);
//bool TrySpawnUnitFromCard(CardDeck* deck, Player* player, Texture2D unitTexture); 

#endif // CARD_SYSTEM_H
