/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    RIT.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "lpc17xx.h"
#include "RIT.h"
//#include "../led/led.h"

/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

volatile int counter=0;

void RIT_IRQHandler (void)
{	
	
	static int up=0;
	static int down = 0;
	static int right = 0;
	static int left = 0;
	static int select = 0;
	
	if((LPC_GPIO1->FIOPIN & (1<<29)) == 0){								//il joistick in su (il voltaggio è basso [==0] quando il tasto è premuto
		/* Joytick UP pressed */
 		up++;
		switch(up){										//lo switch su up per fare un polling di un tot di tempo
			case 1:
				
				movimento(1);								//1 == mossa in su
				//LED_Off(position);				//spegne il led acceso
				//LED_On(0);								//accende il primo led
				up = 0;
				break;
			case 100:
				//LED_Out(0xFF);						//accendo tutti i led??
				break;
			default:
				break;
		}
	}else if((LPC_GPIO1->FIOPIN & (1<<26)) == 0){								//il joistick in giu (il voltaggio è basso [==0] quando il tasto è premuto
		/* Joytick DOWN pressed */
 		down++;
		switch(down){										//lo switch su up per fare un polling di un tot di tempo
			case 1:
				//codice che esegue quando il joystick è in giu
					movimento(2);
					down = 0;
				break;
			case 100:
				//qualcosa è andato storto o l'ho tenuto in giu per moooolto tempo
				break;
			default:
				break;
		}
	}else if((LPC_GPIO1->FIOPIN & (1<<28)) == 0){								//il joistick in giu (il voltaggio è basso [==0] quando il tasto è premuto
		/* Joytick DOWN pressed */
		right++;
		switch(right){										//lo switch su up per fare un polling di un tot di tempo
			case 1:
				//codice che esegue quando il joystick è in giu
					movimento(3);
					right = 0;
				break;
			case 100:
				//qualcosa è andato storto o l'ho tenuto in giu per moooolto tempo
				break;
			default:
				break;
		}
	}else if((LPC_GPIO1->FIOPIN & (1<<27)) == 0){								//il joistick in giu (il voltaggio è basso [==0] quando il tasto è premuto
		/* Joytick DOWN pressed */
		left++;
		switch(left){										//lo switch su up per fare un polling di un tot di tempo
			case 1:
				//codice che esegue quando il joystick è in giu
					movimento(4);
					left = 0;
				break;
			case 100:
				//qualcosa è andato storto o l'ho tenuto in giu per moooolto tempo
				break;
			default:
				break;
		}
	}else if((LPC_GPIO1->FIOPIN & (1<<25)) == 0){								//il joistick in giu (il voltaggio è basso [==0] quando il tasto è premuto
		/* Joytick DOWN pressed */
  select++;
		switch(select){										//lo switch su up per fare un polling di un tot di tempo
			case 1:
				//codice che esegue quando il joystick è in giu
					movimento(5);
					select = 0;
				break;
			case 100:
				//qualcosa è andato storto o l'ho tenuto in giu per moooolto tempo
				break;
			default:
				break;
		}
	}else{										//non sto premendo il tasto in su
		up=0;
		
	}
																				
		
	
	
	
	
	
  LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
	
  return;



}


/******************************************************************************
**                            End Of File
******************************************************************************/
