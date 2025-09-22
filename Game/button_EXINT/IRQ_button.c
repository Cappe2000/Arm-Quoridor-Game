#include "button.h"
#include "lpc17xx.h"
#include "../timer/timer.h"
void muroPiazzamento(void);
int getMuro(void);
void setMuro(int valore);
void movimento(int mossa);
void disegnaMatrice(void);

int muro = 0;


 //int down;					//credo sia rimasto dagli esercizi precedenti quando hanno copiato gli handler
void EINT0_IRQHandler (void)	  	/* INT0														 */
{		
	
	NVIC_DisableIRQ(EINT0_IRQn);			//si spegne gli interrupt
	disegnaMatrice();
	LPC_SC->EXTINT &= (1 << 0);     /* clear pending interrupt         */
}


void EINT1_IRQHandler (void)	  	/* KEY1														 */
{
	
	//muro = muroPiazzamento(muro);
			
	enable_timer(0);
	
	
	
	//down=1;
	LPC_SC->EXTINT &= (1 << 1);     /* clear pending interrupt         */
}

void EINT2_IRQHandler (void)	  	/* KEY2														 */
{	//fa ruotare i muri
	
	//enable_timer(0);
	if(muro == 1){			//se sono in modalità piazzamento muro
			movimento(6);
	};
	
	
  LPC_SC->EXTINT &= (1 << 2);     /* clear pending interrupt         */    
}

void muroPiazzamento(void){
	if(muro == 0){
		muro = 1;
		piazzaMuroBase();
		
	}else{
		muro = 0;
		cancellaMuro();
		
	};

};

int getMuro(){
	return muro;
};

void setMuro(int valore){
	muro = valore;
};
