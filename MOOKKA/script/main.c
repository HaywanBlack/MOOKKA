/*
    ##  ###   ##  ########  ##        ##    ##  #######   ########
    ##  ####  ##  ##        ##        ##    ##  ##    ##  ##
    ##  ## ## ##  ##        ##        ##    ##  ##    ##  #####
    ##  ##  ####  ##        ##        ##    ##  ##    ##  ##
    ##  ##   ###  ########  ########  ########  #######   ########
*/

#include <math.h>
#include <time.h>
#include <stdio.h>
#include <stdbool.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>





#define SPEED 5.5
#define GUN_SPEED 1000
#define MOOZOKA_SPEED 100

#define SENSIBILITA 0.05f // Mouse sensivity
#define FOV 60 // Field Of View

#define ALTEZZA 1280 // window height
#define LARGHEZZA 2560 // window weight
#define GRANDEZZA_CELLE 64 // cell size
#define LARGHEZZA_MAPPA 32 // map weight
#define ALTEZZA_MAPPA 32 // map height

#define RAGGI 1600 
#define COST_PROIEZIONE 512.0f

#define MAX_LETTERE 10 // max letters
#define MAX_NEMICI 40 // max enemies
// ritornare a 10 dopo
#define MAX_LIVELLI 3 // max levels
#define MAX_VITA 1000 // max healt

#define RICARICA_NEMICI 120 // enemy recharge
#define RICARICA_ASCIA 25 // axe recharge
#define RICARICA_PISTOLA 100 // gun recharge
#define RICARICA_MOOZOKA 100 // moozoka recharge

#define MENU_START_X1 (LARGHEZZA / 2) - 180     
#define MENU_START_Y1 ((ALTEZZA / 2) + 140) - 45
#define MENU_START_X2 (LARGHEZZA / 2) + 180
#define MENU_START_Y2 ((ALTEZZA / 2) + 140) + 45
#define MENU_QUIT_X1 (LARGHEZZA / 2) - 180
#define MENU_QUIT_Y1 ((ALTEZZA / 2) + 260) - 45
#define MENU_QUIT_X2 (LARGHEZZA / 2) + 180
#define MENU_QUIT_Y2 ((ALTEZZA / 2) + 260) + 45

// pausa == stop
#define MENU_PAUSA_START_X1 LARGHEZZA / 16      
#define MENU_PAUSA_START_Y1 ALTEZZA - 325
#define MENU_PAUSA_START_X2 LARGHEZZA / 16 + 500
#define MENU_PAUSA_START_Y2 ALTEZZA - 225 
#define MENU_PAUSA_QUIT_X1 LARGHEZZA / 16
#define MENU_PAUSA_QUIT_Y1 ALTEZZA - 200
#define MENU_PAUSA_QUIT_X2 LARGHEZZA / 16 + 500
#define MENU_PAUSA_QUIT_Y2 ALTEZZA - 100








typedef struct Entity{
    float x;
    float y;
    float angolo;
    int raggio;
    int vita;
    bool vivo;
} ent;

typedef struct Player{
    ent entita;
} player;

typedef struct Nemico{
    ent entita;
    float velocita;
    int vista;
    int64_t tick;
    char tipo;
} nemico;

typedef struct Ammo{
    ent entita;
    int quantita;
    bool raccolto;
    bool inizializzate;
    bool cura;
} ammo;

typedef struct MOOcolpo{
    ent entita;
    int danno;
} moo;

typedef struct Arma{
    char nome[MAX_LETTERE];
    int proiettili;
    bool possesso;
    int t_ricarica;
    int colpi_sparati;
    bool ricarica;
} arma;


typedef struct Livello{
    int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA];
    nemico nemici[MAX_NEMICI];
    ammo munizioni[MAX_NEMICI];
    bool completato;
}liv;

typedef struct Coordinate{
    float x;
    float y;
} coo;


// array globale
liv livello[10];


/*
    ## ###   ### ########
    ## #### #### ##    
    ## ## ### ## ##    
    ## ##  #  ## ##    ##
    ## ##     ## ########
*/







/*
    ########  ##    ##  ##    ##  ########  ##   ######   ##    ##  ##     ###
    ##        ##    ##  ###   ##       ##   ##  ##    ##  ###   ##  ##    ####
    #####     ##    ##  ## #  ##     ##     ##  ##    ##  ## #  ##  ##      ##
    ##        ##    ##  ##  # ##   ##       ##  ##    ##  ##  # ##  ##      ## 
    ##        ########  ##   ###  ########  ##   ######   ##   ###  ##      ##
*/


int cellToPixel(int cell);
int pixelToCell(int pixel);
int ritornami(char tipo[20], int n);

bool collisione(ent *entita, float x, float y, int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA]);
bool proiettile(int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA], ent giocatore, ent * nemico, int distanza_max, int n, coo * coordinate);
bool mooColpito(nemico nemici[MAX_NEMICI],  float x, float y, ammo * munizioni);
bool vittoria(nemico entita[MAX_NEMICI], ent giocatore, int x_cella_vittoria, int y_cella_vittoria);

void Azione(int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA], player giocatore, nemico nemico[MAX_NEMICI], int n, float distanze[RAGGI], ammo munizioni[MAX_NEMICI]);
void movment(bool key[ALLEGRO_KEY_MAX], player *giocatore, int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA]);
void creaLivello(int livello[ALTEZZA_MAPPA][LARGHEZZA_MAPPA], int n_livello);
void movmentNemici(player * giocatore, nemico * nemico, int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA], ALLEGRO_TIMER * timer, ammo * munizioni);
void assegaValoriPg(player * giocatore, int x, int y);
void inizializzaCoordinateNemici(char nome_file[20], nemico nemici[MAX_NEMICI]);
void movmentMoozoka(player giocatore,moo * moozoka, nemico cattivo[MAX_NEMICI] , int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA], bool * vivo, bool * esplosione, ammo munizioni[MAX_NEMICI]);
void controllaMunizioni(ent * giocatore, ammo * munizioni, arma inventario[5]);
void menuPausa();
void menu();
void disegnaEntita(ent entita, player giocatore, float distanze_da_renderizzare[RAGGI],  char tipo);
void colpito(ent * nemico, int danno, ammo * munizioni);
void raycasting(player giocatore, int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA], float distanze_da_renderizzare[RAGGI]);
void disegna(player giocatore, float distanze_da_renderizzare[RAGGI], nemico nemico[MAX_NEMICI],moo moocolpo,  bool * moozoka, bool* esplosione, ammo munizioni[MAX_NEMICI]);
void reset(player* giocatore, liv livelli[MAX_LIVELLI]);







/*
    ##     ##   ######    ##  ##     ##
    ###   ###  ##    ##   ##  ###    ##
    ## # # ##  ##    ##   ##  ## #   ##
    ##  #  ##  ########   ##  ##  #  ##
    ##     ##  ##    ##   ##  ##   # ## 
    ##     ##  ##    ##   ##  ##    ###
*/

int main(){

    srand(time(NULL));


    arma inventario[5];


    int n = 0;
    int n_livello = 0;
    int x_celle_vittoria = 0;
    int y_celle_vittoria = 0;
    int distanza_moo = 0;
    int m = 0;
    int centro_x = LARGHEZZA / 2;
    int centro_y = ALTEZZA / 2;

    float distanze_da_renderizzare[RAGGI];

    bool pausa = false;
    bool start = true;
    bool tutorial = true;
    bool running = false;
    bool avvia = false;
    bool esci = false;
    bool moo_vivo = false;
    bool esplosione = false;
    bool key[ALLEGRO_KEY_MAX] = {false};
    bool redraw = false;

    char nome_file_nemici[16] = {"coordinate0.txt"};
    char carattere;

    
    
    

    // inizializzo giocatore
    player giocatore;

    giocatore.entita.x = cellToPixel(2);
    giocatore.entita.y = cellToPixel(2);
    giocatore.entita.angolo = 0;
    giocatore.entita.raggio = 15;
    giocatore.entita.vita = MAX_VITA;
    giocatore.entita.vivo = true;

    //moocolpo
    moo moocolpo;
    moocolpo.danno = 200;
    moocolpo.entita.vivo = true;
    moocolpo.entita.x = giocatore.entita.x;
    moocolpo.entita.y = giocatore.entita.y;
    moocolpo.entita.angolo = giocatore.entita.angolo;

    

    // inizializzo nemici
    
    for(int i=1; i<MAX_LIVELLI; i++){
        for(int j=0; j<MAX_NEMICI; j++){
            livello[i].nemici[j].entita.angolo = 30;
            livello[i].nemici[j].entita.raggio = 10;
            livello[i].nemici[j].velocita = SPEED / 2;
            livello[i].nemici[j].entita.vita = 100;
            livello[i].nemici[j].entita.vivo = true;
            livello[i].nemici[j].vista = 300;
            if(j<MAX_NEMICI/ 2) livello[i].nemici[j].tipo = '1';
            else livello[i].nemici[j].tipo = '2';
            livello[i].munizioni[j].raccolto = false;
            livello[i].munizioni[j].inizializzate = false;
            livello[i].munizioni[j].cura = false;
        }
        inizializzaCoordinateNemici(nome_file_nemici, livello[i].nemici);
        carattere = i + '0';
        nome_file_nemici[10] = carattere;

    }


    // inizializzazione inventario
    inventario[0].proiettili = 1;
    for(int i=0; i<5; i++){
        inventario[i].possesso = true;
        inventario[i].ricarica = false;
        if(i==0){ 
            inventario[i].proiettili = 1;
            inventario[i].colpi_sparati = 0;
        }
        if (i>0){ 
            inventario[i].proiettili = 10;
            inventario[i].colpi_sparati = 0;
        }
    }

    /*
        ##      ##  ##    ##  ######  ##      ##      ##
        ##      ##  ##    ##  ##      ##      ##      ##
        ##      ##  ##    ##  ####    ##      ##      ##
        ##      ##   ##  ##   ##      ##      ##      ##
        ######  ##     ##     ######  ######  ######  ##
    */
    for(int i = 0; i<MAX_LIVELLI; i++){
        creaLivello(livello[i].mappa, n_livello);
        n_livello++;
    }
    n_livello = 1;
    x_celle_vittoria = 1;
    y_celle_vittoria = 30;


    // inizializza Allegro
    if (!al_init()) {
        printf("ERRORE Allegro\n");
        return -1;
    } else {
        printf("allegro OK \n");
    }

    if(!al_init_primitives_addon()){
        printf("ERRORE primitives \n");
        return -1;
    } else {
        printf("primitives OK \n");
    }

    if (!al_install_keyboard()){
        printf("ERRORE tastiera \n");
        return -1;
    } else {
        printf("tastiera OK \n");
    }

    if(!al_install_mouse()){
        printf("ERRORE mouse \n");
        return -1;
    } else {
        printf("mouse OK \n");
    }

    if(!al_init_image_addon()){
        printf("ERRORE immagini \n");
        return -1;
    } else {
        printf("immagini OK \n");
    }




    // crea finestra grande quanto lo schermo
    //al_set_new_display_flags(ALLEGRO_FULLSCREEN_WINDOW);    
    ALLEGRO_DISPLAY *display = al_create_display(LARGHEZZA, ALTEZZA);

    if (!display) {
        printf("Errore creazione finestra\n");
        return -1;
    }


    

    // 60 FPS --> tick
    ALLEGRO_TIMER *timer = al_create_timer(1.0 / 60.0);


    // facciamo la cosa degli eventi
    ALLEGRO_EVENT_QUEUE *queue = al_create_event_queue();

    // servono a registrare gli eventi
    al_register_event_source(
        queue,
        al_get_display_event_source(display)
    );

    al_register_event_source(
        queue,
        al_get_keyboard_event_source()
    );

    al_register_event_source(
        queue, 
        al_get_timer_event_source(timer)
    );

    al_register_event_source(
        queue,
        al_get_mouse_event_source()
    );    

    
    
    running = true;


    al_start_timer(timer);

    /*
         #######   #######   ##     ##  ########
        ##        ##     ##  ###   ###  ##
        ##        ##     ##  ## ### ##  ######
        ##    ##  #########  ##  #  ##  ##
        ##    ##  ##     ##  ##     ##  ## 
         ######   ##     ##  ##     ##  ########

        ##         #######    #######   #######
        ##        ##     ##  ##     ##  ##    ##
        ##        ##     ##  ##     ##  ####### 
        ##        ##     ##  ##     ##  ##
        ##        ##     ##  ##     ##  ##
        ########   #######    #######   ##
    */

    while (running && giocatore.entita.vivo){
        ALLEGRO_EVENT event;
        
        while(al_get_next_event(queue, &event)){
            if(!pausa) m = 1;
            else if(pausa){
                al_show_mouse_cursor(display);
                m = 0;
            }

            // menu
            if(start){
                avvia = false;
                esci = false;
                //printf("menu \n");
                if(event.mouse.x >= MENU_START_X1 &&
                    event.mouse.y >= MENU_START_Y1 &&
                    event.mouse.x <= MENU_START_X2 &&
                    event.mouse.y <= MENU_START_Y2 ){ 
                        //printf("avvia = true \n");
                        avvia = true;
                    }
                if(event.mouse.x >= MENU_QUIT_X1 &&
                    event.mouse.y >= MENU_QUIT_Y1 &&
                    event.mouse.x <= MENU_QUIT_X2 &&
                    event.mouse.y <= MENU_QUIT_Y2 ){ 
                        //printf("esci = true \n");
                        esci = true;
                    }
                if(event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && avvia){
                    printf("avviato \n");
                    start = false;
                }
                else if(event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && esci){
                    printf("uscito \n");
                    running = false;
                }

                if (event.type == ALLEGRO_EVENT_TIMER) redraw = true;
                
            }
    
            // tutorial
            //else if(tutorial){
                // il tutorial
            //}
            
            
            else {     
                if(event.keyboard.keycode == ALLEGRO_KEY_ESCAPE && !m){ 
                    pausa = false;
                    printf("no pausa \n");
                }
                if(pausa){
                    
                    avvia = false;
                    esci = false;
                    //printf("menu pausa\n");
                    if(event.mouse.x >= MENU_PAUSA_START_X1 &&
                        event.mouse.y >= MENU_PAUSA_START_Y1 &&
                        event.mouse.x <= MENU_PAUSA_START_X2 &&
                        event.mouse.y <= MENU_PAUSA_START_Y2 ){ 
                            //printf("avvia = true \n");
                            avvia = true;
                        }
                    if(event.mouse.x >= MENU_PAUSA_QUIT_X1 &&
                        event.mouse.y >= MENU_PAUSA_QUIT_Y1 &&
                        event.mouse.x <= MENU_PAUSA_QUIT_X2 &&
                        event.mouse.y <= MENU_PAUSA_QUIT_Y2 ){ 
                            //printf("esci = true \n");
                            esci = true;
                        }
                    if(event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && avvia){
                        //printf("avviato \n");
                        pausa = false;
                    }
                    else if(event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && esci){
                        //printf("uscito \n");
                        start = true;
                        pausa = false;
                        reset(&giocatore, livello);
                        n_livello = 1;
                    }
                    if (event.type == ALLEGRO_EVENT_TIMER) redraw = true;
                }
                
                if(!pausa){

                    if(event.keyboard.keycode == ALLEGRO_KEY_ESCAPE && m){ 
                        pausa = true;
                        m--;
                        
                        printf("pausa \n");
                    }


                    if(event.type == ALLEGRO_EVENT_MOUSE_AXES){
                        giocatore.entita.angolo += event.mouse.dx * SENSIBILITA;
                        // nascondiamo e lockiamo il mouse
                        al_hide_mouse_cursor(display);
                        al_set_mouse_xy(display, centro_x, centro_y);
                    }
                
                    // armi
                    if(event.keyboard.keycode == ALLEGRO_KEY_1 && inventario[0].proiettili){
                        printf("ascia \n");  
                        n = 0;
                    }
                    if(event.keyboard.keycode == ALLEGRO_KEY_2 && inventario[1].proiettili){
                        printf("pistola \n");
                    n = 1;
                    }
                    if(event.keyboard.keycode == ALLEGRO_KEY_3 && inventario[2].proiettili){
                        printf("lara croft's toys \n");
                    n = 2;
                    }
                    if(event.keyboard.keycode == ALLEGRO_KEY_4 && inventario[3].proiettili){
                        printf("fucile \n");
                    n = 3;
                    }
                    if(event.keyboard.keycode == ALLEGRO_KEY_5 && inventario[4].proiettili){
                        printf("MOOZOKA \n");
                    n = 4;
                    }

                    
                    if(inventario[n].ricarica && al_get_timer_count(timer) - inventario[n].t_ricarica >= ritornami("ricarica", n)){
                        inventario[n].colpi_sparati = 0;
                        printf("ricaricato \n");
                        inventario[n].ricarica = false;
                    }
                    
                    if(inventario[n].proiettili < 1){
                        n = 0;
                    }
                    if(!inventario[n].ricarica){
                        if(event.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN){
                            // spara
                            
                            //printf("sparato \n");
                            
                            Azione(livello[n_livello].mappa, giocatore, livello[n_livello].nemici, n, distanze_da_renderizzare, livello[n_livello].munizioni);
                            
                            if(n == 4){
                                moocolpo.entita.x = giocatore.entita.x;
                                moocolpo.entita.y = giocatore.entita.y;
                                moocolpo.entita.angolo = giocatore.entita.angolo;
                                moocolpo.entita.raggio = 10;
                                moo_vivo = true;
                                distanza_moo = 0;
                            }
                            
                            switch (n){
                                case 0:
                                    inventario[0].colpi_sparati++;
                                    break;
                                case 1:
                                    inventario[1].colpi_sparati++;
                                    break;
                                case 2:
                                    inventario[2].colpi_sparati++;
                                    break;
                                case 3:
                                    inventario[3].colpi_sparati++;
                                    break;
                                case 4:
                                    inventario[4].colpi_sparati++;
                                    break;
                                    
                                default:
                                    break;
                                }
                                
                            if(inventario[n].proiettili > 0){
                                inventario[n].proiettili--;
                            }  
                        }
                        if (n == 0 && inventario[n].colpi_sparati == 1){
                            // printf("tick %d \n", inventario[0]. ricarica);
                            // aspetta
                            if(!inventario[n].ricarica){
                                //printf("ricarica \n");
                                inventario[n].t_ricarica = al_get_timer_count(timer);
                                inventario[n].ricarica = true;
                                inventario[n].proiettili = 1;
                            }
                        }
                        if (n == 1 && inventario[n].colpi_sparati == 10){
                            // printf("tick %d \n", inventario[0]. ricarica);
                            // aspetta
                            if(!inventario[n].ricarica){
                                //printf("ricarica \n");
                                inventario[n].t_ricarica = al_get_timer_count(timer);
                                inventario[n].ricarica = true;
                            }
                        }
                        if (n == 2 && inventario[n].colpi_sparati == 10){
                            // printf("tick %d \n", inventario[0]. ricarica);
                            // aspetta
                            if(!inventario[n].ricarica){
                                //printf("ricarica \n");
                                inventario[n].t_ricarica = al_get_timer_count(timer);
                                inventario[n].ricarica = true;
                            }
                        }
                        if (n == 3 && inventario[n].colpi_sparati == 2){
                            // printf("tick %d \n", inventario[0]. ricarica);
                            // aspetta
                            if(!inventario[n].ricarica){
                                //printf("ricarica \n");
                                inventario[n].t_ricarica = al_get_timer_count(timer);
                                inventario[n].ricarica = true;
                            }
                        }
                        if (n == 4 && inventario[n].colpi_sparati == 1){
                            // printf("tick %d \n", inventario[0]. ricarica);
                            // aspetta
                            if(!inventario[n].ricarica){
                                //printf("ricarica \n");
                                inventario[n].t_ricarica = al_get_timer_count(timer);
                                inventario[n].ricarica = true;
                            }
                        }
                    }


                    if(vittoria(livello[n_livello].nemici, giocatore.entita, x_celle_vittoria, y_celle_vittoria)){
                        
                        if(n_livello < MAX_LIVELLI){
                            n_livello++;
                            switch (n_livello){
                            case 2:
                                x_celle_vittoria = 30;
                                y_celle_vittoria = 30;
                                assegaValoriPg(&giocatore, cellToPixel(25), cellToPixel(2));
                                break;
                            case 3:
                                x_celle_vittoria = 1;
                                y_celle_vittoria = 2;
                                assegaValoriPg(&giocatore, cellToPixel(2), cellToPixel(30));
                                break;
                            case 4:
                                x_celle_vittoria = 32;
                                y_celle_vittoria = 32;
                                assegaValoriPg(&giocatore, cellToPixel(2), cellToPixel(2));
                                break;
                            case 5:
                                x_celle_vittoria = 32;
                                y_celle_vittoria = 32;
                                assegaValoriPg(&giocatore, cellToPixel(2), cellToPixel(2));
                                break;
                            case 6:
                                x_celle_vittoria = 32;
                                y_celle_vittoria = 32;
                                assegaValoriPg(&giocatore, cellToPixel(2), cellToPixel(2));
                                break;
                            case 7:
                                x_celle_vittoria = 32;
                                y_celle_vittoria = 32;
                                assegaValoriPg(&giocatore, cellToPixel(2), cellToPixel(2));
                                break;
                            case 8:
                                x_celle_vittoria = 32;
                                y_celle_vittoria = 32;
                                assegaValoriPg(&giocatore, cellToPixel(2), cellToPixel(2));
                                break;
                            case 9:
                                x_celle_vittoria = 32;
                                y_celle_vittoria = 32;
                                assegaValoriPg(&giocatore, cellToPixel(2), cellToPixel(2));
                                break;
                            case 10:
                                x_celle_vittoria = 32;
                                y_celle_vittoria = 32;
                                assegaValoriPg(&giocatore, cellToPixel(2), cellToPixel(2));
                                break;
                            
                            default:
                                break;
                            }
                            
                        } else {
                            running = false;
                        }
                        
                    }
                    
                    for(int i=0; i<MAX_NEMICI; i++){
                        controllaMunizioni(&giocatore.entita, &livello[n_livello].munizioni[i], inventario);
                    }
                
                    if(event.type == ALLEGRO_EVENT_KEY_DOWN) key[event.keyboard.keycode] = true;
                    if(event.type == ALLEGRO_EVENT_KEY_UP)   key[event.keyboard.keycode] = false;
                    if(event.type == ALLEGRO_EVENT_DISPLAY_CLOSE)running=false;
                    if (event.type == ALLEGRO_EVENT_TIMER) redraw = true;
                    
                    
                }
            }
        }

        if(redraw){ 
            if(start) menu();
            else{
                if(pausa) menuPausa();
                else{
                    movment(key, &giocatore, livello[n_livello].mappa);
                    //printf("sei nella cella x: %d y: %d \n", (int) giocatore.entita.x / GRANDEZZA_CELLE, (int)giocatore.entita.y / GRANDEZZA_CELLE);
                    for(int i=0; i<MAX_NEMICI; i++){
                        movmentNemici(&giocatore, &livello[n_livello].nemici[i], livello[n_livello].mappa, timer, &livello[n_livello].munizioni[i]);
                    }
                    raycasting(giocatore, livello[n_livello].mappa, distanze_da_renderizzare);
                        
                    if(moo_vivo && distanza_moo < 100){
                        if(distanza_moo == 75){
                            moo_vivo = false;
                        }
                        // printf("coordinate x : %.2f - y : %.2f \n", moocolpo.entita.x, moocolpo.entita.y);
                        movmentMoozoka(giocatore, &moocolpo, livello[n_livello].nemici, livello[n_livello].mappa, &moo_vivo, &esplosione, livello[n_livello].munizioni);
                        disegna(giocatore, distanze_da_renderizzare, livello[n_livello].nemici, moocolpo, &moo_vivo, &esplosione, livello[n_livello].munizioni);
                        //printf("%d \n", distanza_moo);
                        
                        distanza_moo++;
                    } else {
                        disegna(giocatore, distanze_da_renderizzare, livello[n_livello].nemici, moocolpo, &moo_vivo, &esplosione, livello[n_livello].munizioni);
                    }
                }
            }
            redraw = false;
        }
    }

    //toglie il timer
    al_destroy_timer(timer);
    // rimuove la coda eventi
    al_destroy_event_queue(queue);
    // distrugge finestra
    al_destroy_display(display);
    // toglie l'immagine
    


    return 0; /*<-- DUM */
}





/*
    ########  ##    ##  ##    ##  ########  ##   ######   ##    ##  ##      ########
    ##        ##    ##  ###   ##       ##   ##  ##    ##  ###   ##  ##             ##
    #####     ##    ##  ## #  ##     ##     ##  ##    ##  ## #  ##  ##       ########
    ##        ##    ##  ##  # ##   ##       ##  ##    ##  ##  # ##  ##      ## 
    ##        ########  ##   ###  ########  ##   ######   ##   ###  ##      #########
*/


// ----------------------------------------------------------------------------------------

bool mooColpito(nemico nemici[MAX_NEMICI], float x, float y, ammo * munizioni){
    float distanza_x = 0;
    float distanza_y = 0;
    
    
    
    
    
    for(int i=0; i<MAX_NEMICI; i++){
        if(nemici[i].entita.vivo){
            distanza_x = nemici[i].entita.x - x;
            distanza_y = nemici[i].entita.y - y;
            

            if((fabsf(distanza_x) <= 13 && fabsf(distanza_y) <= 13)){
                //printf("colpito! \n");
                colpito(&nemici[i].entita, 200, munizioni);
                
                return true;
            }
        }
    }
    
    //printf("mancato \n");
    return false;
}

// ----------------------------------------------------------------------------------------

int cellToPixel(int cell){
    return cell * GRANDEZZA_CELLE;
}

// ----------------------------------------------------------------------------------------

int pixelToCell(int pixel){
    return (int) pixel / GRANDEZZA_CELLE;
}

// ----------------------------------------------------------------------------------------

void disegnaEntita(ent entita, player giocatore, float distanze_da_renderizzare[RAGGI],  char tipo){

    
    
    float dx = 0;
    float dy = 0;
    float distanza = 0;
    float angolo_nemico = 0;
    float differenza = 0;
    float fov_rad = 0;
    float incremento;
    float incre_rad = 0;
    float larghezza_colonna = (float) LARGHEZZA / RAGGI;
    float altezza; 
    float larghezza;
    float x1 = 0;
    float x2 = 0;
    float y1 = 0;
    float y2 = 0;
    float posizione = 0;
    float angolo_radianti = 0; 
    float centro = ALTEZZA / 2;
    
    
    int i = 0;
    


    angolo_radianti = giocatore.entita.angolo * M_PI / 180.0f;

    


    if(!entita.vivo){
        return;
    }
    //if(strcmp(tipo, "munizioni") == 0)printf("vivo \n");

    // distanza dal pg
    dx = entita.x - giocatore.entita.x;
    dy = entita.y - giocatore.entita.y;
    distanza = sqrtf(dx * dx + dy * dy);
    

    angolo_nemico = atan2f(dy, dx);

    differenza = angolo_nemico - angolo_radianti;

    // fix problema del giro completo degli angoli
    // che se posizione nemico supera FOV pg allora non si vede 
    
        while (differenza > M_PI){
            differenza -= 2 * M_PI;
        }

        while (differenza < -M_PI){
            differenza += 2 * M_PI;
        }
        fov_rad = FOV * M_PI / 180.0f;
    
        if (differenza < -fov_rad / 2 || differenza > fov_rad / 2){
            return;
        } 
    
    //if(strcmp(tipo, "moo") == 0)printf("e nel fov del pg \n");

    incremento = (float) FOV / RAGGI;
    incre_rad = incremento * M_PI / 180.0f;

    altezza = (COST_PROIEZIONE * GRANDEZZA_CELLE) / distanza;
    larghezza = (COST_PROIEZIONE * GRANDEZZA_CELLE) / distanza;

    i = (differenza + (fov_rad / 2)) / incre_rad;
    
    // soluzione del problema overflow dell'array
    if(i < 0 || i >= RAGGI) return;
    //if(strcmp(tipo, "moo") == 0)printf("overflow array \n");

    
    //if(strcmp(tipo, "moo") == 0) printf("distanza = %.2f\nraggio = %.2f \n", distanza, distanze_da_renderizzare[i]);
    if(distanza < distanze_da_renderizzare[i]){
        //if(strcmp(tipo, "moo") == 0) printf("mooo \n");       
        posizione = i * larghezza_colonna;

        x1 = posizione - larghezza / 2;
        x2 = posizione + larghezza / 2;

        y1 = centro - altezza / 2;
        y2 = centro + altezza / 2;
        if(tipo == '1'){
            
            al_draw_filled_rectangle(
                x1,
                y1,
                x2,
                y2,
                al_map_rgb(255, 0, 0)
            );
            
            
        } else if(tipo == '2'){
            //printf("disegnato \n");
             al_draw_filled_rectangle(
                x1,
                y1,
                x2,
                y2,
                al_map_rgb(255, 255, 0)
            );
            
        }else if(tipo == 'm'){
            //printf("disegnato \n");
            al_draw_filled_circle(
                posizione, 
                centro, 
                altezza / 4, 
                al_map_rgb(128, 255, 156)
            );
        } else if(tipo == 'e'){
            //printf("disegnato \n");
            al_draw_filled_circle(
                posizione, 
                centro, 
                altezza, 
                al_map_rgb(255, 255, 0)
            );
        }
        else if(tipo == 'a'){
            //printf("disegnato \n");
            al_draw_rectangle(
                posizione - larghezza / 4,
                centro - altezza / 4,
                posizione + larghezza / 4,
                centro + altezza / 4,
                al_map_rgb(0, 0, 255),
                20
            );
        }
        else if(tipo == 'c'){
            //printf("disegnato \n");
            al_draw_rectangle(
                posizione - larghezza / 4,
                centro - altezza / 4,
                posizione + larghezza / 4,
                centro + altezza / 4,
                al_map_rgb(0, 128, 0),
                20
            );
        }
        
    }
    
    

}

// -----------------------------------------------------------------------------------------

void colpito(ent * nemico, int danno, ammo * munizioni){
    nemico->vita-=danno;
    //printf("vita nemico: %d \n", nemico->vita);
    if (nemico->vita <= 0){
        nemico->vivo = false;
        munizioni->entita.x = nemico->x;
        munizioni->entita.y = nemico->y;
        munizioni->entita.angolo = nemico->angolo;
        nemico->x = 0;
        nemico->y = 0;
        nemico->angolo = 0;
    }
}

// ---------------------------------------------------------------------------------------

bool zonaProiettile(double x_nemico, double x, ent entita){
    //printf("zona proiettile \n");
    if(x_nemico <= x + 13 && x_nemico >= x - 13 && entita.vivo){
        return true;
    } else {
        return false;
    }
}

// ---------------------------------------------------------------------------------------

void raycasting(player giocatore, int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA], float distanze_da_renderizzare[RAGGI]){
    float incremento = (float) FOV / RAGGI;
    float angolo_iniziale = giocatore.entita.angolo;

    for (int i=0; i<RAGGI; i++){
        float angolo = angolo_iniziale - FOV / 2 + i * incremento;
        float angolo_rad = angolo * M_PI / 180;
        
        float x = giocatore.entita.x;
        float y = giocatore.entita.y;
        int distanza = 0;

        // controllo limiti mappa per evitare crash
        while(mappa[(int)(y/GRANDEZZA_CELLE)][(int)(x/GRANDEZZA_CELLE)] == 0){
            x += cos(angolo_rad); 
            y += sin(angolo_rad);
            distanza++;
            
            // se il raggio va troppo lontano, fermati
            if(distanza > 1000) break; 
            // Controllo limiti array
            if((int)(y/GRANDEZZA_CELLE) < 0 || (int)(y/GRANDEZZA_CELLE) >= ALTEZZA_MAPPA || 
               (int)(x/GRANDEZZA_CELLE) < 0 || (int)(x/GRANDEZZA_CELLE) >= LARGHEZZA_MAPPA) break;
        }

        float gioc_ang_rad = giocatore.entita.angolo * M_PI / 180;
        // Correzione effetto fisheye o distorsione grandangolare
        float distanza_reale = distanza * cos(angolo_rad - gioc_ang_rad);
        distanze_da_renderizzare[i] = distanza_reale;
    }
}

// -----------------------------------------------------------------------------------------

void disegna(player giocatore, float distanze_da_renderizzare[RAGGI], nemico nemico[MAX_NEMICI],moo moocolpo, bool * moozoka, bool * esplosione, ammo munizioni[MAX_NEMICI]){

    al_clear_to_color(al_map_rgb(40, 40, 40));

    float centro = ALTEZZA / 2;
    float larghezza_colonna = (float)LARGHEZZA / RAGGI;
    float distanza;
    float altezza;
    float x1;
    float x2;
    float y1;
    float y2;


    for(int i = 0; i < RAGGI; i++){

        distanza = distanze_da_renderizzare[i];
        if (distanza < 1.0f) distanza = 1.0f;
        altezza = (COST_PROIEZIONE * GRANDEZZA_CELLE) / distanza;


        if (i == 0){
            x1 = 0;
            x2 = larghezza_colonna;
        } else {
            x1 = i * larghezza_colonna;
            x2 = x1 + larghezza_colonna;
        }

        y1 = centro - altezza / 2;
        y2 = centro + altezza / 2;

        al_draw_filled_rectangle(
            x1,
            y1,
            x2,
            y2,
            al_map_rgb(100, 100, 100)
        );
    }
    for (int i=0; i<MAX_NEMICI; i++){
        disegnaEntita(nemico[i].entita, giocatore, distanze_da_renderizzare, nemico[i].tipo);
        //printf("nemico %d \n", i);
        if(munizioni[i].inizializzate && !munizioni[i].raccolto){
            munizioni[i].entita.vivo = true;
            if(munizioni[i].cura) disegnaEntita(munizioni[i].entita, giocatore, distanze_da_renderizzare, 'c');
            else disegnaEntita(munizioni[i].entita, giocatore, distanze_da_renderizzare, 'a');
        }
    }
    if(*moozoka){
        disegnaEntita(moocolpo.entita, giocatore, distanze_da_renderizzare, 'm');
    }

    if(*esplosione){
        disegnaEntita(moocolpo.entita, giocatore, distanze_da_renderizzare, 'e');
        *esplosione = false;
    }
    
            
    al_flip_display();
}

// -----------------------------------------------------------------------------------------

bool proiettile(int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA], ent giocatore, ent * nemico, int distanza_max, int n, coo * coordinate){
    //printf("proiettile \n");
    bool colpito = false;
    bool muro = false;
    
    int distanza = 0;
    int angolo_rag = 0;
    int angolo_nem = 0;
    int y_celle = 0;
    int x_celle = 0;


    float nx = 0;
    float ny = 0;
    float ipo_raggio = 0;
    float ipo_nemico = 0;
    float x = 0;
    float y = 0;
    float x_mondo = giocatore.x;
    float y_mondo = giocatore.y;
    float angolo_nemico = 0;
    float angolo_raggio = 0;

    float angolo_rad = giocatore.angolo * M_PI / 180;

    

    distanza = 0;
    while(distanza < distanza_max && !colpito && !muro){

        muro = false;
        colpito = false;

        x += cos(angolo_rad); 
        y += sin(angolo_rad);
        x_mondo += cos(angolo_rad); 
        y_mondo += sin(angolo_rad);
        ipo_raggio = sqrtf(x * x + y * y);

        y_celle =(int) y_mondo / GRANDEZZA_CELLE;
        x_celle =(int) x_mondo / GRANDEZZA_CELLE;

        nx = nemico->x - giocatore.x;
        ny = nemico->y - giocatore.y;
        ipo_nemico = sqrtf(nx * nx + ny * ny);

        angolo_nemico = atan2f(ny, nx);
        angolo_raggio = atan2f(y, x);

        angolo_nem = (angolo_nemico * 180) / M_PI;
        angolo_rag = (angolo_raggio * 180) / M_PI;

        // printf("angolo_nem=%d angolo_rag=%d giocatore_angolo=%.1f\n", angolo_nem, angolo_rag, giocatore.entita.angolo);

        if(mappa[y_celle][x_celle] == 1){
            //printf("muro !! \n");
            return false;
        }
        else if(angolo_nem - 10 <= angolo_rag && angolo_rag <= angolo_nem + 10 && ipo_raggio >= ipo_nemico){
            //printf("colpito!\n");
            // funzione colpito
            // animazione morte / colpito
            coordinate->x = x_mondo;
            coordinate->y = y_mondo;
            return true;

        } 
        
        distanza++;
        // printf("x = %.2f\ny = %.2f\n", x, y);
    }
        
    return false;

}

// -----------------------------------------------------------------------------------------

void Azione(int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA], player giocatore, nemico nemico[MAX_NEMICI], int n, float distanze[RAGGI], ammo munizioni[MAX_NEMICI]){

    int distanza_max = 0;
    coo coordinate;
    ent copia_pg = giocatore.entita;
    //printf("azione \n");


    switch (n){
        case 0:
            /* ascia */
            distanza_max = 100;
            
            //animazione sparo e ricarica
            break;
        case 1:
            /* pistola */
            distanza_max = 700;

            //animazione sparo e ricarica
            break;
        case 2:
            /* LARA CROFT'S TOYS*/
            distanza_max = 700;
            
            break;
        case 3:
            /* fucile */
            distanza_max = 300;
            
            break;
        case 4:
            /* MOOZOKA  */
            distanza_max = 500;
            
            //animazione sparo e ricarica
            break;
        default:
            break;
    }


    if (n == 3){
        //printf("fucile \n");
        for(int j=0; j<MAX_NEMICI; j++){
            copia_pg.angolo = giocatore.entita.angolo + 8;
            for (int i=0; i<5; i++){
                if(proiettile(mappa,copia_pg, &nemico[j].entita, distanza_max, n, &coordinate)){
                    //printf("x: %f e %f\n y: %f e %f \n", round(nemico[i].entita.x), round(coordinate.x), round(nemico[i].entita.y), round(coordinate.y)); 
                    if(zonaProiettile(round(nemico[j].entita.x), round(coordinate.x), nemico[j].entita) &&
                        zonaProiettile(round(nemico[j].entita.y), round(coordinate.y), nemico[j].entita)){
                        colpito(&nemico[j].entita, ritornami("danno", n), &munizioni[j]);
                    }
                }
                copia_pg.angolo -= 4;
            }
            
        }
    } else if(n == 2){
        for(int j=0; j<MAX_NEMICI; j++){
            for (int i=0; i<2; i++){
                if(proiettile(mappa, giocatore.entita, &nemico[j].entita, distanza_max, n, &coordinate)){
                    //printf("x: %f e %f\n y: %f e %f \n", round(nemico[i].entita.x), round(coordinate.x), round(nemico[i].entita.y), round(coordinate.y)); 
                    if(zonaProiettile(round(nemico[j].entita.x), round(coordinate.x), nemico[j].entita) &&
                        zonaProiettile(round(nemico[j].entita.y), round(coordinate.y), nemico[j].entita)){
                        colpito(&nemico[j].entita, ritornami("danno", n), &munizioni[j]);
                    }
                }
            }
        }

    }  else if (n <= 1) {
        for(int i=0; i<MAX_NEMICI; i++){
            if(proiettile(mappa, giocatore.entita, &nemico[i].entita, distanza_max, n, &coordinate)){
                //printf("il proiettile è vero \n");
                if(zonaProiettile(round(nemico[i].entita.x), round(coordinate.x), nemico[i].entita) &&
                     zonaProiettile(round(nemico[i].entita.y), round(coordinate.y), nemico[i].entita)){
                        //printf("va a colpire \n");
                        if(n == 0){
                            colpito(&nemico[i].entita, ritornami("danno", n), &munizioni[i]);
                        } else {
                            colpito(&nemico[i].entita, ritornami("danno", n), &munizioni[i]);
                        }
                        
                }
            }
        }
    }
}

// -----------------------------------------------------------------------------------------

bool collisione(ent *entita, float x, float y, int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA]){
    float punti[4][2] = {
        {x + entita->raggio, y}, // destra
        {x - entita->raggio, y}, // sinistra
        {x, y + entita->raggio}, // su
        {x, y - entita->raggio}  // giu
    };

    for(int i=0; i<4; i++){
        int cella_x = (int)(punti[i][0] / GRANDEZZA_CELLE);
        int cella_y = (int)(punti[i][1] / GRANDEZZA_CELLE);

        // Controllo limiti mappa 
        if(cella_x < 0 || cella_x >= LARGHEZZA_MAPPA || cella_y < 0 || cella_y >= ALTEZZA_MAPPA){ 
            return true;
        }
        
        if(mappa[cella_y][cella_x] == 1){ // Se c'è  collisione == 1
            return true;
        }
    }
    return false; // Nessun muro trovato 
}

// -----------------------------------------------------------------------------------------

void movment(bool key[ALLEGRO_KEY_MAX], player *giocatore, int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA]){
    // printf("movimento\n");

    float new_x = giocatore->entita.x;
    float new_y = giocatore->entita.y;
    float angolo_radianti = 0; 
    

    angolo_radianti = giocatore->entita.angolo * M_PI / 180.0f;

    if(key[ALLEGRO_KEY_W]){
        new_x += cos(angolo_radianti) * SPEED;
        new_y += sin(angolo_radianti) * SPEED;
        // printf("W \n");
    }

    if (key[ALLEGRO_KEY_S]){
        new_x -= cos(angolo_radianti) * SPEED;
        new_y -= sin(angolo_radianti) * SPEED;
        // printf("S\n");
    }

    if(key[ALLEGRO_KEY_D]){
        new_x += cos(angolo_radianti + M_PI / 2) * SPEED;
        new_y += sin(angolo_radianti + M_PI / 2) * SPEED;
        //printf("D\n");
    }
    if(key[ALLEGRO_KEY_A]){
        new_x -= cos(angolo_radianti + M_PI / 2) * SPEED;
        new_y -= sin(angolo_radianti + M_PI / 2) * SPEED;
        //printf("A\n");
    }

    if(!collisione(&giocatore->entita, new_x, giocatore->entita.y, mappa)){
        giocatore->entita.x = new_x;
    }

    if(!collisione(&giocatore->entita, giocatore->entita.x, new_y, mappa)){
        giocatore->entita.y = new_y;
    }


}

// -----------------------------------------------------------------------------------------

void creaLivello(int livello[ALTEZZA_MAPPA][LARGHEZZA_MAPPA], int n_livello){

    int schema[ALTEZZA_MAPPA][LARGHEZZA_MAPPA] = {
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
        {1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 1},
        {1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1},
        {1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
        {1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
        {1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0, 1, 0},
        {1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 1, 1, 0, 1},
        {1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1},
        {1, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1},
        {1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 1},
        {1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1},
        {1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1},
        {1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 1},
        {1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1},
        {1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1},
        {1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1},
        {1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1},
        {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    };
    int livello1[ALTEZZA_MAPPA][LARGHEZZA_MAPPA] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,1,0,0,0,0,0,1,1,1,1,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,1,0,0,0,0,0,1,0,0,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,0,1,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,1,1,1,1,1,1,1,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,0,1,0,0,0,0,1,0,0,0,0,0,1,0,0,1},
        {1,0,0,0,0,0,1,1,0,1,1,1,0,0,0,1,0,1,0,0,0,0,1,0,0,0,0,0,1,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,1,1,0,0,0,1,0,1,0,0,0,0,1,0,0,0,0,0,1,0,0,1},
        {1,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1},
        {1,0,0,1,1,0,0,0,0,1,1,0,0,0,0,1,1,0,0,0,0,0,1,1,1,1,1,1,1,0,0,1},
        {1,0,0,1,1,0,0,0,0,1,1,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1},
        {1,0,0,0,1,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1},
        {1,0,0,0,1,1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,0,1,0,0,1,0,0,1,1,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1},
        {1,1,1,1,0,0,0,0,0,0,1,1,1,1,0,1,1,0,1,1,0,1,1,0,1,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,1},
        {1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,1},
        {1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };
    int livello2[ALTEZZA_MAPPA][LARGHEZZA_MAPPA] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,1,1,1,1,0,0,0,0,0,0,0,1,0,0,1,1,1,1,1,1,0,0,0,0,0,0,1,0,0,0,1},
        {1,0,1,1,1,0,0,0,0,0,0,0,1,0,0,1,1,1,1,1,1,0,0,0,0,0,0,1,0,0,0,1},
        {1,0,0,1,1,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,1},
        {1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,0,0,0,1,1,1,1,0,0,1,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,1,0,0,0,1,1,1,1,1,1,0,0,1,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,1,1,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,1,1,1,0,0,1,0,0,0,1,0,0,0,0,1,0,0,1,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,1,1,1,0,0,1,0,0,0,0,0,0,0,0,1,0,0,1,0,0,1,1,0,0,1,1,0,0,1},
        {1,0,0,0,1,1,0,0,1,1,1,1,1,1,1,1,1,1,0,0,1,0,0,1,1,0,0,1,1,0,0,1},
        {1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,1,0,0,0,0,1},
        {1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,1,1,1,0,0,0,1},
        {1,1,1,1,0,0,0,0,1,1,1,1,0,0,0,0,1,0,0,0,1,0,0,0,1,1,1,1,0,0,0,1},
        {1,1,1,1,1,0,0,1,1,1,1,1,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,1,0,0,0,1},
        {1,0,0,0,1,1,0,1,1,1,1,1,1,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,1,1,0,1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,1,0,1,1,1,1,1,1,0,0,0,0,0,0,0,0,1,1,0,0,0,1,0,0,0,1,1},
        {1,0,0,0,0,1,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,1,1,0,0,1,1,1,0,0,1,1},
        {1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,1,0,0,0,1,1},
        {1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,1,0,0,0,0,0,1,1},
        {1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1,1,1,0,0,0,0,0,0,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,1,1,1},
        {1,0,0,0,0,0,0,1,1,0,0,0,0,1,0,0,0,0,0,1,1,0,0,0,0,0,0,0,1,1,1,1},
        {1,0,0,0,0,0,1,0,0,1,0,0,0,1,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,1,0,0,0,0,1,0,0,1,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,1,0,0,0,0,0,0,0,0,1,0,0,1,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,1,1,0,0,0,1,0,0,1,0,0,0,1,1,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,1,1,1},
        {1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1},
        {1,1,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };
    int livello3[ALTEZZA_MAPPA][LARGHEZZA_MAPPA] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,1,1,1,1,0,1,1,0,1,1,1,0,0,1,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,0,1,0,0,0,1,1},
        {1,1,1,1,1,0,1,1,1,1,0,1,1,1,0,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,0,0,0,1,1,1,1,1,1,1,1,0,0,1,1},
        {1,1,1,1,1,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,1,0,0,0,0,1,1,1,0,1,1},
        {1,1,1,1,1,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,1},
        {1,1,1,1,1,0,0,0,0,1,0,1,0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,1,0,0,1,1},
        {1,1,1,1,1,0,0,0,0,1,0,1,0,1,1,1,1,0,0,0,0,1,0,0,0,0,1,1,0,0,1,1},
        {1,0,0,0,1,0,0,1,1,1,1,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,1,0,0,0,0,1},
        {1,0,0,0,1,0,0,0,0,1,0,1,0,1,1,1,1,0,0,0,0,0,0,1,1,0,1,0,0,0,1,1},
        {1,0,0,0,1,0,0,0,0,1,0,1,0,1,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,1,1},
        {1,0,0,0,1,0,0,0,0,0,0,1,0,1,1,1,0,0,0,0,0,0,0,1,1,0,1,0,0,0,1,1},
        {1,0,0,0,1,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,1,1,1,1,1,1,0,0,0,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,1},
        {1,0,0,0,0,0,0,0,0,1,1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,1,1},
        {1,0,0,0,0,0,0,0,0,1,1,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,1,0,0,0,0,1,1,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,1,0,0,0,0,1,1,0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,1,0,0,0,0,1,1,0,0,0,0,1,1,0,0,1,1,1,1,1,1,1,1,0,0,0,0,1},
        {1,0,0,0,1,0,0,0,0,1,1,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,1},
        {1,1,1,1,1,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,1,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,1,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,1,1,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,1,1,1,1,0,0,1,1,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };
    
    
    for (int i = 0; i < ALTEZZA_MAPPA; i++) {
        for (int j = 0; j < LARGHEZZA_MAPPA; j++) {
            switch (n_livello) {
            case 0:
                livello[i][j] = schema[i][j];
                break;
                case 1:
                livello[i][j] = livello1[i][j];
                break;
                case 2:
                livello[i][j] = livello2[i][j];
                break;
                case 3:
                livello[i][j] = livello3[i][j];
                break;
                case 4:
                livello[i][j] = livello1[i][j];
                break;
                case 5:
                livello[i][j] = livello1[i][j];
                break;
                case 6:
                livello[i][j] = livello1[i][j];
                break;
                case 7:
                livello[i][j] = livello1[i][j];
                break;
                case 8:
                livello[i][j] = livello1[i][j];
                break;
                case 9:
                livello[i][j] = livello1[i][j];
                break;
                case 10:
                livello[i][j] = livello1[i][j];
                break;

            
            default:
                break;
            }
            
        }
    }
    
}

// -----------------------------------------------------------------------------------------

void movmentNemici(player * giocatore, nemico * nemico, int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA], ALLEGRO_TIMER * timer, ammo * munizioni){
    //printf("movimento\n");
    coo coordinate;

    float new_x = nemico->entita.x;
    float new_y = nemico->entita.y;
    float angolo_radianti = 0; 
    float distanza = 0;
    float dx = 0;
    float dy = 0;
    float angolo = 0;
    int random = 0;
    int random_cura = 0;
    int max = 10, min = 0;
    
    if(nemico->entita.vivo){
    
        nemico->tick = al_get_timer_count(timer);

        // distanza dal pg
        dx = giocatore->entita.x - nemico->entita.x;
        dy = giocatore->entita.y - nemico->entita.y;
        angolo = atan2f(dy, dx);
        distanza = sqrtf(dx * dx + dy * dy);

        nemico->entita.angolo = angolo * 180.0f / M_PI;
        //printf("distanza: %.2f \n", distanza);
        angolo_radianti = nemico->entita.angolo * M_PI / 180.0f;

        if(nemico->tipo == '1'){
            if(distanza > 40 && distanza < nemico->vista){
                new_x += cos(angolo_radianti) * nemico->velocita;
                new_y += sin(angolo_radianti) * nemico->velocita;
                //printf("x: %.2f - y: %.2f \n", new_x, new_y);
            }
            if (distanza <= 100 && nemico->tick % RICARICA_NEMICI == 0){
                // oppure qua
                // printf("%lld \n", nemico->tick % RICARICA_NEMICI);
                if(proiettile(mappa, nemico->entita, &giocatore->entita, 500, 0, &coordinate)){
                    //printf("giocatore colpito \n");
                    if(zonaProiettile(round(giocatore->entita.x), round(coordinate.x), giocatore->entita) &&
                        zonaProiettile(round(giocatore->entita.y), round(coordinate.y), giocatore->entita)){
                            printf("vita pg: %d \n", giocatore->entita.vita);
                            colpito(&giocatore->entita, 25, munizioni);
                    }
                }
                // qua deve aspettare
            }
        }if(nemico->tipo == '2'){
            if(distanza > 200 && distanza < nemico->vista){
                new_x += cos(angolo_radianti) * nemico->velocita;
                new_y += sin(angolo_radianti) * nemico->velocita;
                //printf("x: %.2f - y: %.2f \n", new_x, new_y);
            }if(distanza < 200 && distanza < nemico->vista){
                new_x -= cos(angolo_radianti) * nemico->velocita;
                new_y -= sin(angolo_radianti) * nemico->velocita;
                //printf("x: %.2f - y: %.2f \n", new_x, new_y);
            }
            if (distanza <= 200 && nemico->tick % RICARICA_NEMICI == 0){
                if(proiettile(mappa, nemico->entita, &giocatore->entita, 500, 0, &coordinate)){
                    if(zonaProiettile(round(giocatore->entita.x), round(coordinate.x), giocatore->entita) &&
                        zonaProiettile(round(giocatore->entita.y), round(coordinate.y), giocatore->entita)){
                            printf("vita pg: %d \n", giocatore->entita.vita);
                            colpito(&giocatore->entita, 25, munizioni);
                    }
                }
                // qua deve aspettare
            }
        }

        if(!collisione(&nemico->entita, new_x, nemico->entita.y, mappa)){
            nemico->entita.x = new_x;
        }

        if(!collisione(&nemico->entita, nemico->entita.x, new_y, mappa)){
            nemico->entita.y = new_y;
        }
    } else if(!nemico->entita.vivo && !munizioni->inizializzate){
        random = (rand() % max - min + 1) + min;
        random_cura = (rand() % max - min + 1) + min;
        if(random <= 3){
            //printf("munizioni droppate \n");
            //printf("munizioni x: %.2f - y: %.2f \n", munizioni->entita.x, munizioni->entita.y);
            if(random_cura >= 4){
                munizioni->inizializzate = true;
                munizioni->cura = true;
            } else {
                munizioni->inizializzate = true;
            }
            
        } else {
            return;
        }
    }
    /*
        if{
            pers=kill;
            break;
        }
        if{
            verity=kill_you;
            gameand
            break;
        }else{
            scremone=ciccione;
            game=victory;
            break;

        }
    */

}

// ----------------------------------------------------------------------------------------

bool vittoria(nemico entita[MAX_NEMICI], ent giocatore, int x_cella_vittoria, int y_cella_vittoria){
    int vivi = 0;
    int i = 0;
    while (!vivi && i < MAX_NEMICI){
        if(entita[i].entita.vivo) vivi++;
        i++;
    }
    
    //printf("ci sono nemici ancora vivi %d \n", vivi);
    
    if((int) giocatore.x / GRANDEZZA_CELLE == x_cella_vittoria && 
        (int) giocatore.y / GRANDEZZA_CELLE == y_cella_vittoria && !vivi){
            printf("hai vinto \n");
            return true;
    } else{
        return false;
    }
}

// ----------------------------------------------------------------------------------------

void assegaValoriPg(player * giocatore, int x, int y){
    giocatore->entita.x = x;
    giocatore->entita.y = y;
}

// ----------------------------------------------------------------------------------------

void inizializzaCoordinateNemici(char nome_file[20], nemico nemici[MAX_NEMICI]){
    FILE * coordinate;
    printf("inizializzando nemici.. \n");
    
    int a = 0;

    coordinate = fopen(nome_file, "r");
    if(coordinate != NULL){
        for (int i=0; i < MAX_NEMICI; i++){
            fscanf(coordinate, "%d\t", &a);
            nemici[i].entita.x = cellToPixel(a);
            fscanf(coordinate, "%d\t", &a);
            nemici[i].entita.y = cellToPixel(a);
        }
    } else {
        printf("ERRORE: apertura file coordinate nemici non riuscita \n");
    }
    fclose(coordinate);
}

// ----------------------------------------------------------------------------------------

void movmentMoozoka(player giocatore, moo * moozoka, nemico cattivo[MAX_NEMICI], int mappa[ALTEZZA_MAPPA][LARGHEZZA_MAPPA], bool * vivo, bool * esplosione, ammo munizioni[MAX_NEMICI]){
    
    //printf("movimento\n");
    
    float x = 0;
    float y = 0;
    float ipo_raggio = 0;
    float distanza_x = 0;
    float distanza_y = 0;
    float new_x = moozoka->entita.x;
    float new_y = moozoka->entita.y;
    float angolo_radianti = moozoka->entita.angolo * M_PI / 180;
    
    new_x += cos(angolo_radianti) * SPEED;
    new_y += sin(angolo_radianti) * SPEED;
    x += cos(angolo_radianti) * SPEED;
    y += sin(angolo_radianti) * SPEED;
    //printf("x: %.2f - y: %.2f \n", new_x, new_y);




    if(!collisione(&moozoka->entita, new_x, moozoka->entita.y, mappa) && !mooColpito(cattivo, new_x, new_y, munizioni)){
        moozoka->entita.x = new_x;
    } else {
        for(int j=0; j<MAX_NEMICI; j++){
            if(cattivo[j].entita.vivo){
                distanza_x = cattivo[j].entita.x - moozoka->entita.x;
                distanza_y = cattivo[j].entita.y - moozoka->entita.y;
                // printf("x_nemico: %.2f y_nemico %.2f \n", cattivo[j].entita.x, cattivo[j].entita.y);
                ipo_raggio = sqrt(distanza_x * distanza_x + distanza_y * distanza_y);
                // printf("distanza: %.2f \n", ipo_raggio);
                if(ipo_raggio <= 100){
                    //printf("x_nemico: %.2f y_nemico %.2f \n", cattivo[j].entita.x, cattivo[j].entita.y);
                    //printf("distanza: %.2f \n", ipo_raggio);
                    colpito(&cattivo[j].entita, ritornami("danno", 4), &munizioni[j]);
                }
            }
        }
        *vivo = false;
        *esplosione = true;
    }

    if(!collisione(&moozoka->entita, moozoka->entita.x, new_y, mappa) && !mooColpito(cattivo, new_x, new_y, munizioni)){
        moozoka->entita.y = new_y;
    } else {
        for(int j=0; j<MAX_NEMICI; j++){
            if(cattivo[j].entita.vivo){
                distanza_x = cattivo[j].entita.x - moozoka->entita.x;
                distanza_y = cattivo[j].entita.y - moozoka->entita.y;
                // printf("x_nemico: %.2f y_nemico %.2f \n", cattivo[j].entita.x, cattivo[j].entita.y);
                ipo_raggio = sqrt(distanza_x * distanza_x + distanza_y * distanza_y);
                // printf("distanza: %.2f \n", ipo_raggio);
                if(ipo_raggio <= 100){
                    //printf("x_nemico: %.2f y_nemico %.2f \n", cattivo[j].entita.x, cattivo[j].entita.y);
                    //printf("distanza: %.2f \n", ipo_raggio);
                    colpito(&cattivo[j].entita, ritornami("danno", 4), &munizioni[j]);
                }
            }
        }
        *vivo = false;
        *esplosione = true;
    }

}

// ----------------------------------------------------------------------------------------

int ritornami(char tipo[20], int n){
    if(strcmp(tipo, "ricarica") == 0){
        if(n == 0){
            return RICARICA_ASCIA;
        } else if(n >= 1 && n < 4){
            return RICARICA_PISTOLA;
        } else{
            return RICARICA_MOOZOKA;
        }
    }
    else if(strcmp(tipo, "danno") == 0){
        switch(n){
            case 0:
                return 75;
                break;
            case 1:
                return 25;
                break;
            case 2:
                return 25;
                break;
            case 3:
                return 35;
                break;
            case 4:
                return 200;
                break;
            default:
                return 25;
                break;
        }
    }
    else if(strcmp(tipo, "munizioni") == 0){
        switch(n){
            case 1:
                return 10;
                break;
            case 2:
                return 10;
                break;
            case 3:
                return 2;
                break;
            case 4:
                return 1;
                break;
            default:
                return 0;
                break;
        }
    }
    else{
        return 0;
    }
}

// ----------------------------------------------------------------------------------------

void controllaMunizioni(ent * giocatore, ammo * munizioni, arma inventario[5]){
    int random = 0;
    bool messo = false;
    if(!munizioni->cura){
        if(giocatore->x <= munizioni->entita.x + 10 && giocatore->x >= munizioni->entita.x - 10){
            if(giocatore->y <= munizioni->entita.y + 10 && giocatore->y >= munizioni->entita.y - 10){
                munizioni->entita.vivo = false;
                munizioni->entita.x = 0;
                munizioni->entita.y = 0;
                munizioni->raccolto = true;
                while(!messo){
                    random = (rand() % 4 - 1 + 1) + 1;
                    if(inventario[random].possesso){
                        inventario[random].proiettili += ritornami("munizioni", random);
                        printf("- munizioni - \n");
                        printf("pistola: %d \n", inventario[1].proiettili);
                        printf("l's toys: %d \n", inventario[2].proiettili);
                        printf("fucile: %d \n", inventario[3].proiettili);
                        printf("MOOZOKA: %d \n", inventario[4].proiettili);
                        messo = true;
                    }
                }
                
            }
        }
    } else {
        if(giocatore->x <= munizioni->entita.x + 10 && giocatore->x >= munizioni->entita.x - 10){
            if(giocatore->y <= munizioni->entita.y + 10 && giocatore->y >= munizioni->entita.y - 10){
                if(giocatore->vita < MAX_VITA){
                    munizioni->entita.vivo = false;
                    munizioni->entita.x = 0;
                    munizioni->entita.y = 0;
                    munizioni->raccolto = true;
                    giocatore->vita+=25;
                    printf("vita pg: %d \n", giocatore->vita);
                } else return;
            }
        }
    }
}

// ----------------------------------------------------------------------------------------

void menuPausa(){
    al_clear_to_color(al_map_rgb(40, 40, 40));

    al_draw_filled_rectangle(
        MENU_PAUSA_START_X1, 
        MENU_PAUSA_START_Y1, 
        MENU_PAUSA_START_X2,
        MENU_PAUSA_START_Y2,
        al_map_rgb(0, 120, 0)
    );

    al_draw_filled_rectangle(
        MENU_PAUSA_QUIT_X1,
        MENU_PAUSA_QUIT_Y1,
        MENU_PAUSA_QUIT_X2,
        MENU_PAUSA_QUIT_Y2,
        al_map_rgb(120, 0, 0)
    );

    al_flip_display();
}

// ----------------------------------------------------------------------------------------

void menu(){
    al_clear_to_color(al_map_rgb(40, 40, 40));

    al_draw_filled_rectangle(
        MENU_START_X1, 
        MENU_START_Y1, 
        MENU_START_X2,
        MENU_START_Y2,
        al_map_rgb(0, 120, 0)
    );

    al_draw_filled_rectangle(
        MENU_QUIT_X1,
        MENU_QUIT_Y1,
        MENU_QUIT_X2,
        MENU_QUIT_Y2,
        al_map_rgb(120, 0, 0)
    );

    al_flip_display();
}

// ----------------------------------------------------------------------------------------

void reset(player* giocatore, liv livelli[MAX_LIVELLI]){
    char nome_file_nemici[16] = {"coordinate0.txt"};
    char carattere;

    giocatore->entita.x = cellToPixel(2);
    giocatore->entita.y = cellToPixel(2);
    giocatore->entita.angolo = 0;
    giocatore->entita.raggio = 15;
    giocatore->entita.vita = MAX_VITA;
    giocatore->entita.vivo = true;

    for(int i=1; i<MAX_LIVELLI; i++){
        for(int j=0; j<MAX_NEMICI; j++){
            livelli[i].nemici[j].entita.angolo = 30;
            livelli[i].nemici[j].entita.raggio = 10;
            livelli[i].nemici[j].velocita = SPEED / 2;
            livelli[i].nemici[j].entita.vita = 100;
            livelli[i].nemici[j].entita.vivo = true;
            livelli[i].nemici[j].vista = 300;
            livelli[i].munizioni[j].raccolto = false;
            livelli[i].munizioni[j].inizializzate = false;
            livelli[i].munizioni[j].cura = false;
        }
        inizializzaCoordinateNemici(nome_file_nemici, livelli[i].nemici);
        carattere = i + '0';
        nome_file_nemici[10] = carattere;

    }
}

// ----------------------------------------------------------------------------------------