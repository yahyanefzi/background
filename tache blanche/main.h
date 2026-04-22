#ifndef MAIN_H
#define MAIN_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define MAX_PLATEFORMES 30
#define MAX_NAME_LENGTH 15
#define MAX_SCORES 5

// ========== TYPES POUR LE JEU ==========
typedef enum {
    PLATEFORME_FIXE,
    PLATEFORME_MOBILE,
    PLATEFORME_DESTRUCTIBLE
} TypePlateforme;

typedef struct {
    int x, y;
    int largeur, hauteur;
    TypePlateforme type;
    int x_initial;
    int direction;
    int amplitude;
    int existe;
} Plateforme;

typedef struct {
    int x, y;
    int largeur, hauteur;
    int vitesse;
    SDL_Texture* texture;
} Personnage;

typedef enum {
    MODE_MONO,
    MODE_MULTI
} ModeJeu;

// ========== STRUCTURE PRINCIPALE DU JEU ==========
typedef struct {
    SDL_Window* fenetre;
    SDL_Renderer* renderer;
    SDL_Texture* background;
    SDL_Texture* texture_joueur;
    TTF_Font* police;
    
    Personnage joueur1;
    Personnage joueur2;
    
    Plateforme plateformes[MAX_PLATEFORMES];
    int nb_plateformes;
    
    Uint32 temps_depart;
    ModeJeu mode;
    int score_actuel;
} Jeu;

// ========== TYPES POUR LES SCORES ==========
typedef struct {
    char name[MAX_NAME_LENGTH + 1];
    int score;
} HighScore;

typedef struct {
    SDL_Rect rect;
    SDL_Texture* normalTexture;
    SDL_Texture* hoverTexture;
    bool hover;
    bool active;
    char name[20];
} Button;

typedef enum {
    SCREEN_NAME_INPUT,
    SCREEN_HIGHSCORES
} ScoreScreenState;

// ========== VARIABLES GLOBALES SCORES ==========
extern HighScore highscores[MAX_SCORES];
extern char playerName[MAX_NAME_LENGTH + 1];
extern int nameIndex;
extern ScoreScreenState scoreScreenState;
extern Button validateButton;
extern Button backButton;
extern Button quitButton;

// Couleurs
extern SDL_Color white;
extern SDL_Color gold;
extern SDL_Color silver;
extern SDL_Color bronze;
extern SDL_Color black;

// ========== FONCTIONS DU JEU ==========
int init_sdl(Jeu* jeu);
int charger_background(Jeu* jeu);
int charger_texture_joueur(Jeu* jeu);
int initialiser_plateformes(Jeu* jeu);
void initialiser_personnages(Jeu* jeu);
void update_plateformes(Jeu* jeu);
void dessiner_plateformes(Jeu* jeu);
void dessiner_personnage(Jeu* jeu, Personnage* p);
void deplacer_personnage(Personnage* p, int dx, int dy);
void afficher_jeu(Jeu* jeu, ModeJeu mode);
void afficher_temps(Jeu* jeu);
void afficher_guide(Jeu* jeu);
void nettoyer_jeu(Jeu* jeu);

// ========== FONCTIONS DES SCORES ==========
int init_score_system(SDL_Renderer* renderer, TTF_Font* police);
void cleanup_score_system(void);
void renderText(SDL_Renderer* renderer, TTF_Font* font, const char* text, int x, int y, SDL_Color color);
void renderButton(SDL_Renderer* renderer, Button* button);
void render_name_input_screen(SDL_Renderer* renderer, TTF_Font* font, int current_score);
void render_highscores_screen(SDL_Renderer* renderer, TTF_Font* font);
void render_background_scores(SDL_Renderer* renderer);
void handle_mouse_move_scores(int mouseX, int mouseY);
void handle_mouse_click_scores(int mouseX, int mouseY, int* score_screen_active, int current_score);
void handle_key_down_scores(SDL_Keycode key, int* score_screen_active, int* return_to_game);
void handle_text_input_scores(char character);
void update_highscores(int current_score);
void play_hover_sound(void);
void play_click_sound(void);

#endif
