#include "main.h"

// Variables globales pour les scores
HighScore highscores[MAX_SCORES] = {{"JOUEUR", 1000}, {"ALI", 800}, {"MAX", 500}, {"", 0}, {"", 0}};
char playerName[MAX_NAME_LENGTH + 1] = "";
int nameIndex = 0;
ScoreScreenState scoreScreenState = SCREEN_NAME_INPUT;

Button validateButton = {{300, 400, 200, 50}, NULL, NULL, false, true, "valider"};
Button backButton = {{300, 500, 200, 50}, NULL, NULL, false, true, "retour"};
Button quitButton = {{700, 20, 80, 40}, NULL, NULL, false, true, "X"};

// Couleurs
SDL_Color white = {255, 255, 255, 255};
SDL_Color gold = {255, 215, 0, 255};
SDL_Color silver = {192, 192, 192, 255};
SDL_Color bronze = {205, 127, 50, 255};
SDL_Color black = {0, 0, 0, 255};

// Variables SDL pour les sons
static Mix_Music* victoryMusic = NULL;
static Mix_Chunk* buttonHoverSound = NULL;
static Mix_Chunk* buttonClickSound = NULL;
static SDL_Texture* backgroundTexture = NULL;
static SDL_Renderer* globalRenderer = NULL;
static TTF_Font* globalFont = NULL;

// Fonction pour charger une texture de bouton
static SDL_Texture* loadButtonTexture(SDL_Renderer* renderer, const char* path) {
    SDL_Surface* surface = IMG_Load(path);
    if (!surface) {
        return NULL;
    }
    
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    return texture;
}

// Initialisation du système de scores
int init_score_system(SDL_Renderer* renderer, TTF_Font* police) {
    globalRenderer = renderer;
    globalFont = police;
    
    // Initialisation de l'audio si pas déjà fait
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        printf("Mixer init error: %s\n", Mix_GetError());
    }
    
    // Chargement des sons
    buttonHoverSound = Mix_LoadWAV("hover.wav");
    buttonClickSound = Mix_LoadWAV("click.wav");
    victoryMusic = Mix_LoadMUS("victory.mp3");
    
    if (!buttonHoverSound || !buttonClickSound) {
        printf("Warning: Could not load sound effects\n");
    }
    
    // Chargement de l'image de fond
    SDL_Surface* surface = IMG_Load("background.png");
    if (surface) {
        backgroundTexture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }
    
    // Initialisation des textures des boutons
    validateButton.normalTexture = loadButtonTexture(renderer, "valider.png");
    validateButton.hoverTexture = loadButtonTexture(renderer, "valider2.png");
    backButton.normalTexture = loadButtonTexture(renderer, "retour.png");
    backButton.hoverTexture = loadButtonTexture(renderer, "retour2.png");
    quitButton.normalTexture = loadButtonTexture(renderer, "quitter.png");
    quitButton.hoverTexture = loadButtonTexture(renderer, "quitter2.png");
    
    return 1;
}

void cleanup_score_system(void) {
    if (backgroundTexture) SDL_DestroyTexture(backgroundTexture);
    if (victoryMusic) Mix_FreeMusic(victoryMusic);
    if (buttonHoverSound) Mix_FreeChunk(buttonHoverSound);
    if (buttonClickSound) Mix_FreeChunk(buttonClickSound);
    
    if (validateButton.normalTexture) SDL_DestroyTexture(validateButton.normalTexture);
    if (validateButton.hoverTexture) SDL_DestroyTexture(validateButton.hoverTexture);
    if (backButton.normalTexture) SDL_DestroyTexture(backButton.normalTexture);
    if (backButton.hoverTexture) SDL_DestroyTexture(backButton.hoverTexture);
    if (quitButton.normalTexture) SDL_DestroyTexture(quitButton.normalTexture);
    if (quitButton.hoverTexture) SDL_DestroyTexture(quitButton.hoverTexture);
    
    Mix_Quit();
}

void render_background_scores(SDL_Renderer* renderer) {
    if (backgroundTexture) {
        SDL_RenderCopy(renderer, backgroundTexture, NULL, NULL);
    } else {
        SDL_SetRenderDrawColor(renderer, 0, 0, 50, 255);
        SDL_RenderClear(renderer);
    }
}

void renderText(SDL_Renderer* renderer, TTF_Font* font, const char* text, int x, int y, SDL_Color color) {
    if (!font) return;
    SDL_Surface* surface = TTF_RenderText_Blended(font, text, color);
    if (surface) {
        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_Rect rect = {x, y, surface->w, surface->h};
        SDL_RenderCopy(renderer, texture, NULL, &rect);
        SDL_FreeSurface(surface);
        SDL_DestroyTexture(texture);
    }
}

void renderButton(SDL_Renderer* renderer, Button* button) {
    if (!button->active) return;
    
    SDL_Texture* texture = button->hover ? button->hoverTexture : button->normalTexture;
    
    if (texture) {
        SDL_RenderCopy(renderer, texture, NULL, &button->rect);
    } else {
        SDL_Color color = button->hover ? (SDL_Color){100, 200, 255, 255} : (SDL_Color){200, 200, 200, 255};
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
        SDL_RenderFillRect(renderer, &button->rect);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawRect(renderer, &button->rect);
        renderText(renderer, globalFont, button->name, button->rect.x + 50, button->rect.y + 10, black);
    }
}

void update_highscores(int current_score) {
    for (int i = 0; i < MAX_SCORES; i++) {
        if (current_score > highscores[i].score) {
            for (int j = MAX_SCORES - 1; j > i; j--) {
                strcpy(highscores[j].name, highscores[j-1].name);
                highscores[j].score = highscores[j-1].score;
            }
            strcpy(highscores[i].name, playerName);
            highscores[i].score = current_score;
            break;
        }
    }
}

void render_name_input_screen(SDL_Renderer* renderer, TTF_Font* font, int current_score) {
    render_background_scores(renderer);
    
    renderText(renderer, font, "FELICITATIONS !", 250, 100, white);
    
    char scoreText[50];
    sprintf(scoreText, "Votre score : %d", current_score);
    renderText(renderer, font, scoreText, 300, 180, white);
    
    renderText(renderer, font, "Entrez votre nom :", 300, 250, white);
    
    SDL_Rect inputRect = {250, 300, 300, 50};
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &inputRect);
    
    char displayName[MAX_NAME_LENGTH + 2];
    sprintf(displayName, "%s_", playerName);
    renderText(renderer, font, displayName, 260, 310, white);
    
    renderText(renderer, font, "Appuyez sur ENTREE pour valider", 200, 480, white);
    
    renderButton(renderer, &validateButton);
    renderButton(renderer, &quitButton);
}

void render_highscores_screen(SDL_Renderer* renderer, TTF_Font* font) {
    render_background_scores(renderer);
    
    renderText(renderer, font, "MEILLEURS SCORES", 250, 50, white);
    
    for (int i = 0; i < MAX_SCORES; i++) {
        SDL_Color color;
        switch(i) {
            case 0: color = gold; break;
            case 1: color = silver; break;
            case 2: color = bronze; break;
            default: color = white;
        }
        
        if (strlen(highscores[i].name) > 0) {
            char scoreText[100];
            sprintf(scoreText, "%d. %-15s %05d", i + 1, highscores[i].name, highscores[i].score);
            renderText(renderer, font, scoreText, 200, 150 + i * 80, color);
        }
    }
    
    renderText(renderer, font, "ECHAP pour retourner au jeu", 250, 500, white);
    
    renderButton(renderer, &quitButton);
}

void play_hover_sound(void) {
    if (buttonHoverSound) {
        Mix_PlayChannel(-1, buttonHoverSound, 0);
    }
}

void play_click_sound(void) {
    if (buttonClickSound) {
        Mix_PlayChannel(-1, buttonClickSound, 0);
    }
}

void handle_mouse_move_scores(int mouseX, int mouseY) {
    bool wasHovering;
    
    wasHovering = validateButton.hover;
    validateButton.hover = SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &validateButton.rect);
    if (validateButton.hover && !wasHovering && validateButton.active) {
        play_hover_sound();
    }
    
    wasHovering = backButton.hover;
    backButton.hover = SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &backButton.rect);
    if (backButton.hover && !wasHovering && backButton.active) {
        play_hover_sound();
    }
    
    wasHovering = quitButton.hover;
    quitButton.hover = SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &quitButton.rect);
    if (quitButton.hover && !wasHovering && quitButton.active) {
        play_hover_sound();
    }
}

void handle_mouse_click_scores(int mouseX, int mouseY, int* score_screen_active, int current_score) {
    if (scoreScreenState == SCREEN_NAME_INPUT) {
        if (SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &validateButton.rect) && validateButton.active) {
            play_click_sound();
            if (strlen(playerName) > 0) {
                update_highscores(current_score);
                scoreScreenState = SCREEN_HIGHSCORES;
                validateButton.active = false;
                backButton.active = true;
                
                if (victoryMusic) {
                    Mix_PlayMusic(victoryMusic, 0);
                }
            }
        }
    }
    
    if (SDL_PointInRect(&(SDL_Point){mouseX, mouseY}, &quitButton.rect) && quitButton.active) {
        play_click_sound();
        *score_screen_active = 0;
        // Réinitialiser pour la prochaine fois
        strcpy(playerName, "");
        nameIndex = 0;
        scoreScreenState = SCREEN_NAME_INPUT;
        validateButton.active = true;
        backButton.active = false;
    }
}

void handle_key_down_scores(SDL_Keycode key, int* score_screen_active, int* return_to_game) {
    switch(key) {
        case SDLK_RETURN:
            if (scoreScreenState == SCREEN_NAME_INPUT && strlen(playerName) > 0) {
                play_click_sound();
                // Le current_score sera passé via une variable globale ou autre
                // Pour l'instant on garde
                scoreScreenState = SCREEN_HIGHSCORES;
                validateButton.active = false;
                backButton.active = true;
                
                if (victoryMusic) {
                    Mix_PlayMusic(victoryMusic, 0);
                }
            }
            break;
            
        case SDLK_ESCAPE:
            play_click_sound();
            *score_screen_active = 0;
            strcpy(playerName, "");
            nameIndex = 0;
            scoreScreenState = SCREEN_NAME_INPUT;
            validateButton.active = true;
            backButton.active = false;
            break;
            
        case SDLK_BACKSPACE:
            if (scoreScreenState == SCREEN_NAME_INPUT && nameIndex > 0) {
                playerName[--nameIndex] = '\0';
            }
            break;
            
        default:
            break;
    }
}

void handle_text_input_scores(char character) {
    if (scoreScreenState == SCREEN_NAME_INPUT && nameIndex < MAX_NAME_LENGTH) {
        if ((character >= 'A' && character <= 'Z') || 
            (character >= 'a' && character <= 'z') ||
            (character >= '0' && character <= '9') ||
            character == ' ') {
            
            playerName[nameIndex++] = character;
            playerName[nameIndex] = '\0';
        }
    }
}
