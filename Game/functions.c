#include "GLCD/GLCD.h" 
#include "definitions.h"

int possoEvidenziareGiallo(int direzione);
int possoCancellareGiallo(int direzione);

//il linker fa una magia e me le fa andare
extern struct posizione alleata;
extern struct posizione avversaria;

void cancellaGialloAlleato(){
//cancello quelli vecchi gialli dell alleato
			int i = 0;
				if(possoCancellareGiallo(0)){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i-32, alleata.x*34+30, alleata.y*34+i-32, White);			//giocatore alleato
					};
				};
				if(possoCancellareGiallo(1)){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i+36, alleata.x*34+30, alleata.y*34+i+36, White);			//giocatore alleato
					};
				};
				if(possoCancellareGiallo(2)){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+34+2, alleata.y*34+i+3, alleata.x*34+30+34, alleata.y*34+i+3, White);			//giocatore alleato
					};
				};
				if(possoCancellareGiallo(3)){
					for(i = 0; i<28; i++){											
						LCD_DrawLine(alleata.x*34-34+2, alleata.y*34+i+3, alleata.x*34-34+30, alleata.y*34+i+3, White);			//giocatore alleato
					};
				};
					for(i = 0; i<28; i++){											
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i+3, alleata.x*34+30, alleata.y*34+i+3, White);			//giocatore alleato
					};
};
					
					
void cancellaGialloAvversario(){
//cancello quelle vecchie dell'avverrsario
	int i = 0;
			if(possoCancellareGiallo(0)){
				for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+2, avversaria.y*34+i-32, avversaria.x*34+30, avversaria.y*34+i-32, White);			//giocatore alleato
					};
			};
			if(possoCancellareGiallo(1)){
				for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+2, avversaria.y*34+i+36, avversaria.x*34+30, avversaria.y*34+i+36, White);			//giocatore alleato
					};
			};
			if(possoCancellareGiallo(2)){
				for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+34+2, avversaria.y*34+i+3, avversaria.x*34+30+34, avversaria.y*34+i+3, White);			//giocatore alleato
					};
			};	
			if(possoCancellareGiallo(3)){
				for(i = 0; i<28; i++){											
						LCD_DrawLine(avversaria.x*34-34+2, avversaria.y*34+i+3, avversaria.x*34-34+30, avversaria.y*34+i+3, White);			//giocatore alleato
					};
			};
				//per questo non servono le condizioni
				for(i = 0; i<28; i++){											
						LCD_DrawLine(avversaria.x*34+2, avversaria.y*34+i+3, avversaria.x*34+30, avversaria.y*34+i+3, White);			//giocatore alleato
				};
			
};


void disegnaGialloAlleato(){
					//disegno quelli per l'alleato del prossimo turno
			int i = 0;
				if(possoEvidenziareGiallo(0)){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i-32, alleata.x*34+30, alleata.y*34+i-32, Yellow);			//giocatore alleato
					};
				};
					
					
				if(possoEvidenziareGiallo(1)){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i+36, alleata.x*34+30, alleata.y*34+i+36, Yellow);			//giocatore alleato
					}
				};	
					
				if(possoEvidenziareGiallo(2)){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+34+2, alleata.y*34+i+3, alleata.x*34+30+34, alleata.y*34+i+3, Yellow);			//giocatore alleato
					};
				};
				
				if(possoEvidenziareGiallo(3)){
					for(i = 0; i<28; i++){											
						LCD_DrawLine(alleata.x*34-34+2, alleata.y*34+i+3, alleata.x*34-34+30, alleata.y*34+i+3, Yellow);			//giocatore alleato
					};
				};
};


void disegnaGialloAvversario(){
			//disegna ora quelli dell'avverrsario
			int i = 0;
	
				if(possoEvidenziareGiallo(0)){
					for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+2, avversaria.y*34+i-32, avversaria.x*34+30, avversaria.y*34+i-32, Yellow);			//giocatore alleato
					};
				};	
					
				if(possoEvidenziareGiallo(1)){
					for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+2, avversaria.y*34+i+36, avversaria.x*34+30, avversaria.y*34+i+36, Yellow);			//giocatore alleato
					}
				};	
					
				if(possoEvidenziareGiallo(2)){
					for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+34+2, avversaria.y*34+i+3, avversaria.x*34+30+34, avversaria.y*34+i+3, Yellow);			//giocatore alleato
					};
				};	
				
				if(possoEvidenziareGiallo(3)){
					for(i = 0; i<28; i++){											
						LCD_DrawLine(avversaria.x*34-34+2, avversaria.y*34+i+3, avversaria.x*34-34+30, avversaria.y*34+i+3, Yellow);			//giocatore alleato
					};
				};
};

