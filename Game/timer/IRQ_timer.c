/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_timer.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    timer.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include <string.h>
#include "lpc17xx.h"
#include "timer.h"
#include "../GLCD/GLCD.h" 
#include "../button_EXINT/button.h"
#include "../RIT/RIT.h"
void cambiaGiocatore(void);
void mostraTempoAggiornato(int tempo);
void resetSWCount(void);
//#include "../TouchPanel/TouchPanel.h"

/******************************************************************************
** Function name:		Timer0_IRQHandler
**
** Descriptions:		Timer/Counter 0 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

void TIMER0_IRQHandler (void)
{
	static uint8_t sw_count = 0;
	sw_count++;	
	
	if(sw_count == 2){			//tasto ancora premuto dopo 50 ms, allora è una pressione voluta
		muroPiazzamento();
		NVIC_EnableIRQ(EINT1_IRQn);		   	/* enable Button interrupts			 */
		NVIC_EnableIRQ(EINT2_IRQn);
		
		
		disable_timer(0);
		reset_timer(0);
		sw_count = 0;
	};
	
	
  LPC_TIM0->IR = 1;			/* clear interrupt flag */
  return;
}


/******************************************************************************
** Function name:		Timer1_IRQHandler
**
** Descriptions:		Timer/Counter 1 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
uint8_t sw_count = 0;
void TIMER1_IRQHandler (void)
{
	sw_count++;	
	
	if(sw_count == 20){			//sono passati 20 secondi, fermo il timer e cambio la mossa
		
 		sw_count = 0;
		cambiaGiocatore();			//metodo che cambio ultimamossa.playerId
		LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */			//serve
		reset_RIT();
		
		
	};
	
	mostraTempoAggiornato(sw_count);
	LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */			//serve
	reset_RIT();
	
  LPC_TIM1->IR = 1;			/* clear interrupt flag */
  return;
};


void resetSWCount(void){
	sw_count = 0;
}


/******************************************************************************
**                            End Of File
******************************************************************************/
