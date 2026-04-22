#include "main.h"

int main(int argc, char* argv[]) {
    Jeu jeu;
    memset(&jeu, 0, sizeof(Jeu));
    
    // Initialisation du jeu
    if (!init_sdl(&jeu)) return 1;
    if (!charger_background(&jeu)) return 1;
    if (!charger_texture_joueur(&jeu)) return 1;
    
    initialiser_personnages(&jeu);
    initialiser_plateformes(&jeu);
    
    jeu.mode = MODE_MONO;
    jeu.temps_depart = SDL_GetTicks();
    jeu.score_actuel = 0;
    
    // Initialisation du système de scores
    if (!init_score_system(jeu.renderer, jeu.police)) {
        printf("Warning: Score system init failed\n");
    }
    
    // État du jeu
    int game_running = 1;
    int score_screen_active = 0;
    SDL_Event event;
    int dx = 0, dy = 0;
    int dx2 = 0, dy2 = 0;
    
    while (game_running) {
        // Gestion des événements
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                game_running = 0;
            }
            
            if (score_screen_active) {
                // Mode écran scores
                switch(event.type) {
                    case SDL_MOUSEMOTION:
                        handle_mouse_move_scores(event.motion.x, event.motion.y);
                        break;
                    case SDL_MOUSEBUTTONDOWN:
                        if (event.button.button == SDL_BUTTON_LEFT) {
                            handle_mouse_click_scores(event.button.x, event.button.y, 
                                                      &score_screen_active, jeu.score_actuel);
                        }
                        break;
                    case SDL_KEYDOWN:
                        handle_key_down_scores(event.key.keysym.sym, &score_screen_active, NULL);
                        break;
                    case SDL_TEXTINPUT:
                        handle_text_input_scores(event.text.text[0]);
                        break;
                }
            } else {
                // Mode jeu
                if (event.type == SDL_KEYDOWN) {
                    switch(event.key.keysym.sym) {
                        case SDLK_ESCAPE: 
                            game_running = 0; 
                            break;
                        case SDLK_e:
                            // Sauvegarder le score actuel (temps écoulé en secondes)
                            jeu.score_actuel = (SDL_GetTicks() - jeu.temps_depart) / 1000;
                            score_screen_active = 1;
                            scoreScreenState = SCREEN_NAME_INPUT;
                            break;
                        case SDLK_UP: case SDLK_z: 
                            dy = -1; 
                            break;
                        case SDLK_DOWN: case SDLK_s: 
                            dy = 1; 
                            break;
                        case SDLK_LEFT: case SDLK_q: 
                            dx = -1; 
                            break;
                        case SDLK_RIGHT: case SDLK_d: 
                            dx = 1; 
                            break;
                        case SDLK_KP_8: 
                            dy2 = -1; 
                            break;
                        case SDLK_KP_5: 
                            dy2 = 1; 
                            break;
                        case SDLK_KP_4: 
                            dx2 = -1; 
                            break;
                        case SDLK_KP_6: 
                            dx2 = 1; 
                            break;
                        case SDLK_m:
                            jeu.mode = (jeu.mode == MODE_MONO) ? MODE_MULTI : MODE_MONO;
                            break;
                    }
                }
                if (event.type == SDL_KEYUP) {
                    switch(event.key.keysym.sym) {
                        case SDLK_UP: case SDLK_z: 
                            dy = 0; 
                            break;
                        case SDLK_DOWN: case SDLK_s: 
                            dy = 0; 
                            break;
                        case SDLK_LEFT: case SDLK_q: 
                            dx = 0; 
                            break;
                        case SDLK_RIGHT: case SDLK_d: 
                            dx = 0; 
                            break;
                        case SDLK_KP_8: 
                            dy2 = 0; 
                            break;
                        case SDLK_KP_5: 
                            dy2 = 0; 
                            break;
                        case SDLK_KP_4: 
                            dx2 = 0; 
                            break;
                        case SDLK_KP_6: 
                            dx2 = 0; 
                            break;
                    }
                }
            }
        }
        
        // Rendu selon l'état
        if (score_screen_active) {
            if (scoreScreenState == SCREEN_NAME_INPUT) {
                render_name_input_screen(jeu.renderer, jeu.police, jeu.score_actuel);
            } else if (scoreScreenState == SCREEN_HIGHSCORES) {
                render_highscores_screen(jeu.renderer, jeu.police);
            }
            SDL_RenderPresent(jeu.renderer);
            SDL_Delay(16);
        } else {
            // Mode jeu : mise à jour et affichage
            deplacer_personnage(&jeu.joueur1, dx, dy);
            if (jeu.mode == MODE_MULTI) {
                deplacer_personnage(&jeu.joueur2, dx2, dy2);
            }
            
            update_plateformes(&jeu);
            
            afficher_jeu(&jeu, jeu.mode);
            SDL_Delay(16);
        }
    }
    
    nettoyer_jeu(&jeu);
    cleanup_score_system();
    return 0;
}
