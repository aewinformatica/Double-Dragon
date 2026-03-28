
class Enemy{
	private:
		
		int wx, wy, w, h, dx, dy, ant_wx, ant_w, id;
		int t_atk, golpe, t_head, head_atk, fr;		
		bool lr,k;
		Player *alvo;
		
	public:
		int  x, y, mov;		
		
		Enemy(int _id, Player *_alvo, int _wx, int _wy, int _x, int _y, int _w, int _h){
			x = _x;
			y = _y;
			w = _w;
			h = _h;
			mov = 0;
			wy = _wy;
			wx = _wx;
			id = _id;
			t_atk = 0;
			golpe = 0;
			ant_w = _w;
			lr = false;
			t_head = 0;	
			head_atk = 0;
			ant_wx = _wx;				
			alvo = _alvo;		
		}
		void show(BITMAP *buffer, BITMAP *img){	
			
			cotovelada();
			soco();
			chute();
			heading();
			normalize();
						
			BITMAP *flp_img = create_bitmap(w, h);			
			clear_to_color(flp_img, 0xff00ff);
			
			control();
			animar();
			//Flipando personagem	
			masked_blit(img, flp_img, wx, wy, 0, 0, w, h);
			if(dx == 0) draw_sprite_h_flip(buffer, flp_img, x, y);
			else        draw_sprite(buffer, flp_img, x, y);
		}
	private:			
		void cotovelada(){
			if(key[KEY_X] && key[KEY_C] && !t_atk && !k  && !golpe){
				golpe = 3;
				wy = 516;
				wx = 276, w = 83;				
				t_atk = 20;
			}
			if(t_atk == 10 && golpe == 3){
				wx = 385, w = 120;
			} 	
		}			
		
		void soco(){			
			if(key[KEY_C] && !t_atk && !k && !golpe){
				wy = 276;
				golpe = 1;
				if(lr){
					wx = 290, w = 109;
				}else{
					wx = 610, w = 128;	
				}				
				t_atk = 10;
			}
			if(t_atk == 5 && golpe == 1){
				if(lr){
					wx = 416, w = 196;
				}else{
					wx = 740, w = 196;		
				}
				if(!dx) x-= 67;
			}
		}
		void chute(){		
			if(key[KEY_Z] && !t_atk && !k  && !golpe){
				golpe = 2;
				wy = 516;
				wx = 0, w = 95;				
				t_atk = 10;
			}
			if(t_atk == 5 && golpe == 2){
				wx = 109, w = 146;
				if(!dx) x-= 50;
			} 	
		}			
		void heading(){
			if(t_head){
				t_head--;
				if(!key[KEY_LEFT]  && !dx) head_atk = 1;
				if(!key[KEY_RIGHT] &&  dx) head_atk = 2;
			}
			if(((key[KEY_LEFT] && !dx) || (key[KEY_RIGHT] && dx)) && !golpe) {
				if(!t_head) {
					head_atk = 0;
					t_head = 10;
				}
			
				if(t_head && t_head < 5){
					if(head_atk == dx + 1){
						t_head = 0; 
						golpe = 4;
						wy = 276;
						wx = 0, w = 98;				
						t_atk = 10;
					}else head_atk = 0;
				}
			}
			
			if(t_atk == 6 && golpe == 4){
				wx = 146, w = 117;
				if(!dx) x-= 50;
			}
		}			
		void normalize(){
			if(t_atk) t_atk--;			
			if(t_atk == 1){
				wx = 0; wy = 0, w = ant_w;
				if(!dx && golpe == 1) x+= 67;
				if(!dx && golpe == 2) x+= 50;
				lr = !lr;
				golpe = 0;					
			}	
			k = false;
			if(key[KEY_Z] || key[KEY_C] || key[KEY_X]) k = true;
		}		
		void control(){
			mov = 0;
			if(!t_atk){
				//Persegindo alvo
				if(alvo->x < x){
					mov = 3;
					x -= 5;
					dx = 0; wy = 0;
				}
				if(alvo->y < y){
					mov = 4;
					y -= 3;
					dy = 0; wy = 1034;
				}
				if(alvo->x > x){
					mov = 5;
					x += 5;
					dx = 1; wy = 0;
				}
				if(alvo->y > y){
					mov = 6;
					y += 3;
					dy = 1; wy = 0;
				}
			}
			
		}
		void animar(){
			if(!t_atk){
				if((fr+= ((bool)mov)) > 14){fr = 0; wx = ant_wx;}
					wx = (fr/4) * w + ant_wx;
			}
		}
};











