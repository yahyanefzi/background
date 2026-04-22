#include "main.h"

int init_sdl(Jeu* jeu) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return 0;
    if (TTF_Init() < 0) return 0;
    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) return 0;
    
    jeu->fenetre = SDL_CreateWindow("Jeu Platformer",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if (!jeu->fenetre) return 0;
    
    jeu->renderer = SDL_CreateRenderer(jeu->fenetre, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!jeu->renderer) return 0;
    
    jeu->police = TTF_OpenFont("arial.ttf", 14);
    if (!jeu->police) printf("Police non trouvee\n");
    
    return 1;
}

int charger_background(Jeu* jeu) {
    SDL_Surface* surface = IMG_Load("background.png");
    if (!surface) {
        printf("Erreur: background.png non trouve\n");
        return 0;
    }
    
    SDL_Surface* redimensionnee = SDL_CreateRGBSurface(0, 
        SCREEN_WIDTH, SCREEN_HEIGHT, 32, 0, 0, 0, 0);
    SDL_BlitScaled(surface, NULL, redimensionnee, NULL);
    
    jeu->background = SDL_CreateTextureFromSurface(jeu->renderer, redimensionnee);
    
    SDL_FreeSurface(surface);
    SDL_FreeSurface(redimensionnee);
    
    return 1;
}

int charger_texture_joueur(Jeu* jeu) {
    SDL_Surface* surface = IMG_Load("joueur.png");
    if (!surface) return 0;
    
    jeu->texture_joueur = SDL_CreateTextureFromSurface(jeu->renderer, surface);
    SDL_FreeSurface(surface);
    return 1;
}

void initialiser_personnages(Jeu* jeu) {
    jeu->joueur1.x = 400;
    jeu->joueur1.y = 500;
    jeu->joueur1.largeur = 50;
    jeu->joueur1.hauteur = 50;
    jeu->joueur1.vitesse = 5;
    jeu->joueur1.texture = jeu->texture_joueur;
    
    jeu->joueur2.x = 450;
    jeu->joueur2.y = 500;
    jeu->joueur2.largeur = 50;
    jeu->joueur2.hauteur = 50;
    jeu->joueur2.vitesse = 5;
    jeu->joueur2.texture = jeu->texture_joueur;
}

int initialiser_plateformes(Jeu* jeu) {
    jeu->nb_plateformes = 0;
    
    Plateforme p1 = {100, 550, 150, 20, PLATEFORME_FIXE};
    jeu->plateformes[jeu->nb_plateformes++] = p1;
    
    Plateforme p2 = {350, 500, 150, 20, PLATEFORME_FIXE};
    jeu->plateformes[jeu->nb_plateformes++] = p2;
    
    Plateforme p3 = {600, 450, 150, 20, PLATEFORME_FIXE};
    jeu->plateformes[jeu->nb_plateformes++] = p3;
    
    Plateforme p4 = {300, 570, 100, 20, PLATEFORME_MOBILE};
    p4.x_initial = 300;
    p4.direction = 1;
    p4.amplitude = 150;
    p4.existe = 1;
    jeu->plateformes[jeu->nb_plateformes++] = p4;
    
    Plateforme p5 = {550, 550, 100, 20, PLATEFORME_DESTRUCTIBLE};
    p5.existe = 1;
    jeu->plateformes[jeu->nb_plateformes++] = p5;
    
    return 1;
}

void update_plateformes(Jeu* jeu) {
    for (int i = 0; i < jeu->nb_plateformes; i++) {
        if (jeu->plateformes[i].type == PLATEFORME_MOBILE && jeu->plateformes[i].existe) {
            jeu->plateformes[i].x += jeu->plateformes[i].direction * 2;
            if (jeu->plateformes[i].x > jeu->plateformes[i].x_initial + jeu->plateformes[i].amplitude ||
                jeu->plateformes[i].x < jeu->plateformes[i].x_initial - jeu->plateformes[i].amplitude) {
                jeu->plateformes[i].direction *= -1;
            }
        }
    }
}

void dessiner_plateformes(Jeu* jeu) {
    for (int i = 0; i < jeu->nb_plateformes; i++) {
        if (!jeu->plateformes[i].existe) continue;
        
        SDL_Rect rect = {
            jeu->plateformes[i].x,
            jeu->plateformes[i].y,
            jeu->plateformes[i].largeur,
            jeu->plateformes[i].hauteur
        };
        
        switch(jeu->plateformes[i].type) {
            case PLATEFORME_FIXE:
                SDL_SetRenderDrawColor(jeu->renderer, 139, 69, 19, 255);
                break;
            case PLATEFORME_MOBILE:
                SDL_SetRenderDrawColor(jeu->renderer, 0, 255, 0, 255);
                break;
            case PLATEFORME_DESTRUCTIBLE:
                SDL_SetRenderDrawColor(jeu->renderer, 255, 0, 0, 255);
                break;
        }
        SDL_RenderFillRect(jeu->renderer, &rect);
    }
}

void dessiner_personnage(Jeu* jeu, Personnage* p) {
    SDL_Rect rect = {p->x, p->y, p->largeur, p->hauteur};
    SDL_RenderCopy(jeu->renderer, p->texture, NULL, &rect);
}

void deplacer_personnage(Personnage* p, int dx, int dy) {
    p->x += dx * p->vitesse;
    p->y += dy * p->vitesse;
    
    if (p->x < 0) p->x = 0;
    if (p->y < 0) p->y = 0;
    if (p->x + p->largeur > SCREEN_WIDTH) p->x = SCREEN_WIDTH - p->largeur;
    if (p->y + p->hauteur > SCREEN_HEIGHT) p->y = SCREEN_HEIGHT - p->hauteur;
}

void afficher_temps(Jeu* jeu) {
    if (!jeu->police) return;
    
    Uint32 temps_ms = SDL_GetTicks() - jeu->temps_depart;
    int secondes = (temps_ms / 1000) % 60;
    int minutes = (temps_ms / 60000);
    
    char buffer[20];
    sprintf(buffer, "%02d:%02d", minutes, secondes);
    
    SDL_Color couleur = {0, 0, 0, 255};
    SDL_Surface* surface = TTF_RenderText_Blended(jeu->police, buffer, couleur);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(jeu->renderer, surface);
    
    SDL_Rect rect = {8, 6, surface->w, surface->h};
    SDL_RenderCopy(jeu->renderer, texture, NULL, &rect);
    
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void afficher_guide(Jeu* jeu) {
    if (!jeu->police) return;
    
    const char* guide = "Appuyez sur E pour les scores";
    
    SDL_Color couleur = {0, 0, 0, 255};
    
    SDL_Surface* surface = TTF_RenderText_Blended(jeu->police, guide, couleur);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(jeu->renderer, surface);
    
    SDL_Rect rect = {8, 30, surface->w, surface->h};
    SDL_RenderCopy(jeu->renderer, texture, NULL, &rect);
    
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void afficher_jeu(Jeu* jeu, ModeJeu mode) {
    SDL_RenderClear(jeu->renderer);
    
    // Background
    SDL_RenderCopy(jeu->renderer, jeu->background, NULL, NULL);
    
    // Plateformes
    dessiner_plateformes(jeu);
    
    // Personnages
    dessiner_personnage(jeu, &jeu->joueur1);
    if (mode == MODE_MULTI) {
        dessiner_personnage(jeu, &jeu->joueur2);
    }
    
    // Afficher le temps et le guide
    afficher_temps(jeu);
    afficher_guide(jeu);
    
    // Mode en haut à droite
    if (jeu->police) {
        char mode_text[20];
        sprintf(mode_text, "Mode: %s", mode == MODE_MONO ? "Solo" : "Multi");
        SDL_Color couleur = {0, 0, 0, 255};
        SDL_Surface* surface = TTF_RenderText_Blended(jeu->police, mode_text, couleur);
        SDL_Texture* texture = SDL_CreateTextureFromSurface(jeu->renderer, surface);
        SDL_Rect rect = {SCREEN_WIDTH - surface->w - 10, 8, surface->w, surface->h};
        SDL_RenderCopy(jeu->renderer, texture, NULL, &rect);
        SDL_FreeSurface(surface);
        SDL_DestroyTexture(texture);
    }
    
    SDL_RenderPresent(jeu->renderer);
}

void nettoyer_jeu(Jeu* jeu) {
    if (jeu->background) SDL_DestroyTexture(jeu->background);
    if (jeu->texture_joueur) SDL_DestroyTexture(jeu->texture_joueur);
    if (jeu->renderer) SDL_DestroyRenderer(jeu->renderer);
    if (jeu->fenetre) SDL_DestroyWindow(jeu->fenetre);
    if (jeu->police) TTF_CloseFont(jeu->police);
    
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}
