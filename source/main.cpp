#include <allegro.h>
#include "Player.h"
#include "Enemy.h"

//Funções
void sair();
void tempo();
void cenas(int mx);

//Variáveis Globais
BITMAP *buffer, *img, *i_enemy1, *flip_img, *cena;
SAMPLE *stage1;
FONT *f28;

bool sai = false;
int timer = 0;
int point = 0;
int cena_x = 0;
int tGame = 80;
int velGame = 50;
int cena_lmt[3] = {-1000, -3780, -5435}; 

Player *jimmy = new Player(0, 0, 100, 400, 98, 236);
Enemy *enemy1 = new Enemy(1, jimmy, 0, 0, 2000, 400, 112, 236);
Enemy *enemy2 = new Enemy(2, jimmy, 0, 0, 5000, 400, 112, 236);


int main(){
	//Inicialização
	allegro_init();
	install_timer();
	install_keyboard();
	set_color_depth(32);
	set_close_button_callback(sair);
	install_int_ex(tempo, MSEC_TO_TIMER(30));
	install_sound(DIGI_AUTODETECT, MIDI_AUTODETECT, NULL);
	set_gfx_mode(GFX_AUTODETECT_WINDOWED, 1280, 720, 0, 0);
	
	//Variáveis locais	
	buffer = create_bitmap(SCREEN_W, SCREEN_H);
	img    = load_bitmap("../img/jimmy.bmp", NULL);
	i_enemy1 = load_bitmap("../img/enemy1.bmp", NULL);
	cena   = load_bitmap("../img/cena.bmp", NULL);
	stage1 = load_sample("../sons/stage1.wav");
	f28 = load_font("../img/f28.pcx", NULL, NULL);

	play_sample(stage1,  255, 128, 1000, 0);
	
	bool k;
	
	while(!(key[KEY_ESC] || sai)){
		
		cenas(jimmy->mov_x);
		if(jimmy->y < enemy1-> y){jimmy-> show(buffer, img); enemy1->show(buffer, i_enemy1);}
		else                     {enemy1->show(buffer, i_enemy1); jimmy-> show(buffer, img);}
		enemy2->show(buffer, i_enemy1);
		
		if(key[KEY_SPACE] && !k) point++;
		k = false;
		if(key[KEY_SPACE]) k = true;
		
		//Desenhos
		textprintf_ex(buffer, f28, SCREEN_W/2-100, 100, 0xECf8C9, -1,"TIME");
		textprintf_ex(buffer, f28, SCREEN_W/2, 100, 0xA3F8F4, -1, "%i", tGame);
		if(!velGame--){
			velGame = 50;
			tGame--;
		}
		draw_sprite(screen, buffer, 0, 0);
		
		
		timer = 0;
		while(!timer);
		clear_to_color(buffer, 0x0099ff);
		draw_sprite(buffer, cena, cena_x, 0);		
	}	
	
	
	//Finalização
	destroy_font(f28);
	destroy_bitmap(img);
	destroy_bitmap(cena);
	destroy_sample(stage1);
	destroy_bitmap(buffer);
	destroy_bitmap(i_enemy1);
	destroy_bitmap(flip_img);

	return 0;	
}
END_OF_MAIN();

void cenas(int mx){
	if(cena_x > cena_lmt[point] && mx == 1) cena_x -= 5;
	if(((cena_x < -2450 && point == 1) || (cena_x < -4810 && point == 2)) && mx == 2) cena_x += 5;
}

void sair(){sai = true;}
void tempo(){timer++;}






