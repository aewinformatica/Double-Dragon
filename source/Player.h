
class Player{
	private:
		
		int wx, wy, w, h, dx, dy, fr, ant_wx, ant_w;
		int t_atk, golpe, t_head, head_atk;
		SAMPLE *s_cotovelada;
		bool lr, k;
	
	public:
		int x, y, mov_x;
		
		Player(int _wx, int _wy, int _x, int _y, int _w, int _h){
			w = _w;
			h = _h;
			x = _x;
			y = _y;
			wx = _wx;
			wy = _wy;
			t_atk = 0;
			golpe = 0;
			ant_w = _w;
			lr = false;
			t_head = 0;
			head_atk = 0;
			ant_wx = _wx;
			s_cotovelada = load_sample("../sons/s_cotovelada.wav");
		}
		void show(BITMAP *buffer, BITMAP *img){
			
			cotovelada();
			soco();
			chute();
			header();
			normalize(); 
			
			BITMAP *flip_img = create_bitmap(w, h);
			clear_to_color(flip_img, 0xff00ff);
								
			control();
					                           
			//Flipar player
			masked_blit(img, flip_img, wx, wy, 0, 0, w, h);	
			if(dx == 0) draw_sprite_h_flip(buffer, flip_img, x, y);
			else              draw_sprite(buffer, flip_img, x, y);
		}
		
	private:

		void cotovelada(){
			if(key[KEY_C] && key[KEY_X] && !t_atk && !golpe){
				play_sample(s_cotovelada,255,128,1000,0);
				wy = 516;
				golpe = 3;
				wx = 281; w = 83;
				t_atk = 20;
			}
			if(t_atk == 10 && golpe == 3){
				wx = 385, w = 120;
			}
		}		
						
		void soco(){
			if(key[KEY_C] && !t_atk && !golpe){
				wy = 276;
				golpe = 1;
				if(lr){
					wx = 290;w = 109;
				
				}else{
					wx = 606;w = 106;				
				}				
				t_atk = 10;
			}
			if(t_atk == 5 && golpe == 1){
				
				if(lr){
					wx = 422, w = 173;
				}else{
					wx = 737; w = 173;
				}
				if(!dx) x-=67;
			}
		}
		
		void chute(){
			
			if(key[KEY_Z] && !t_atk && !golpe){
				golpe = 2;
				wy = 516;
				wx = 0; w = 95;
				t_atk = 10;
			}
			if(t_atk == 5 && golpe == 2){
				wx = 109;
				w = 146;
				if(!dx) x-=50;
			}				
		}
		
		void header(){
			if(t_head){
				t_head--;
				if(!key[KEY_LEFT]  && !dx) head_atk = 1;
				if(!key[KEY_RIGHT] &&  dx) head_atk = 2;			
			}
			if(((key[KEY_LEFT] && !dx) || (key[KEY_RIGHT] && dx)) && !golpe){
				if(!t_head){
					head_atk = 0;
					t_head = 10;
				}
				if(t_head && t_head < 5){
					if(head_atk == dx + 1){
						t_head = 0;
						golpe = 4;
						wy = 276;
						wx = 0; w = 98;
						t_atk = 10;
					}else head_atk = 0;
				}
			}
			if(t_atk == 6 && golpe == 4){
				wx = 146; w = 117;
				if(!dx) x-= 50;
			}
			
		}
			
		
		
		
		
		
		
		
				
		
		void normalize(){
			
			if(t_atk) t_atk--;
			if(t_atk == 1){
				wx = 0;	wy = 0;
				w = ant_w;
				if(!dx && golpe == 1) x+=67;
				if(!dx && golpe == 2) x+=50;
				golpe = 0;
				lr = !lr;
			}
			k = false;
			if(key[KEY_Z]) k = true;
		}				
		
		void control(){	
			bool mov = false;
			mov_x = 0;
			
			if(!t_atk){
				if(key[KEY_LEFT]) {
					if(x > 50) x -= 10;
					else mov_x = 2;
					mov = true; dx = 0; wy = 0;	
				}
				if(key[KEY_UP])   {
					if(y > 350) y -= 10;
					mov = true; dy = 0; wy = 1034;	
				}	
				if(key[KEY_RIGHT]){
					if(x < 1000) x += 10;
					else mov_x = 1;
					mov = true; dx = 1; wy = 0;
				}	
				if(key[KEY_DOWN]) {
					if(y < 485) y += 10;
					mov = true; dy = 1; wy = 0;
				}	
				//Animar Player
				if((fr += mov) > 14){fr = 0; wx = ant_wx;}
				wx = (fr/4) * w + ant_wx;
			}
		}
};













