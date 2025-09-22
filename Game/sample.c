/****************************************Copyright (c)****************************************************
**                                      
**                                 http://www.powermcu.com
**
**--------------File Info---------------------------------------------------------------------------------
** File name:               main.c
** Descriptions:            The GLCD application function
**
**--------------------------------------------------------------------------------------------------------
** Created by:              AVRman
** Created date:            2010-11-7
** Version:                 v1.0
** Descriptions:            The original version
**
**--------------------------------------------------------------------------------------------------------
** Modified by:             Paolo Bernardi
** Modified date:           03/01/2020
** Version:                 v2.0
** Descriptions:            basic program for LCD and Touch Panel teaching
**
*********************************************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "LPC17xx.h"
#include "GLCD/GLCD.h" 
//#include "TouchPanel/TouchPanel.h"
#include "timer/timer.h"
#include "button_EXINT/button.h"
#include "RIT/RIT.h"
#include "joystick/joystick.h"

#define SIMULATOR 1

#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)

void disegnaMatrice(void);
void disegnaGialloAvversario(void);
void disegnaGialloAlleato(void);
void cancellaGialloAlleato(void);
void cancellaGialloAvversario(void);
void cancellaMuro(void);
void cambiaGiocatore(void);
void mostraTempoAggiornato(int tempo);
int getMuro(void);
void setMuro(int valore);
int possoEvidenziareGiallo(int direzione);
int possoCancellareGiallo(int direzione);
int possoCancellareMuro(void);
void resetSWCount(void);
int muriAvversario = 8;
int muriAlleato = 8;
void alleatoVince(void);
void avversarioVince(void);
int possoVincere(int y, int x, int player, int copiaMappa[13][13]);
void copiaMappaGioco(void);

int mappa[13][13] = {0};			//mappa tutta a 0
int copiaMappa[13][13] = {0};



struct posizioneMuro{		//muro che sto piazzando
	int x;
	int y;
	int direzione;				//0 = orizzontale, 1 = verticale
};

struct posizione{
	int x; 
	int y;
};

struct move{								//dichiarata extern, la possono vedere anche gli altri files adesso
	char playerId;
	char moveOrientation;			//primi 4 bit per playerMove/wallPlacement, ultimi 4 bit per vertical/horizontal
	char y;
	char x;
};
#endif





extern struct move ultimaMossa;
struct move ultimaMossa = {0, 0, 0, 0};					//playerId, (player move/wall placement)/(vertical/horizontal), y, x
struct posizione alleata = {3, 6};							//setto le 2 struct con le posizioni qua per averle condivise tra tutti
struct posizione avversaria = {3, 0};
struct posizioneMuro posizioneMuro = {0, 0, 0};

int barriereAlleate = 8;
int barriereAvversarie = 8;
int lastJoystickMovement = 0;


int main(void)
{
  SystemInit();  												/* System Initialization (i.e., PLL)  */
	
  LCD_Initialization();							//di sistema
	
  
	//TP_Init();
	BUTTON_init();
	joystick_init();											/* Joystick Initialization            */
	init_RIT(0x004C4B40);									/* RIT Initialization 50 msec       	*/
	enable_RIT();
	//TouchPanel_Calibrate();
	
	LCD_Clear(White);													//setta il colore di tutti i bit in rosso
	
	
	
	
	//GUI_Text(0, 280, (uint8_t *) " touch here : 1 sec to clear  ", Blue, White);									//scrive roba a display (posizione x = 0, y = 280)
	
	//init_timer(0, 0x1312D0 ); 						/* 50ms * 25MHz = 1.25*10^6 = 0x1312D0 */
	//init_timer(0, 0x6108 ); 						  /* 1ms * 25MHz = 25*10^3 = 0x6108 */
	//init_timer(0, 0x4E2 ); 						    /* 500us * 25MHz = 1.25*10^3 = 0x4E2 */
	init_timer(0, 0x004C4B40); 						    /* 50 ms per i tasti*/
	init_timer(1, 0x017D7840);							//1 sec di timer
	//enable_timer(0);
	
	
	
	
	
	GUI_Text(10, 120, (uint8_t *) "PRESS INT0 TO START A MATCH", Blue, White);
	
	
	
	
	
	LPC_SC->PCON |= 0x1;									/* power-down	mode										*/
	LPC_SC->PCON &= ~(0x2);						
	
  while (1)	
  {
		__ASM("wfi");
  }
}




void disegnaMatrice(){					//il display è un 320 x 240
																//5 padding intorno alla matrice
	
	
	int i = 0;	
	char str[2];	
	
	GUI_Text(10, 120, (uint8_t *) "                                ", Blue, White);
	
	//celle di 30 x 30 pixel, devo fare 8 linee
	
	for(i = 0; i<7; i++){
			int j = 0;
			for(j = 0; j<7; j++){
					LCD_DrawLine((j*34)+1, (i*34)+1, ((j)*34)+31, (i*34)+1, Black);			//orizzontali sopra, tengo l'asse y fisso e faccio pezzettini di quello x
					LCD_DrawLine((i*34)+1, (j*34)+1, (i*34)+1, ((j)*34)+31, Black);			//verticali sinistra
				
					LCD_DrawLine((j*34)+1, (i*34)+31, ((j)*34)+31, (i*34)+31, Black);			//orizzontali sotto
					LCD_DrawLine((i*34)+31, (j*34)+1, (i*34)+31, ((j)*34)+31, Black);			//verticali sinistra
			}
			//LCD_DrawLine(10, (i*30)+10, 220, (i*30)+10, Black);			//x1, y1, x2, y2, color

	}
	for(i = 0; i<3; i++){			// quadrati info sotto
			LCD_DrawLine((i*78)+6, 255, (i*78)+76, 255, Black);
			LCD_DrawLine((i*78)+6, 300, (i*78)+76, 300, Black);
		
			LCD_DrawLine((i*78)+6, 255, (i*78)+6, 300, Black);
			LCD_DrawLine((i*78)+76, 255, (i*78)+76, 300, Black);
		
	}		
	
	GUI_Text(9, 260, (uint8_t *) "P1 WALLS", Blue, White);
	GUI_Text(165, 260, (uint8_t *) "P2 WALLS", Red, White);
	
	sprintf(str, "%d", muriAlleato);
	GUI_Text(39, 275, (uint8_t *)str, Blue, White);
	sprintf(str, "%d", muriAvversario);
	GUI_Text(195, 275, (uint8_t *)str, Red, White);
	
	//giocatori allo start
	for(i = 0; i<20; i++){
		LCD_DrawLine(108, 7+i, 128, 7+i, Red);					//giocatore avversario
		LCD_DrawLine(108, 211+i, 128, 211+i, Blue);			//giocatore alleato
	}
		
	ultimaMossa.playerId = 1;					//la setto a 1 cosi è come se avesse appena mosso l'avversario ed è il primo turno del blu
	mappa[12][6] = 1;
	mappa[0][6] = 2;
	disegnaGialloAlleato();
	enable_timer(1);
	LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */			//serve
	reset_RIT();
}
	
void movimento(int mossa){
	char str[2];
 		int i = 0;
		int muro;
		muro = getMuro();
					
 		if(muro == 0){					//se non sto cercando di piazzare un muro
				if(ultimaMossa.playerId == 1){									//muove l'alleato (per ora solo in su)
			
				disegnaGialloAlleato(); 
				switch(mossa){
					case 1:			//su
						
						if(possoEvidenziareGiallo(0) == 1 && alleata.y > 0){
							for(i = 0; i<20; i++){
								LCD_DrawLine(alleata.x*34+6, alleata.y*34+i-27, alleata.x*34+26, alleata.y*34+i-27, Blue);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7, alleata.x*34+26, alleata.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 0;
						}else if(alleata.y > 1 && possoEvidenziareGiallo(0) == 2){				//se possoEvidenziareGiallo =! 0 allora c
							for(i = 0; i<20; i++){
								LCD_DrawLine(alleata.x*34+6, alleata.y*34+i-27-34, alleata.x*34+26, alleata.y*34+i-27-34, Blue);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7, alleata.x*34+26, alleata.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 4;
						};
					break;
						
					case 2:			//giu
						if(possoEvidenziareGiallo(1) == 1 && alleata.y < 6){
							for(i = 0; i<20; i++){
								LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7+34, alleata.x*34+26, alleata.y*34+i+7+34, Blue);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7, alleata.x*34+26, alleata.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 1;
						}else if(alleata.y < 5 && possoEvidenziareGiallo(1) == 2){
							for(i = 0; i<20; i++){
								LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7+34+34, alleata.x*34+26, alleata.y*34+i+7+34+34, Blue);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7, alleata.x*34+26, alleata.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 5;
						};
					break;
						
					case 3:			//destra
						if(possoEvidenziareGiallo(2) == 1 && alleata.x < 6){
							for(i = 0; i<20; i++){
								LCD_DrawLine(alleata.x*34+34+6, alleata.y*34+i+7, alleata.x*34+26+34, alleata.y*34+i+7, Blue);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7, alleata.x*34+26, alleata.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 2;
						}else if(alleata.x < 5 && possoEvidenziareGiallo(2) == 2){
							for(i = 0; i<20; i++){
								LCD_DrawLine(alleata.x*34+34+6+34, alleata.y*34+i+7, alleata.x*34+26+34+34, alleata.y*34+i+7, Blue);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7, alleata.x*34+26, alleata.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 6;
						};
					break;
					
					case 4:			//sinistra
						if(possoEvidenziareGiallo(3) == 1 && alleata.x > 0){
							for(i = 0; i<20; i++){											
								LCD_DrawLine(alleata.x*34-34+6, alleata.y*34+i+7, alleata.x*34-34+26, alleata.y*34+i+7, Blue);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7, alleata.x*34+26, alleata.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 3;
						}else if(alleata.x > 1 && possoEvidenziareGiallo(3) == 2){
							for(i = 0; i<20; i++){											
								LCD_DrawLine(alleata.x*34-34+6-34, alleata.y*34+i+7, alleata.x*34-34+26-34, alleata.y*34+i+7, Blue);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7, alleata.x*34+26, alleata.y*34+i+7, Yellow);			//giocatore alleato
							}
							lastJoystickMovement = 7;
						};
					break;
					
					case 5:			//select?
							if(lastJoystickMovement == 0){
								lastJoystickMovement = 99;
								cancellaGialloAlleato();
								for(i = 0; i<20; i++){
									LCD_DrawLine(alleata.x*34+6, alleata.y*34+i-27, alleata.x*34+26, alleata.y*34+i-27, Blue);			//giocatore alleato
								};
								mappa[alleata.y*2][alleata.x*2] = 0;
								
								alleata.y--;
								ultimaMossa.playerId = 0;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = alleata.x;
								ultimaMossa.y = alleata.y;
								mappa[alleata.y*2][alleata.x*2] = 1;
								disegnaGialloAvversario();
								if(alleata.y == 0){
									alleatoVince();
								}
							}else if(lastJoystickMovement == 1){
								lastJoystickMovement = 99;
								cancellaGialloAlleato();
								for(i = 0; i<20; i++){
									LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7+34, alleata.x*34+26, alleata.y*34+i+7+34, Blue);			//giocatore alleato
								};
								mappa[alleata.y*2][alleata.x*2] = 0;
								alleata.y++;
								ultimaMossa.playerId = 0;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = alleata.x;
								ultimaMossa.y = alleata.y;
								mappa[alleata.y*2][alleata.x*2] = 1;
								disegnaGialloAvversario();
								
							}else if(lastJoystickMovement == 2){
								lastJoystickMovement = 99;
								cancellaGialloAlleato();
								for(i = 0; i<20; i++){
									LCD_DrawLine(alleata.x*34+34+6, alleata.y*34+i+7, alleata.x*34+26+34, alleata.y*34+i+7, Blue);			//giocatore alleato
								};
 								
								mappa[alleata.y*2][alleata.x*2] = 0;
								alleata.x++;
								ultimaMossa.playerId = 0;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = alleata.x;
								ultimaMossa.y = alleata.y;
								mappa[alleata.y*2][alleata.x*2] = 1;
								disegnaGialloAvversario();
								
							}else if(lastJoystickMovement == 3){
								lastJoystickMovement = 99;
								cancellaGialloAlleato();
								for(i = 0; i<20; i++){											
									LCD_DrawLine(alleata.x*34-34+6, alleata.y*34+i+7, alleata.x*34-34+26, alleata.y*34+i+7, Blue);			//giocatore alleato
								};
								mappa[alleata.y*2][alleata.x*2] = 0;
								
								alleata.x--;
								ultimaMossa.playerId = 0;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = alleata.x;
								ultimaMossa.y = alleata.y;
								mappa[alleata.y*2][alleata.x*2] = 1;
								disegnaGialloAvversario();
							}else if(lastJoystickMovement == 4){
								lastJoystickMovement = 99;
								cancellaGialloAlleato();
								for(i = 0; i<20; i++){
									LCD_DrawLine(alleata.x*34+6, alleata.y*34+i-27-34, alleata.x*34+26, alleata.y*34+i-27-34, Blue);			//giocatore alleato
								};
								mappa[alleata.y*2][alleata.x*2] = 0;
								alleata.y--;
								alleata.y--;
								ultimaMossa.playerId = 0;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = alleata.x;
								ultimaMossa.y = alleata.y;
								mappa[alleata.y*2][alleata.x*2] = 1;
								disegnaGialloAvversario();
								if(alleata.y == 0){
									alleatoVince();
								}
							}else if(lastJoystickMovement == 5){
								lastJoystickMovement = 99;
								cancellaGialloAlleato();
								for(i = 0; i<20; i++){
									LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7+34+34, alleata.x*34+26, alleata.y*34+i+7+34+34, Blue);			//giocatore alleato
								};
								mappa[alleata.y*2][alleata.x*2] = 0;
								alleata.y++;
								alleata.y++;
								ultimaMossa.playerId = 0;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = alleata.x;
								ultimaMossa.y = alleata.y;
								mappa[alleata.y*2][alleata.x*2] = 1;
								disegnaGialloAvversario();
								
							}else if(lastJoystickMovement == 6){
								lastJoystickMovement = 99;
								cancellaGialloAlleato();
								for(i = 0; i<20; i++){
									LCD_DrawLine(alleata.x*34+34+6+34, alleata.y*34+i+7, alleata.x*34+26+34, alleata.y*34+i+7+34, Blue);			//giocatore alleato
								};
 								
								mappa[alleata.y*2][alleata.x*2] = 0;
								alleata.x++;
								alleata.x++;
								ultimaMossa.playerId = 0;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = alleata.x;
								ultimaMossa.y = alleata.y;
								mappa[alleata.y*2][alleata.x*2] = 1;
								disegnaGialloAvversario();
								
							}else if(lastJoystickMovement == 7){
								lastJoystickMovement = 99;
								cancellaGialloAlleato();
								for(i = 0; i<20; i++){											
									LCD_DrawLine(alleata.x*34-34+6-34, alleata.y*34+i+7, alleata.x*34-34+26, alleata.y*34+i+7-34, Blue);			//giocatore alleato
								};
								mappa[alleata.y*2][alleata.x*2] = 0;
								alleata.x--;
								alleata.x--;
								ultimaMossa.playerId = 0;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = alleata.x;
								ultimaMossa.y = alleata.y;
								mappa[alleata.y*2][alleata.x*2] = 1;
								disegnaGialloAvversario();
							};
					break;
					}
			}else if(ultimaMossa.playerId == 0){																					//muove l'avversario	
						
					disegnaGialloAvversario();
					switch(mossa){
					case 1:			//su
						if(possoEvidenziareGiallo(0) == 1 && avversaria.y > 0){
							for(i = 0; i<20; i++){
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i-27, avversaria.x*34+26, avversaria.y*34+i-27, Red);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7, avversaria.x*34+26, avversaria.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 0;
 						}else if(avversaria.y > 1 && possoEvidenziareGiallo(0) == 2){
							for(i = 0; i<20; i++){
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i-27-34, avversaria.x*34+26, avversaria.y*34+i-27-34, Red);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7, avversaria.x*34+26, avversaria.y*34+i+7, Yellow);			//giocatore alleato
							}
							lastJoystickMovement = 4;
						};
					break;
						
					case 2:			//giu
						
						if(possoEvidenziareGiallo(1) == 1 && avversaria.y < 6){
							for(i = 0; i<20; i++){
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7+34, avversaria.x*34+26, avversaria.y*34+i+7+34, Red);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7, avversaria.x*34+26, avversaria.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 1;
						}else if(avversaria.y < 5 && possoEvidenziareGiallo(1) == 2){
							for(i = 0; i<20; i++){
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7+34+34, avversaria.x*34+26, avversaria.y*34+i+7+34+34, Red);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7, avversaria.x*34+26, avversaria.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 5;
						};
					break;
						
					case 3:			//destra
						if(possoEvidenziareGiallo(2) == 1 && avversaria.x < 6){
							for(i = 0; i<20; i++){
								LCD_DrawLine(avversaria.x*34+34+6, avversaria.y*34+i+7, avversaria.x*34+26+34, avversaria.y*34+i+7, Red);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7, avversaria.x*34+26, avversaria.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 2;
						}else if(avversaria.x < 5 && possoEvidenziareGiallo(2) == 2){
							for(i = 0; i<20; i++){
								LCD_DrawLine(avversaria.x*34+34+6+34, avversaria.y*34+i+7, avversaria.x*34+26+34+34, avversaria.y*34+i+7, Red);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7, avversaria.x*34+26, avversaria.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 6;
						};
					break;
					
					case 4:			//sinistra
						if(possoEvidenziareGiallo(3) == 1 && avversaria.x > 0){
							for(i = 0; i<20; i++){											
								LCD_DrawLine(avversaria.x*34-34+6, avversaria.y*34+i+7, avversaria.x*34-34+26, avversaria.y*34+i+7, Red);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7, avversaria.x*34+26, avversaria.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 3;
						}else if(avversaria.x > 1 && possoEvidenziareGiallo(3) == 2){
							for(i = 0; i<20; i++){											
								LCD_DrawLine(avversaria.x*34-34+6-34, avversaria.y*34+i+7, avversaria.x*34-34+26-34, avversaria.y*34+i+7, Red);			//giocatore alleato
							};
							for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7, avversaria.x*34+26, avversaria.y*34+i+7, Yellow);			//giocatore alleato
							};
							lastJoystickMovement = 7;
						};
					break;
					
					case 5:			//select?
						if(lastJoystickMovement == 0){
							lastJoystickMovement = 99;
							cancellaGialloAvversario();
							for(i = 0; i<20; i++){
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i-27, avversaria.x*34+26, avversaria.y*34+i-27, Red);			//giocatore alleato
							};
							
							mappa[avversaria.y*2][avversaria.x*2] = 0;
								avversaria.y--;
								ultimaMossa.playerId = 1;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = avversaria.x;
								ultimaMossa.y = avversaria.y;
								mappa[avversaria.y*2][avversaria.x*2] = 2;
 								disegnaGialloAlleato();
							//printf("avversario in su \n");
							
						}else if(lastJoystickMovement == 1){
							lastJoystickMovement = 99;
							cancellaGialloAvversario();
							for(i = 0; i<20; i++){
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7+34, avversaria.x*34+26, avversaria.y*34+i+7+34, Red);			//giocatore alleato
							};
							
							mappa[avversaria.y*2][avversaria.x*2] = 0;
								avversaria.y++;
								ultimaMossa.playerId = 1;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = avversaria.x;
								ultimaMossa.y = avversaria.y;
							mappa[avversaria.y*2][avversaria.x*2] = 2;
							disegnaGialloAlleato();
							if(avversaria.y == 6){
								avversarioVince();
							};
						}else if(lastJoystickMovement == 2){
							lastJoystickMovement = 99;
							cancellaGialloAvversario();
							for(i = 0; i<20; i++){
								LCD_DrawLine(avversaria.x*34+34+6, avversaria.y*34+i+7, avversaria.x*34+26+34, avversaria.y*34+i+7, Red);			//giocatore alleato
							};
							
							mappa[avversaria.y*2][avversaria.x*2] = 0;
								avversaria.x++;
								ultimaMossa.playerId = 1;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = avversaria.x;
								ultimaMossa.y = avversaria.y;
							mappa[avversaria.y*2][avversaria.x*2] = 2;
							disegnaGialloAlleato();
						}else if(lastJoystickMovement == 3){
							lastJoystickMovement = 99;
							cancellaGialloAvversario();
							for(i = 0; i<20; i++){											
								LCD_DrawLine(avversaria.x*34-34+6, avversaria.y*34+i+7, avversaria.x*34-34+26, avversaria.y*34+i+7, Red);			//giocatore alleato
							};
							
							mappa[avversaria.y*2][avversaria.x*2] = 0;
								avversaria.x--;
								ultimaMossa.playerId = 1;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = avversaria.x;
								ultimaMossa.y = avversaria.y;
							mappa[avversaria.y*2][avversaria.x*2] = 2;
							disegnaGialloAlleato();
						}else if(lastJoystickMovement == 4){
							lastJoystickMovement = 99;
							cancellaGialloAvversario();
							for(i = 0; i<20; i++){
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i-27-34, avversaria.x*34+26, avversaria.y*34+i-27-34, Red);			//giocatore alleato
							};
							
							mappa[avversaria.y*2][avversaria.x*2] = 0;
								avversaria.y--;
								avversaria.y--;
								ultimaMossa.playerId = 1;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = avversaria.x;
								ultimaMossa.y = avversaria.y;
								mappa[avversaria.y*2][avversaria.x*2] = 2;
								disegnaGialloAlleato();
							//printf("avversario in su \n");
							
						}else if(lastJoystickMovement == 5){
							lastJoystickMovement = 99;
							cancellaGialloAvversario();
							for(i = 0; i<20; i++){
								LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7+34+34, avversaria.x*34+26, avversaria.y*34+i+7+34+34, Red);			//giocatore alleato
							};
							
							mappa[avversaria.y*2][avversaria.x*2] = 0;
								avversaria.y++;
								avversaria.y++;
								ultimaMossa.playerId = 1;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = avversaria.x;
								ultimaMossa.y = avversaria.y;
							mappa[avversaria.y*2][avversaria.x*2] = 2;
							disegnaGialloAlleato();
							if(avversaria.y == 6){
								avversarioVince();
							};
						}else if(lastJoystickMovement == 6){
							lastJoystickMovement = 99;
							cancellaGialloAvversario();
							for(i = 0; i<20; i++){
								LCD_DrawLine(avversaria.x*34+34+6+34, avversaria.y*34+i+7, avversaria.x*34+26+34+34, avversaria.y*34+i+7, Red);			//giocatore alleato
							};
							
							mappa[avversaria.y*2][avversaria.x*2] = 0;
								avversaria.x++;
								avversaria.x++;
								ultimaMossa.playerId = 1;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = avversaria.x;
								ultimaMossa.y = avversaria.y;
							mappa[avversaria.y*2][avversaria.x*2] = 2;
							disegnaGialloAlleato();
						}else if(lastJoystickMovement == 7){
							lastJoystickMovement = 99;
							cancellaGialloAvversario();
							for(i = 0; i<20; i++){											
								LCD_DrawLine(avversaria.x*34-34+6-34, avversaria.y*34+i+7, avversaria.x*34-34+26-34, avversaria.y*34+i+7, Red);			//giocatore alleato
							};
							
							mappa[avversaria.y*2][avversaria.x*2] = 0;
								avversaria.x--;
								avversaria.x--;
								ultimaMossa.playerId = 1;
								disable_timer(1);
								reset_timer(1);
								resetSWCount();
								GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
								enable_timer(1);
								ultimaMossa.moveOrientation = 0;				//muovo il giocatore, tutto a 0
								ultimaMossa.x = avversaria.x;
								ultimaMossa.y = avversaria.y;
							mappa[avversaria.y*2][avversaria.x*2] = 2;
							disegnaGialloAlleato();
						}
					break;
				}
			}
			
		
		}else{					//sto cercando di piazzare un muro
			
				switch(mossa){
					
							case 1:			//su
								if(posizioneMuro.direzione == 0 && posizioneMuro.y > 1){
									cancellaMuro();
									for(i = 0; i<3; i++){
										LCD_DrawLine((posizioneMuro.x/2)*34+1, (posizioneMuro.y+1)/2*34-2-34+i, (posizioneMuro.x/2)*34+65, (posizioneMuro.y+1)/2*34-34-2+i, Red);
									};
									posizioneMuro.y = posizioneMuro.y-2;
								}else if(posizioneMuro.direzione == 1 && posizioneMuro.y > 0){
									cancellaMuro();
									for(i = 0; i<3; i++){
										LCD_DrawLine((posizioneMuro.x+1)/2*34-2+i, (posizioneMuro.y)/2*34+1-34, (posizioneMuro.x+1)/2*34-2+i, (posizioneMuro.y)/2*34-34+1+64, Red);
									};
									posizioneMuro.y = posizioneMuro.y-2;
								};
							break;
														
							case 2:			//giu
								if(posizioneMuro.direzione == 0 && posizioneMuro.y < 11){
									cancellaMuro();
									for(i = 0; i<3; i++){
										LCD_DrawLine((posizioneMuro.x/2)*34+1, (posizioneMuro.y+1)/2*34-2+34+i, (posizioneMuro.x/2)*34+65, (posizioneMuro.y+1)/2*34+34-2+i, Red);
									};	
									posizioneMuro.y = posizioneMuro.y +2;
								}else if(posizioneMuro.direzione == 1 && posizioneMuro.y < 10){
									cancellaMuro();
									for(i = 0; i<3; i++){
										LCD_DrawLine((posizioneMuro.x+1)/2*34-2+i, (posizioneMuro.y)/2*34+1+34, (posizioneMuro.x+1)/2*34+i-2, (posizioneMuro.y)/2*34+34+1+64, Red);
									};
									posizioneMuro.y = posizioneMuro.y +2;
								};	
									
							break;
							
							case 3:			//destra
								if(posizioneMuro.direzione == 0 && posizioneMuro.x < 10){
									cancellaMuro();
									for(i = 0; i<3; i++){
										LCD_DrawLine((posizioneMuro.x/2)*34+1+34, (posizioneMuro.y+1)/2*34-2+i, (posizioneMuro.x/2)*34+65+34, (posizioneMuro.y+1)/2*34-2+i, Red);
									};		
									posizioneMuro.x = posizioneMuro.x +2;
								}else if(posizioneMuro.direzione == 1 && posizioneMuro.x < 11){
									cancellaMuro();
									for(i = 0; i<3; i++){
										LCD_DrawLine((posizioneMuro.x+1)/2*34+34-2+i, (posizioneMuro.y)/2*34+1, (posizioneMuro.x+1)/2*34+34-2+i, (posizioneMuro.y)/2*34+1+64, Red);
									};
									posizioneMuro.x = posizioneMuro.x +2;
								};	
							break;
							
							case 4:			//sinistra
 								if(posizioneMuro.direzione == 0 && posizioneMuro.y > 0){
									cancellaMuro();
									for(i = 0; i<3; i++){
										LCD_DrawLine((posizioneMuro.x/2)*34+1-34, (posizioneMuro.y+1)/2*34-2+i, (posizioneMuro.x/2)*34+65-34, (posizioneMuro.y+1)/2*34-2+i, Red);
									};	
									posizioneMuro.x = posizioneMuro.x-2;
								}else if(posizioneMuro.direzione == 1 && posizioneMuro.x > 1){
									cancellaMuro();
									for(i = 0; i<3; i++){
										LCD_DrawLine((posizioneMuro.x+1)/2*34-34-2+i, (posizioneMuro.y)/2*34+1, (posizioneMuro.x+1)/2*34-34+i-2, (posizioneMuro.y)/2*34+1+64, Red);
									};
									posizioneMuro.x = posizioneMuro.x-2;
								};
							break;
									//direzione orizzontale
						
					
					
					case 5:			//select
							if(posizioneMuro.direzione == 0 && possoCancellareMuro() == 0){		//orizzontale e non ci sono altri muri dove lo sto mettendo
								lastJoystickMovement = 99;
								mappa[posizioneMuro.y][posizioneMuro.x] = 3;
								mappa[posizioneMuro.y][posizioneMuro.x+1] = 3;
								mappa[posizioneMuro.y][posizioneMuro.x+2] = 3;
								
								copiaMappaGioco();
								if(possoVincere(alleata.y*2, alleata.x*2, 1, copiaMappa)/* && possoVincere(avversaria.y*2, avversaria.x*2, 0, copiaMappa)*/){			//ok
									if(ultimaMossa.playerId == 0){		//avversario
										muriAlleato--;
										cancellaGialloAvversario();
										ultimaMossa.playerId = 1;
										ultimaMossa.moveOrientation = 17;
										ultimaMossa.y = posizioneMuro.y;
										ultimaMossa.x = posizioneMuro.x+1;
										disable_timer(1);
										reset_timer(1);
										resetSWCount();
										GUI_Text(115, 260, (uint8_t *)"  ", Red, White);
										enable_timer(1);
										sprintf(str, "%d", muriAlleato);
										GUI_Text(195, 275, (uint8_t *)str, Red, White);
										disegnaGialloAlleato();
										for(i = 0; i<20; i++){
											LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7, avversaria.x*34+26, avversaria.y*34+i+7, Red);			//ridisegno giocatore avversario
										};
									}else{		//alleato
										cancellaGialloAlleato();
										muriAvversario--;
										ultimaMossa.playerId = 0;
										ultimaMossa.moveOrientation = 17;
										ultimaMossa.y = posizioneMuro.y;
										ultimaMossa.x = posizioneMuro.x+1;
										disable_timer(1);
										reset_timer(1);
										resetSWCount();
										GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
										enable_timer(1);
										sprintf(str, "%d", muriAvversario);
										GUI_Text(39, 275, (uint8_t *)str, Blue, White);
										disegnaGialloAvversario();
										
										for(i = 0; i<20; i++){
											LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7, alleata.x*34+26, alleata.y*34+i+7, Blue);			//ridisegno giocatore alleato
										};
									};
									setMuro(0);					//se ho piazzato il muro setto muro di IRQBUTTON a 0 visto che cambia il giocatore
								}else{			//non ok
									mappa[posizioneMuro.y][posizioneMuro.x] = 0;
									mappa[posizioneMuro.y][posizioneMuro.x+1] = 0;
									mappa[posizioneMuro.y][posizioneMuro.x+2] = 0;
									cancellaMuro();
									piazzaMuroBase();
								}
							}else if(posizioneMuro.direzione == 1 && possoCancellareMuro() == 0){															//verticale	 e non ci sono muri dove lo sto mettendo
								lastJoystickMovement = 99;
								mappa[posizioneMuro.y][posizioneMuro.x] = 3;
								mappa[posizioneMuro.y+1][posizioneMuro.x] = 3;
								mappa[posizioneMuro.y+2][posizioneMuro.x] = 3;
								
								copiaMappaGioco();
								if(possoVincere(alleata.y*2, alleata.x*2, 1, copiaMappa)/* && possoVincere(avversaria.y*2, avversaria.x*2, 0, copiaMappa)*/){			//ok
									if(ultimaMossa.playerId == 0){		//avversario
										muriAlleato--;
										cancellaGialloAvversario();
										ultimaMossa.playerId = 1;
										ultimaMossa.moveOrientation = 16;
										ultimaMossa.y = posizioneMuro.y+1;
										ultimaMossa.x = posizioneMuro.x;
										disable_timer(1);
										reset_timer(1);
										resetSWCount();
										GUI_Text(115, 260, (uint8_t *)"  ", Red, White);
										enable_timer(1);
										sprintf(str, "%d", muriAlleato);
										GUI_Text(195, 275, (uint8_t *)str, Red, White);
										disegnaGialloAlleato();
										for(i = 0; i<20; i++){
											LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7, avversaria.x*34+26, avversaria.y*34+i+7, Red);			//ridisegno giocatore avversario
										};
									}else{
										cancellaGialloAlleato();
										muriAvversario--;
										ultimaMossa.playerId = 0;
										ultimaMossa.moveOrientation = 16;
										ultimaMossa.y = posizioneMuro.y+1;
										ultimaMossa.x = posizioneMuro.x;
										disable_timer(1);
										reset_timer(1);
										resetSWCount();
										GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
										enable_timer(1);
										sprintf(str, "%d", muriAvversario);
										GUI_Text(39, 275, (uint8_t *)str, Blue, White);
										disegnaGialloAvversario();
										
										for(i = 0; i<20; i++){
											LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7, alleata.x*34+26, alleata.y*34+i+7, Blue);			//ridisegno giocatore alleato
										};
									};
									setMuro(0);					//se ho piazzato il muro setto muro di IRQBUTTON a 0 visto che cambia il giocatore
								}else{			//non ok
									mappa[posizioneMuro.y][posizioneMuro.x] = 0;
									mappa[posizioneMuro.y+1][posizioneMuro.x] = 0;
									mappa[posizioneMuro.y+2][posizioneMuro.x] = 0;
									cancellaMuro();
									piazzaMuroBase();
								}
								
								
							};
							
							
							
							
					break;
						//forse gli aggiungo un case con la rotazione
					
					case 6:
						if(posizioneMuro.direzione == 0){		//muro orizzontale, lo metto in verticale
							
							for(i = 0; i<3; i++){
								LCD_DrawLine((posizioneMuro.x/2)*34+1, (posizioneMuro.y+1)/2*34-2+i, (posizioneMuro.x/2)*34+65, (posizioneMuro.y+1)/2*34-2+i, White);
							};
							posizioneMuro.direzione = 1;
							posizioneMuro.x++;
							posizioneMuro.y--;
							for(i = 0; i<3; i++){
								LCD_DrawLine((posizioneMuro.x+1)/2*34-2+i, (posizioneMuro.y)/2*34+1, (posizioneMuro.x+1)/2*34-2+i, (posizioneMuro.y)/2*34+1+64, Red);
							};
							
						}else{															//muro in verticale, lo metto in orizzontale
							for(i = 0; i<3; i++){
										LCD_DrawLine((posizioneMuro.x+1)/2*34-2+i, (posizioneMuro.y/2)*34+1, (posizioneMuro.x+1)/2*34+i-2, (posizioneMuro.y/2)*34+1+64, White);
									};				
							posizioneMuro.direzione = 0;
							posizioneMuro.x--;
							posizioneMuro.y++;
							for(i = 0; i<3; i++){
								LCD_DrawLine((posizioneMuro.x/2)*34+1, (posizioneMuro.y+1)/2*34-2+i, (posizioneMuro.x/2)*34+65, (posizioneMuro.y+1)/2*34-2+i, Red);
							};
						};
					break;
				};	
			
		};
	
		
		
		
	LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */			//serve
	reset_RIT();
	//return;
};

void piazzaMuroBase(){
	int i = 0;
	if((ultimaMossa.playerId == 0 && muriAlleato > 0) || (ultimaMossa.playerId == 1 && muriAvversario > 0)){
		for(i = 0; i<3; i++){
				LCD_DrawLine(103, 100+i, 167, 100+i, Red);					//disegno base del muro
			};
		
		posizioneMuro.x = 6;
		posizioneMuro.y = 5;
		posizioneMuro.direzione = 0;
	}else{
		GUI_Text(0, 305, (uint8_t *)"No walls available, move token", Black, White);
		setMuro(0);
		GUI_Text(0, 305, (uint8_t *)"                               ", Black, White);
	};
	
	LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */			//serve
	reset_RIT();
	return;
};

void cancellaMuro(){
	
	int j = 0;
	if(posizioneMuro.direzione == 0){
		if(possoCancellareMuro() == 0){//posso cancellare tutto
			for(j = 0; j<3; j++){
				LCD_DrawLine((posizioneMuro.x/2)*34+1, (posizioneMuro.y+1)/2*34+j-2, (posizioneMuro.x/2)*34+65 , (posizioneMuro.y+1)/2*34+j-2, White);
			};
		}else if (possoCancellareMuro() == 1){//cancello la prima metà (primi 34)
			for(j = 0; j<3; j++){
				LCD_DrawLine((posizioneMuro.x/2)*34+1, (posizioneMuro.y+1)/2*34+j-2, (posizioneMuro.x/2)*34+35 , (posizioneMuro.y+1)/2*34+j-2, White);
			};
		}else if(possoCancellareMuro() == 2){//cancello la seconda meta (ultimi 34)
			for(j = 0; j<3; j++){
				LCD_DrawLine((posizioneMuro.x/2)*34+1+30, (posizioneMuro.y+1)/2*34+j-2, (posizioneMuro.x/2)*34+65 , (posizioneMuro.y+1)/2*34+j-2, White);
			};
		}else if(possoCancellareMuro() == 3){//non posso cancellare nulla
			//do nothing
		}else if(possoCancellareMuro() == 4){//2 muri diversi con bianco in mezzo, cancello solo il bianco in mezzo
			for(j = 0; j<3; j++){
				LCD_DrawLine((posizioneMuro.x/2)*34+1+30, (posizioneMuro.y+1)/2*34+j-2, (posizioneMuro.x/2)*34+35 , (posizioneMuro.y+1)/2*34+j-2, White);
			};
		}else if(possoCancellareMuro() == 5){		//lascio il pezzo in mezzo
			for(j = 0; j<3; j++){
				LCD_DrawLine((posizioneMuro.x/2)*34+1, (posizioneMuro.y+1)/2*34+j-2, (posizioneMuro.x/2)*34+31 , (posizioneMuro.y+1)/2*34+j-2, White);
			};
			for(j = 0; j<3; j++){
				LCD_DrawLine((posizioneMuro.x/2)*34+1+34, (posizioneMuro.y+1)/2*34+j-2, (posizioneMuro.x/2)*34+65 , (posizioneMuro.y+1)/2*34+j-2, White);
			};
		};
		
	}else{
		if(possoCancellareMuro() == 0){//posso cancellare tutto
			for(j = 0; j<3; j++){
				LCD_DrawLine((posizioneMuro.x+1)/2*34-2+j, (posizioneMuro.y)/2*34+1, (posizioneMuro.x+1)/2*34+j-2, (posizioneMuro.y)/2*34+1+64, White);
			};
		}else if (possoCancellareMuro() == 1){//cancello la prima metà
			for(j = 0; j<3; j++){
				LCD_DrawLine((posizioneMuro.x+1)/2*34-2+j, (posizioneMuro.y)/2*34+1, (posizioneMuro.x+1)/2*34+j-2, (posizioneMuro.y)/2*34+1+34, White);
			};
		}else if(possoCancellareMuro() == 2){//cancello la seconda meta
			for(j = 0; j<3; j++){
				LCD_DrawLine((posizioneMuro.x+1)/2*34-2+j, (posizioneMuro.y)/2*34+1+30, (posizioneMuro.x+1)/2*34+j-2, (posizioneMuro.y)/2*34+1+64, White);
			};
		}else if(possoCancellareMuro() == 3){//non posso cancellare nulla
			//do nothing
		}else if(possoCancellareMuro() == 4){//2 muri diversi con bianco in mezzo, cancello solo il bianco in mezzo
			for(j = 0; j<3; j++){
				LCD_DrawLine((posizioneMuro.x+1)/2*34-2+j, (posizioneMuro.y)/2*34+1+30, (posizioneMuro.x+1)/2*34+j-2, (posizioneMuro.y)/2*34+1+34, White);
			};
		}else if(possoCancellareMuro() == 5){
			for(j = 0; j<3; j++){
				LCD_DrawLine((posizioneMuro.x+1)/2*34-2+j, (posizioneMuro.y)/2*34+1, (posizioneMuro.x+1)/2*34+j-2, (posizioneMuro.y)/2*34+1+30, White);
			};
			for(j = 0; j<3; j++){
				LCD_DrawLine((posizioneMuro.x+1)/2*34-2+j, (posizioneMuro.y)/2*34+1+34, (posizioneMuro.x+1)/2*34+j-2, (posizioneMuro.y)/2*34+1+64, White);
			};
		};
		
	};
		
	LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */			//serve
	reset_RIT();
	return;
};

int possoCancellareMuro(){						//questa cancellazione si riferisce alla cancellazione del muro quando sto spostando il muro
																			//cosa fare se ne posso cancellare solo metà?
																			//0 = lo posso cancellare tutto, 1 = cancello la prima metà, 2 = cancello la seconda metà, 3 = non posso cancellarlo
	
	if(posizioneMuro.direzione == 0){
		if(mappa[posizioneMuro.y][posizioneMuro.x] == 0 && mappa[posizioneMuro.y][posizioneMuro.x+1] == 0 && mappa[posizioneMuro.y][posizioneMuro.x+2] == 0){
				return 0;  //posso cancellare tutto
		}else if(mappa[posizioneMuro.y][posizioneMuro.x] == 3 && mappa[posizioneMuro.y][posizioneMuro.x+1] == 3 && mappa[posizioneMuro.y][posizioneMuro.x+2] == 3){
				return 3;		//non posso cancellare nulla
		}else if(mappa[posizioneMuro.y][posizioneMuro.x] == 3 && mappa[posizioneMuro.y][posizioneMuro.x+1] == 0 && mappa[posizioneMuro.y][posizioneMuro.x+2] == 0){
				return 2;		//cancello la seconda meta
		}else if(mappa[posizioneMuro.y][posizioneMuro.x] == 0 && mappa[posizioneMuro.y][posizioneMuro.x+1] == 0 && mappa[posizioneMuro.y][posizioneMuro.x+2] == 3){
				return 1;		//cancello la prima metà
		}else if(mappa[posizioneMuro.y][posizioneMuro.x] == 3 && mappa[posizioneMuro.y][posizioneMuro.x+1] == 0 && mappa[posizioneMuro.y][posizioneMuro.x+2] == 3){
				return 4;		//2 muri diversi con bianco in mezzo, cancello solo il bianco in mezzo
		}else{		//cancello solo il bianco in mezzo
			return 5;
		};
	}else{
		if(mappa[posizioneMuro.y][posizioneMuro.x] == 0 && mappa[posizioneMuro.y+1][posizioneMuro.x] == 0 && mappa[posizioneMuro.y+2][posizioneMuro.x] == 0){
				return 0;  //posso cancellare tutto
		}else if(mappa[posizioneMuro.y][posizioneMuro.x] == 3 && mappa[posizioneMuro.y+1][posizioneMuro.x] == 3 && mappa[posizioneMuro.y+2][posizioneMuro.x] == 3){
				return 3;		//non posso cancellare nulla
		}else if(mappa[posizioneMuro.y][posizioneMuro.x] == 3 && mappa[posizioneMuro.y+1][posizioneMuro.x] == 0 && mappa[posizioneMuro.y+2][posizioneMuro.x] == 0){
				return 2;		//cancello la seconda meta
		}else if(mappa[posizioneMuro.y][posizioneMuro.x] == 0 && mappa[posizioneMuro.y+1][posizioneMuro.x] == 0 && mappa[posizioneMuro.y+2][posizioneMuro.x] == 3){
				return 1;		//cancello la prima metà
		}else if(mappa[posizioneMuro.y][posizioneMuro.x] == 3 && mappa[posizioneMuro.y+1][posizioneMuro.x] == 0 && mappa[posizioneMuro.y+2][posizioneMuro.x] == 3){
				return 4;		//2 muri diversi con bianco in mezzo, cancello solo il bianco in mezzo
		}else{
			return 5;
		}
	};
	//return 1;
};

int possoPiazzareMuro(){
	//possoPiazzare il muro solo se non c e un altro muro in una qualunque delle celle che il muro deve occupare (tutte e 3)
	if(posizioneMuro.direzione == 0){
		if(mappa[posizioneMuro.y][posizioneMuro.x] == 3 || mappa[posizioneMuro.y][posizioneMuro.x+1] == 3 || mappa[posizioneMuro.y][posizioneMuro.x+2] == 3)
			return 0;
	}else{		//il muro è in verticale
		if(mappa[posizioneMuro.y][posizioneMuro.x] == 3 || mappa[posizioneMuro.y+1][posizioneMuro.x] == 3 || mappa[posizioneMuro.y+2][posizioneMuro.x] == 3)
			return 0;
	};
	return 1;
};

int possoCancellareGiallo(int direzione){						//posso cancellare il giallo solo se la cella è vuota
	int i = 0;
	if(direzione == 0){
		if(ultimaMossa.playerId == 1){									//alleato ha appena finito il turno e aggiornato playerId a 0, cancello il suo giallo
			if(mappa[alleata.y*2-2][alleata.x*2] == 0){
				return 0;
			}else{		//se non è = 0 allora c'è l'avversario, cancello 2 piu in alto
				for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i-32-34, alleata.x*34+30, alleata.y*34+i-32-34, White);			//giocatore alleato
					};
			}
			
		}else{
			if(mappa[avversaria.y*2-2][avversaria.x*2] == 0){
				return 0;
			}else{
				for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+2, avversaria.y*34+i-32-34, avversaria.x*34+30, avversaria.y*34+i-32-34, White);			//giocatore alleato
					};
			}
		}
	}else if(direzione == 1){
		if(ultimaMossa.playerId == 1){									
			if(mappa[alleata.y*2+2][alleata.x*2] == 0){
				return 0;
			}else{
				for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i+36+34, alleata.x*34+30, alleata.y*34+i+36+34, White);			//giocatore alleato
					};
			}
		}else{
			if(mappa[avversaria.y*2+2][avversaria.x*2] == 0){
				return 0;
			}else{
				for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+2, avversaria.y*34+i+36+34, avversaria.x*34+30, avversaria.y*34+i+36+34, White);			//giocatore alleato
					};
			}
		}
	}else if(direzione == 2){
		if(ultimaMossa.playerId == 1){									
			if(mappa[alleata.y*2][alleata.x*2+2] == 0){
				return 0;
			}else{
				for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+34+2+34, alleata.y*34+i+3, alleata.x*34+30+34, alleata.y*34+i+3+34, White);			//giocatore alleato
					};
			}
		}else{
			if(mappa[avversaria.y*2][avversaria.x*2+2] == 0){
				return 0;
			}else{
				for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+34+2+34, avversaria.y*34+i+3, avversaria.x*34+30+34+34, avversaria.y*34+i+3, White);			//giocatore alleato
					};
			}
		}
	}else{
		if(ultimaMossa.playerId == 1){									
			if(mappa[alleata.y*2][alleata.x*2-2] == 0){
				return 0;
			}else{
				for(i = 0; i<28; i++){											
						LCD_DrawLine(alleata.x*34-34+2-34, alleata.y*34+i+3, alleata.x*34-34+30-34, alleata.y*34+i+3, White);			//giocatore alleato
					};
			}
		}else{
			if(mappa[avversaria.y*2][avversaria.x*2-2] == 0){
				return 0;
			}else{
				for(i = 0; i<28; i++){											
						LCD_DrawLine(avversaria.x*34-34+2-34, avversaria.y*34+i+3, avversaria.x*34-34+30-34, avversaria.y*34+i+3, White);			//giocatore alleato
					};
			}
		}
	};
	return 1;
};



 int possoEvidenziareGiallo(int direzione){ 		//se non c e un muro nella direzione del caso allora posso
	 int i = 0;
  	if(direzione == 0){		//su
		//controllo sulla mappa su se c'è un muro (aka mappa[][] == 3)
		if(ultimaMossa.playerId == 1){									//alleato
			if(mappa[alleata.y*2-1][alleata.x*2] == 3 || mappa[alleata.y*2-2][alleata.x*2] != 0){
				if(mappa[alleata.y*2-3][alleata.x*2] != 3 && mappa[alleata.y*2-4][alleata.x*2] == 0 && alleata.y > 1 && mappa[alleata.y*2-1][alleata.x*2] != 3){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i-32-34, alleata.x*34+30, alleata.y*34+i-32-34, Yellow);			//disegno quello sotto di 2
					};
					return 2;
				};
					
				return 0;
			}
		}else{
			if(mappa[avversaria.y*2-1][avversaria.x*2] == 3 || mappa[avversaria.y*2-2][avversaria.x*2] != 0){
				if(mappa[avversaria.y*2-3][avversaria.x*2] != 3 && mappa[avversaria.y*2-4][avversaria.x*2] == 0 && avversaria.y > 1 && mappa[avversaria.y*2-1][avversaria.x*2] != 3){
					for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+2, avversaria.y*34+i-32-34, avversaria.x*34+30, avversaria.y*34+i-32-34, Yellow);			//disegno quello sotto di 2
					};
					return 2;
				};
				return 0;
			}
		};
	}else if(direzione == 1){		//giu
		if(ultimaMossa.playerId == 1){									//alleato
			if(mappa[alleata.y*2+1][alleata.x*2] == 3 || mappa[alleata.y*2+2][alleata.x*2] != 0){
				if(mappa[alleata.y*2+3][alleata.x*2] != 3 && mappa[alleata.y*2+4][alleata.x*2] == 0 && alleata.y < 5 && mappa[alleata.y*2+1][alleata.x*2] != 3){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i+36+34, alleata.x*34+30, alleata.y*34+i+36+34, Yellow);			//giocatore alleato
					}
					return 2;
				}
				return 0;
			}
		}else{
			if(mappa[avversaria.y*2+1][avversaria.x*2] == 3 || mappa[avversaria.y*2+2][avversaria.x*2] != 0){
				if(mappa[avversaria.y*2+3][avversaria.x*2] != 3 && mappa[avversaria.y*2+4][avversaria.x*2] == 0 && avversaria.y < 5 && mappa[avversaria.y*2+1][avversaria.x*2] != 3){
					for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+2, avversaria.y*34+i+36+34, avversaria.x*34+30, avversaria.y*34+i+36+34, Yellow);			//giocatore alleato
					}
					return 2;
				}
				return 0;
			}
		};
	}else if(direzione == 2){		//destra
		if(ultimaMossa.playerId == 1){									//alleato
			if(mappa[alleata.y*2][alleata.x*2+1] == 3 || mappa[alleata.y*2][alleata.x*2+2] != 0){
				if(mappa[alleata.y*2][alleata.x*2+1] != 3 && mappa[alleata.y*2][alleata.x*2+2] == 0 && alleata.x < 5 && mappa[alleata.y*2][alleata.x*2+1] != 3){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+34+34+2, alleata.y*34+i+3, alleata.x*34+30+34+34, alleata.y*34+i+3, Yellow);			//giocatore alleato
					};
					return 2;
				}
				return 0;
			}
		}else{
			if(mappa[avversaria.y*2][avversaria.x*2+1] == 3 || mappa[avversaria.y*2][avversaria.x*2+2] != 0){
				if(mappa[avversaria.y*2][avversaria.x*2+3] != 3 && mappa[avversaria.y*2][avversaria.x*2+4] == 0 && avversaria.x < 5 && mappa[avversaria.y*2][avversaria.x*2+1] != 3){
					for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+34+34+2, avversaria.y*34+i+3, avversaria.x*34+30+34+34, avversaria.y*34+i+3, Yellow);			//giocatore alleato
					};
					return 2;
				}
				return 0;
			}
		};
	}else if(direzione == 3){				//sinistra
		if(ultimaMossa.playerId == 1){									//alleato deve ancora muovere
			if(mappa[alleata.y*2][alleata.x*2-1] == 3 || mappa[alleata.y*2][alleata.x*2-2] != 0){
				if(mappa[alleata.y*2][alleata.x*2-3] != 3 && mappa[alleata.y*2][alleata.x*2-4] == 0 && alleata.x > 1 && mappa[alleata.y*2][alleata.x*2-1] != 3){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34-34+2-34, alleata.y*34+i+3, alleata.x*34-34+30-34, alleata.y*34+i+3, Yellow);			//giocatore alleato
					};
					return 2;
				}
				return 0;
			}
		}else{
			if(mappa[avversaria.y*2][avversaria.x*2-1] == 3 || mappa[avversaria.y*2][avversaria.x*2-2] != 0){
				if(mappa[avversaria.y*2][avversaria.x*2-3] != 3 && mappa[avversaria.y*2][avversaria.x*2-4] == 0 && avversaria.x > 1 && mappa[avversaria.y*2][avversaria.x*2-1] != 3){
					for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34-34+2-34, avversaria.y*34+i+3, avversaria.x*34-34+30-34, avversaria.y*34+i+3, Yellow);			//giocatore alleato
					};
					return 2;
				}
				return 0;
			}
		};
	};
	
	//se arrivo fino a qua allora posso piazzarlo
	return 1;
};



void cancellaGialloAlleato(){
//cancello quelli vecchi gialli dell alleato
			int i = 0;
			if(alleata.y >0){
				if(possoCancellareGiallo(0) == 0){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i-32, alleata.x*34+30, alleata.y*34+i-32, White);			//giocatore alleato
					};
				};
			};
			if(alleata.y <6){
				if(possoCancellareGiallo(1) == 0){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i+36, alleata.x*34+30, alleata.y*34+i+36, White);			//giocatore alleato
					};
				};
			};
			if(alleata.x <6){
				if(possoCancellareGiallo(2) == 0){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+34+2, alleata.y*34+i+3, alleata.x*34+30+34, alleata.y*34+i+3, White);			//giocatore alleato
					};
				};
			};
			if(alleata.x >0){
				if(possoCancellareGiallo(3) == 0){
					for(i = 0; i<28; i++){											
						LCD_DrawLine(alleata.x*34-34+2, alleata.y*34+i+3, alleata.x*34-34+30, alleata.y*34+i+3, White);			//giocatore alleato
					};
				};
			};
					for(i = 0; i<28; i++){											
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i+3, alleata.x*34+30, alleata.y*34+i+3, White);			//giocatore alleato
					};
};
					
					
void cancellaGialloAvversario(){
//cancello quelle vecchie dell'avverrsario
	int i = 0;
		if(avversaria.y >0){
			if(possoCancellareGiallo(0) == 0){
				for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+2, avversaria.y*34+i-32, avversaria.x*34+30, avversaria.y*34+i-32, White);			//giocatore alleato
					};
			};
		};
		if(avversaria.y <6){
			if(possoCancellareGiallo(1) == 0){
				for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+2, avversaria.y*34+i+36, avversaria.x*34+30, avversaria.y*34+i+36, White);			//giocatore alleato
					};
			};
		};
		if(avversaria.x <6){
			if(possoCancellareGiallo(2) == 0){
				for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+34+2, avversaria.y*34+i+3, avversaria.x*34+30+34, avversaria.y*34+i+3, White);			//giocatore alleato
					};
			};
		};

		if(avversaria.x >0){			
			if(possoCancellareGiallo(3) == 0){
				for(i = 0; i<28; i++){											
						LCD_DrawLine(avversaria.x*34-34+2, avversaria.y*34+i+3, avversaria.x*34-34+30, avversaria.y*34+i+3, White);			//giocatore alleato
					};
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
			if(alleata.y >0){
				if(possoEvidenziareGiallo(0) == 1){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i-32, alleata.x*34+30, alleata.y*34+i-32, Yellow);			//giocatore alleato
					};
				};	
			};
			if(alleata.y <6){
				if(possoEvidenziareGiallo(1) == 1){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+2, alleata.y*34+i+36, alleata.x*34+30, alleata.y*34+i+36, Yellow);			//giocatore alleato
					}
				};
			};				
			if(alleata.x <6){	
				if(possoEvidenziareGiallo(2) == 1){
					for(i = 0; i<28; i++){
						LCD_DrawLine(alleata.x*34+34+2, alleata.y*34+i+3, alleata.x*34+30+34, alleata.y*34+i+3, Yellow);			//giocatore alleato
					};
				};
			};
			if(alleata.x >0){
				if(possoEvidenziareGiallo(3) == 1){
					for(i = 0; i<28; i++){											
						LCD_DrawLine(alleata.x*34-34+2, alleata.y*34+i+3, alleata.x*34-34+30, alleata.y*34+i+3, Yellow);			//giocatore alleato
					};
				};
			};
};


void disegnaGialloAvversario(){
			//disegna ora quelli dell'avverrsario
			int i = 0;
			if(avversaria.y >0){
				if(possoEvidenziareGiallo(0) == 1){
					for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+2, avversaria.y*34+i-32, avversaria.x*34+30, avversaria.y*34+i-32, Yellow);			//giocatore alleato
					};
				};	
			};
			if(avversaria.y < 6){
				if(possoEvidenziareGiallo(1) == 1){
					for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+2, avversaria.y*34+i+36, avversaria.x*34+30, avversaria.y*34+i+36, Yellow);			//giocatore alleato
					}
				};	
			};
			if(avversaria.x <6){			
				if(possoEvidenziareGiallo(2) == 1){
					for(i = 0; i<28; i++){
						LCD_DrawLine(avversaria.x*34+34+2, avversaria.y*34+i+3, avversaria.x*34+30+34, avversaria.y*34+i+3, Yellow);			//giocatore alleato
					};
				};	
			};
			if(avversaria.x >0){
				if(possoEvidenziareGiallo(3) == 1){
					for(i = 0; i<28; i++){											
						LCD_DrawLine(avversaria.x*34-34+2, avversaria.y*34+i+3, avversaria.x*34-34+30, avversaria.y*34+i+3, Yellow);			//giocatore alleato
					};
				};
			};
};

void cambiaGiocatore(void){
	if(ultimaMossa.playerId == 1){
		int i = 0;
		GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
		lastJoystickMovement = 0;
		ultimaMossa.playerId = 0;
		ultimaMossa.moveOrientation = 1;
		ultimaMossa.x = alleata.x;
		ultimaMossa.y = alleata.y;
		cancellaGialloAlleato();
		for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
			LCD_DrawLine(alleata.x*34+6, alleata.y*34+i+7, alleata.x*34+26, alleata.y*34+i+7, Blue);			//giocatore alleato
		};
		disegnaGialloAvversario();
	}else{
		int i = 0;
		GUI_Text(115, 260, (uint8_t *)"  ", Blue, White);
		lastJoystickMovement = 0;
		ultimaMossa.playerId = 1;
		ultimaMossa.moveOrientation = 1;
		ultimaMossa.x = avversaria.x;
		ultimaMossa.y = avversaria.y;
		cancellaGialloAvversario();
		for(i = 0; i<20; i++){											//cancella la posizione vecchia dell'alleato
			LCD_DrawLine(avversaria.x*34+6, avversaria.y*34+i+7, avversaria.x*34+26, avversaria.y*34+i+7, Red);			//giocatore alleato
		};
		disegnaGialloAlleato();
	};
	
	
	disable_timer(1);
	reset_timer(1);
	
	enable_timer(1);
	
	
};

void mostraTempoAggiornato(int tempo){
	char str[1];
	sprintf(str, "%d", tempo);
	GUI_Text(115, 260, (uint8_t *)str, Blue, White);
};


void alleatoVince(){
	
	disable_RIT();
	disable_timer(1);
	NVIC_DisableIRQ(EINT0_IRQn);
	NVIC_DisableIRQ(EINT1_IRQn);
	NVIC_DisableIRQ(EINT2_IRQn);
	
	LCD_Clear(Blue);
	GUI_Text(20, 120, (uint8_t *)"PLAYER 1 WON!!", Blue, White);
};

void avversarioVince(){
	
	disable_RIT();
	disable_timer(1);
	NVIC_DisableIRQ(EINT0_IRQn);
	NVIC_DisableIRQ(EINT1_IRQn);
	NVIC_DisableIRQ(EINT2_IRQn);
	LCD_Clear(Red);
	GUI_Text(20, 120, (uint8_t *)"PLAYER 2 WON!!", Red, White);
};


//i = y, j = x
//1 = posso, 0 = non posso
int possoVincere(int y, int x, int player, int copiaMappa[13][13]){
	
		// controllare che la matrice con i muri presenti consenta
		// ad entrambi i giocare di raggiungere la parte opposta della scacchiera
		int passaggio = 0;
		copiaMappa[y][x] = 4;				//ci sono gia passato
		
		if (player == 1){					//alleato				//ultimaMossa == 1
			if (y == 0){
				return 1;
			}
			if (passaggio == 0 && y>=2 && copiaMappa[y-2][x]!= 4 && copiaMappa[y-1][x] != 3){			//su
				passaggio = possoVincere(y-2, x, player, copiaMappa);
			}
			if (passaggio == 0 && x>=2 && copiaMappa[y][x-2]!= 4 && copiaMappa[y][x-1] != 3){			//sinistra
				passaggio = possoVincere(y, x-2, player, copiaMappa);
			}
			if (passaggio == 0 && x<=10 && copiaMappa[y][x+2]!= 4 && copiaMappa[y][x+1] != 3){		//destra
				passaggio = possoVincere(y, x+2, player, copiaMappa);
			}
			if (passaggio == 0 && y<=10 && copiaMappa[y+2][x]!= 4 && copiaMappa[y+1][x] != 3){		//giu
				passaggio = possoVincere(y+2, x, player, copiaMappa);
			}
		} else {			//avversario
			if (y == 12){
				return 1;
			}
			if (passaggio == 0 && y<=10 && copiaMappa[y+2][x]!= 4 && copiaMappa[y+1][x] != 1){		//giu
				passaggio = possoVincere(y+2, x, player, copiaMappa);
			}
			if (passaggio == 0 && x>=2 && copiaMappa[y][x-2]!= 4 && copiaMappa[y][x-1] != 1){			//sinistra
				passaggio = possoVincere(y, x-2, player, copiaMappa);
			}
			if (passaggio == 0 && x<=10 && copiaMappa[y][x+2]!= 4 && copiaMappa[y][x+1] != 1){		//destra
				passaggio = possoVincere(y, x+2, player, copiaMappa);
			}
			if (passaggio == 0 && y>=2 && copiaMappa[y-2][x]!= 4 && copiaMappa[y-1][x] != 1){			//su
				passaggio = possoVincere(y-2, x, player, copiaMappa);
			}
		}
		
		return passaggio;
		
	};

void copiaMappaGioco(void){
	int i = 0;
	int j = 0;
	
	for(i = 0; i<13; i++){
		for(j = 0; j<13; j++){
			copiaMappa[i][j] = mappa[i][j];
		};
	};
};

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
