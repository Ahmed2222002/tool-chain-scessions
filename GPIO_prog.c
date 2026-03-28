/***************************************************************
 * @file GPIO_prog.c
 * @author Ahmed Hussien
 * @brief The main GPIO source file include functions' definition
 *
 */

#include <stdint.h>
#include "stmf446xx.h"


#include "GPIO_interface.h"
#include "GPIO_private.h"
#include "ErrType.h"

static GPIO_RegDef_t* GPIO_Ports[8] = {GPIOA,GPIOB,GPIOC,GPIOD,GPIOE,GPIOF,GPIOG,GPIOH};

/***************************************************************
 * @func GPIO_u8PinInit
 * @brief the function initialize GPIO pin according to input configuration
 * @param[in] pinconfig : the initialization value of the pin
 * @retVal : Error_Status
 */

uint32_t GPIO_u8PinInit(GPIO_PinConfig_t* pinconfig)
{
	uint32_t local_Error_type = OK;

	if(pinconfig != NULL)
	{
		/*Select GPIO mode: input, output , analog , alternate function*/
		GPIO_Ports[pinconfig->port]->MODER &= ~(MODER_MASK << ((pinconfig->pinNumber) * MODER_PIN_ACCESS));/*clear bit*/
		GPIO_Ports[pinconfig->port]->MODER |=  ((pinconfig->Mode) << ((pinconfig->pinNumber) * MODER_PIN_ACCESS));

		/*set pull status: pullup , pulldown , nopull*/
		GPIO_Ports[pinconfig->port]->PUPDR &= ~(PUPDR_MASK << ( (pinconfig->pinNumber) * PUPDR_PIN_ACCESS) );/*clear bit*/
		GPIO_Ports[pinconfig->port]->PUPDR |= ((pinconfig->pulltype) << ((pinconfig->pinNumber) * PUPDR_PIN_ACCESS ));

		/*select output type and speed in case of general output or alternate function*/
		if(((pinconfig->Mode) == OUTPUT) || ((pinconfig->Mode) == ALTERNATE_FUNCTION))
		{
			/*Select output type: push Pull , open drain*/
			GPIO_Ports[pinconfig->port]->OTYPER &= ~(OTYPER_MASK << (pinconfig->pinNumber));
			GPIO_Ports[pinconfig->port]->OTYPER |= ((pinconfig->outputType) << (pinconfig->pinNumber));

			/*select speed : low, medium, fast, high */
			GPIO_Ports[pinconfig->port]->OSPEEDER &= ~(OSPEEDER_MASK << ((pinconfig->pinNumber) * OSPEEDER_PIN_ACCESS));
			GPIO_Ports[pinconfig->port]->OSPEEDER |=  ((pinconfig->Speed) << ((pinconfig->pinNumber) * OSPEEDER_PIN_ACCESS));

			if((pinconfig->Mode) == ALTERNATE_FUNCTION)
			{
				uint32_t regNum = (pinconfig->pinNumber) / 8u ;
				uint32_t bitNum = (pinconfig->pinNumber) % 8u ;

				GPIO_Ports[pinconfig->port]->AFR[regNum] &= ~(AFR_MASK << bitNum * AFR_PIN_ACCESS);
				GPIO_Ports[pinconfig->port]->AFR[regNum] |= ((pinconfig->AltFunc) << bitNum * AFR_PIN_ACCESS);
			}

		}
	}
	else
	{
		local_Error_type = NOT_OK;
	}

	return local_Error_type;
}

/***************************************************************
 * @func GPIO_u8WriteBitValue
 * @brief the function write voltage value on certain pin
 * @param[in] port : GPIO port
 * @param[in] pinNum : GPIO pin number
 * @param[in] pinval : voltage value (logic_high, logic_low);
 * @retVal : Error_Status
 */

uint32_t GPIO_u8WriteBitValue(Port_t port, Pin_t pinNum, VoltLevel_t pinVal)
{
	uint32_t local_Error_type = OK;

	if((port<= GPIO_PORTH) && (pinNum <= GPIO_PIN15))
	{
		switch(pinVal)
			{
			case LOGIC_LOW:
				GPIO_Ports[port]->BSRR = (1 << (pinNum + 16));/*clear pin*/
				break;
			case LOGIC_HIGH:
				GPIO_Ports[port]->BSRR = (1 << pinNum);/*set pin*/
				break;
			default:
				GPIO_Ports[port]->BSRR = (1 << (pinNum + 16));/*clear pin*/
				break;
			}
	}
	else{
		local_Error_type = NOT_OK;
	}
	return local_Error_type;
}

/***************************************************************
 * @func GPIO_u8ToggelPinValue
 * @brief the function Toggel voltage value on certain pin
 * @param[in] port : GPIO port
 * @param[in] pinNum : GPIO pin number
 * @retVal : Error_Status
 */

uint32_t GPIO_u8ToggelPinValue(Port_t port, Pin_t pinNum)
{
	uint32_t local_Error_type = OK;
	if((port<= GPIO_PORTH) && (pinNum <= GPIO_PIN15))
	{
		GPIO_Ports[port]->ODR ^= (1 << pinNum);
	}
	else{
		local_Error_type = NOT_OK;
	}
	return local_Error_type;
}

/***************************************************************
 * @func GPIO_u8ReadPinValue
 * @brief the function Read voltage value from certain pin
 * @param[in] port : GPIO port
 * @param[in] pinNum : GPIO pin number
 * @param[out] pinVal : the voltage value on the pin
 * @retVal : Error_Status
 */

uint32_t GPIO_u8ReadPinValue(Port_t port, Pin_t pinNum, VoltLevel_t* pinVal)
{
	uint32_t local_Error_type = OK;

	if((port<= GPIO_PORTH) && (pinNum <= GPIO_PIN15))
	{
		*pinVal = ( ( (GPIO_Ports[port]->ODR) & (1 << pinNum) ) >> pinNum );
	}
	else{
		local_Error_type = NOT_OK;
	}
	return local_Error_type;
}
