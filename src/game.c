#include <raylib.h>
#include <stdio.h>
#include "game.h"
#include "wave.h"
#include "player.h"
#include "tower.h"
#include "menu.h"
#include "gameover.h"
#include "start.h"
#include "card_system.h"

static bool gameInitialized = false;
static Music gameMusic; // musique du jeu
static bool musicLoaded = false;

// Section des creations des variables textures
static Texture2D mapTexture; // texture de la map
static bool mapLoaded = false;

static Texture2D iconTexture; // icone du joueur
static bool iconLoaded = false;

static Texture2D iconJ1Texture; // icone joueur 1 (Roi)
static bool iconJ1Loaded = false;

static Texture2D iconJ2Texture; // icone joueur 2 (Roi)
static bool iconJ2Loaded = false;
//textures pour les tours
static Texture2D towerKingTextureP1;
static Texture2D towerKingTextureP2;
static bool towerKingTextureLoaded = false;

// creation des variables des joueurs
static Player player1;
static Player player2;
static bool playersInitialized = false;

// Decks de cartes pour chaque joueur
static CardDeck deckP1;
static CardDeck deckP2;
static Texture2D towerArcherTexture;
static Texture2D towerCannonTexture;
static Texture2D WarriorTexture;
static Texture2D LancerTexture;
static Texture2D ArcherTexture;

static Texture2D coinTexture;
static bool coinLoaded = false;

static Texture2D heartTexture;
static bool heartLoaded = false;

#define MAX_UNITS 50
static Unit units[MAX_UNITS];
static int unitCount=0;


void InitGame(void) {
    gameInitialized = true;
    playersInitialized = false;
    mapTexture = LoadTexture("assets/map/mapv2.png");
    mapLoaded = (mapTexture.id > 0);
    gameMusic = LoadMusicStream("assets/sounds/game.mp3"); // musique du jeu chargée
    if (gameMusic.frameCount > 0) {
        PlayMusicStream(gameMusic);
        SetMusicVolume(gameMusic, sliderMusicVol); // utiliser la variable du header menu.h
        musicLoaded = true;
        TraceLog(LOG_INFO, "Musique du jeu chargée !");
    } else {
        TraceLog(LOG_ERROR, "Impossible de chargée la musique du jeu !");
    }
    if (mapLoaded) {
        TraceLog(LOG_INFO, "Map chargee !");
        InitWave(); // only once

        //charger les textures des tours + verifier le chargement
        towerKingTextureP1 = LoadTexture("assets/V1/batiment/blue/Tower.png");
        towerKingTextureP2 = LoadTexture("assets/V1/batiment/red/Tower.png");
        towerKingTextureLoaded = (towerKingTextureP1.id > 0 && towerKingTextureP2.id > 0);
        if (towerKingTextureLoaded) {
            TraceLog(LOG_INFO, "Texture tour du ROI chargee !");
        } else {
            TraceLog(LOG_ERROR, "Impossible de charger la texture de la tour du ROI !");
        }

        if(!playersInitialized){
            player1 = InitPlayer(PLAYER_1);
            player2 = InitPlayer(PLAYER_2);
            playersInitialized = true;

            // placer les tours du ROI pour chaque joueur au début de la partie
            //On positionne les tours de Roi et les joueurs les achetes
            Vector2 kingPositionP1 = {60, 350};
            BuyTower(&player1, TOWER_KING, kingPositionP1, towerKingTextureP1);

            Vector2 kingPositionP2 = {1220, 350};
            BuyTower(&player2, TOWER_KING, kingPositionP2, towerKingTextureP2);

            //Enemy_SetPlayer(&player1);

            TraceLog(LOG_INFO,"Joueurs initialises avec systeme d'economie et chateaux!");
        }

        // On initialise les decks de cartes pour chaque joueur et leur textures associées
        towerArcherTexture = LoadTexture("assets/V1/batiment/blue/ArcherTower.png");
        towerCannonTexture = LoadTexture("assets/V1/batiment/blue/CannonTower.png");
        WarriorTexture = LoadTexture("assets/textures/cards/bluewarrior.png");
        LancerTexture = LoadTexture("assets/textures/cards/bluelancer.png");
        ArcherTexture = LoadTexture("assets/textures/cards/bluearcher.png");
        InitCardDeck(&deckP1, (Vector2){20, 680}, 0); // position en bas à gauche
        LoadCardTextures(&deckP1);
        InitCardDeck(&deckP2, (Vector2){900, 680}, 1); // position en bas à droite
        LoadCardTextures(&deckP2);

    }
    else {
        TraceLog(LOG_ERROR, "Impossible de charger la map !");
    }
    // image coin
    coinTexture = LoadTexture("assets/textures/coin.png");
    coinLoaded = (coinTexture.id > 0);
    if (coinLoaded) {
        TraceLog(LOG_INFO, "Coin chargee !");
    } else {
        TraceLog(LOG_ERROR, "Impossible de charger le coin !");
    }
    // image heart
    heartTexture = LoadTexture("assets/textures/Health.png");
    heartLoaded = (heartTexture.id > 0);
    if (heartLoaded) {
        TraceLog(LOG_INFO, "Heart chargee !");
    } else {
        TraceLog(LOG_ERROR, "Impossible de charger le Heart !");
    }
    // icon des joueurs
    iconTexture = LoadTexture("assets/textures/icon.png");
    iconLoaded = (iconTexture.id > 0);
    if (iconLoaded) {
        TraceLog(LOG_INFO, "Icone chargee !");
    } else {
        TraceLog(LOG_ERROR, "Impossible de charger l'icone !");
    }
    // Image icone joueur 1
    iconJ1Texture = LoadTexture("assets/textures/iconJ1.png");
    iconJ1Loaded = (iconJ1Texture.id > 0);
    if (iconJ1Loaded) {
        TraceLog(LOG_INFO, "Icone joueur 1 chargee !");
    } else {
        TraceLog(LOG_ERROR, "Impossible de charger l'icone joueur 1 !");
    }

    // Image icone joueur 2
    iconJ2Texture = LoadTexture("assets/textures/iconJ2.png");
    iconJ2Loaded = (iconJ2Texture.id > 0);
    if (iconJ2Loaded) {
        TraceLog(LOG_INFO, "Icone joueur 2 chargee !");
    } else {
        TraceLog(LOG_ERROR, "Impossible de charger l'icone joueur 2 !");
    }
    for (int i = 0; i < MAX_UNITS; i++) {
        units[i].active = false;
    }
    unitCount = 0;
}
void SpawnUnit(Player* player, UnitClass unitClass, UnitRole role, Vector2 position) {
    if (unitClass == ARCHER || unitClass == WARRIOR) {
        return;
    }
    if (unitCount >= MAX_UNITS) {
        TraceLog(LOG_WARNING, "Limite d'unités atteinte!");
        return;
    }

    // Initialiser avec une texture vide par défaut
    Texture2D unitTexture = { 0 };

    // Charger la texture selon la classe
    if (unitClass == LANCER) {
        unitTexture = (player->id == PLAYER_1) ?
            LoadTexture("assets/V1/unite/blue/lancer/Lancer_Run.png") :
            LoadTexture("assets/V1/unite/red/lancer/Lancer_Run.png");
    } else if (unitClass == ARCHER) {
         unitTexture = (player->id == PLAYER_1) ?
            LoadTexture("assets/V1/unite/blue/Archer/Archer_Run.png") :
            LoadTexture("assets/V1/unite/red/Archer/Archer_Run.png");
    } else if (unitClass == WARRIOR) {
        // Ajoutez vos chemins ici
    }

    // Trouver un slot libre
    for (int i = 0; i < MAX_UNITS; i++) {
        if (!units[i].active) {
            units[i] = CreateUnit(unitClass, role, position, player->id, unitTexture);
            // On ne compte que les unités actives
            unitCount++;
            TraceLog(LOG_INFO, "Unité créée à l'index %d", i);
            return;
        }
    }
}

void UpdateGame(void) {
    // ... other game logic ...
    Wave_Update();

    if (musicLoaded){
        SetMusicVolume(gameMusic, sliderMusicVol);
        // On met à jour le stream musical
        UpdateMusicStream(gameMusic);
    }

    if(playersInitialized){
        float deltaTime = GetFrameTime();
        UpdatePlayerTowers(&player1, deltaTime);
        UpdatePlayerTowers(&player2, deltaTime);
        CheckDestroyedTowers(&player1);
        CheckDestroyedTowers(&player2);
        UpdateCardDeck(&deckP1, &player1);
        UpdateCardDeck(&deckP2, &player2);

        // Vérifier les conditions de victoire
        if (!player1.isAlive) {
            TraceLog(LOG_INFO, "JOUEUR 2 GAGNE !");
            // TODO: Afficher écran de victoire
        }
        if (!player2.isAlive) {
            TraceLog(LOG_INFO, "JOUEUR 1 GAGNE !");
            // TODO: Afficher écran de victoire
        }
    }
    // On récupère les deux joueurs
    Player* p1 = GetPlayer1();
    Player* p2 = GetPlayer2();
    //si l'un perds la partie se términe
    if (!p1->isAlive  || !p2->isAlive){
        InitGameOver();
        extern GameState gameState;
        printf("HEYHEYEHYEHEYHEYEHYEHYE");
        gameState = STATE_GAME_OVER;
        return;
    }
    float deltaTime = GetFrameTime();
    for (int i = 0; i < MAX_UNITS; i++) {
        if (units[i].active) {
            UpdateUnit(&units[i], deltaTime);
        }
    }

}

void DrawGame(void) {
    if (mapLoaded) {
        DrawTexture(mapTexture, 0, 0, WHITE);
        if(playersInitialized){
            // Dessiner les tours des joueurs
            DrawPlayerTowers(&player1);
            DrawPlayerTowers(&player2);
            for (int i = 0; i < MAX_UNITS; i++) {
            if (units[i].active) {
            DrawUnit(&units[i]);
            DrawUnitHealthBar(&units[i]);
        }
    }

            // Dessiner les HUD des joueurs
            DrawPlayerHUD(&player1, (Vector2){100, 30});
            DrawPlayerHUD(&player2, (Vector2){1050, 30});
            // Dessiner le deck
            DrawCardDeck(&deckP1, &player1);
            DrawCardDeck(&deckP2, &player2);
        }
    } else {
        ClearBackground(RED); // fond rouge si map non chargée
        DrawText("ERREUR: map non chargee !", 100, 100, 30, BLACK);
    }
    if (coinLoaded) {
        DrawTexturePro(
            coinTexture,
            (Rectangle){0, 0, coinTexture.width, coinTexture.height},
            (Rectangle){1045, 55, coinTexture.width * 2, coinTexture.height * 2},
            (Vector2){0, 0},
            0.0f,
            WHITE
        );
        DrawTexturePro(
            coinTexture,
            (Rectangle){0, 0, coinTexture.width, coinTexture.height},
            (Rectangle){95, 55, coinTexture.width * 2, coinTexture.height * 2},
            (Vector2){0, 0},
            0.0f,
            WHITE
        );
    }

    if (heartLoaded) {
        DrawTexturePro(
            heartTexture,
            (Rectangle){0, 0, heartTexture.width, heartTexture.height},
            (Rectangle){1040, 15, heartTexture.width * 1.5, heartTexture.height * 1.5},
            (Vector2){0, 0},
            0.0f,
            WHITE
        );
        DrawTexturePro(
            heartTexture,
            (Rectangle){0, 0, heartTexture.width, heartTexture.height},
            (Rectangle){90, 15, heartTexture.width * 1.5, heartTexture.height * 1.5},
            (Vector2){0, 0},
            0.0f,
            WHITE
        );
    }

    if (iconLoaded) {
        DrawTexturePro(
            iconTexture,
            (Rectangle){0, 0, iconTexture.width, iconTexture.height},
            (Rectangle){-100, -35, iconTexture.width * 1.2, iconTexture.height * 1.2},
            (Vector2){0, 0},
            0.0f,
            WHITE
        );
        DrawTexturePro(
            iconTexture,
            (Rectangle){0, 0, iconTexture.width, iconTexture.height},
            (Rectangle){1070, -35, iconTexture.width * 1.2, iconTexture.height * 1.2},
            (Vector2){0, 0},
            0.0f,
            WHITE
        );
    }
    if (iconJ1Loaded) {
        DrawTexturePro(
            iconJ1Texture,
            (Rectangle){500, 500, iconJ1Texture.width, iconJ1Texture.height},
            (Rectangle){3, 20, iconJ1Texture.width * 0.2, iconJ1Texture.height * 0.2 }, // redimensionner de 20%
            (Vector2){0, 0},
            0.0f,
            WHITE
        );
    }
    if (iconJ2Loaded) {
        DrawTexturePro(
            iconJ2Texture,
            (Rectangle){0, 0, -iconJ2Texture.width, iconJ2Texture.height},
            (Rectangle){1170, 20, iconJ2Texture.width * 0.2, iconJ2Texture.height * 0.2 }, // redimensionner de 20%
            (Vector2){0, 0},
            0.0f,
            WHITE
        );
    }
}

void CleanupGame(void) {
     if (mapLoaded) {
        UnloadTexture(mapTexture);
        mapLoaded = false;
    }
    if (coinLoaded) {
        UnloadTexture(coinTexture);
        coinLoaded = false;
    }
    if (heartLoaded) {
        UnloadTexture(heartTexture);
        heartLoaded = false;
    }
    if (iconLoaded) {
        UnloadTexture(iconTexture);
        iconLoaded = false;
    }
    if (iconJ1Loaded) {
        UnloadTexture(iconJ1Texture);
        iconJ1Loaded = false;
    }
    if (iconJ2Loaded) {
        UnloadTexture(iconJ2Texture);
        iconJ2Loaded = false;
    }
    UnloadCardTextures(&deckP1);
    UnloadCardTextures(&deckP2);

    if (towerArcherTexture.id >0) UnloadTexture(towerArcherTexture);
    if (towerCannonTexture.id > 0) UnloadTexture(towerCannonTexture);
    if (WarriorTexture.id > 0) UnloadTexture(WarriorTexture) ;
    if (LancerTexture.id > 0) UnloadTexture(LancerTexture) ;
    if (ArcherTexture.id > 0) UnloadTexture (ArcherTexture);
    // Libère toutes les ressources du jeu
    TraceLog(LOG_INFO, "Game cleaned up !");
}

Player* GetPlayer1(void){
    return &player1;
}

Player* GetPlayer2(void){
    return &player2;
}