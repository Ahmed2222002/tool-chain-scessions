#ifndef stm32f446xx_H
#define stm32f446xx_H

/*************************   various memory base addresses   **********************  */
#define FLASH_BASE_ADDRESS      0x08000000U
#define SRAM_BASE_ADDRESS       0x20000000U
#define ROM_BASE_ADDRESS        0x1FFF0000U


/*************************   AHB1 perpherals base addresses   **********************  */


#define GPIOA_BASE_ADDRESS      0x40020000U
#define GPIOB_BASE_ADDRESS      0x40020400U
#define GPIOC_BASE_ADDRESS      0x40020800U
#define GPIOD_BASE_ADDRESS      0x40020C00U
#define GPIOE_BASE_ADDRESS      0x40021000U
#define GPIOF_BASE_ADDRESS      0x40021400U
#define GPIOG_BASE_ADDRESS      0x40021800U
#define GPIOH_BASE_ADDRESS      0x40021C00U
#define RCC_BASE_ADDRESS        0x40023800U

/*************************   AHB2 perpherals base addresses   **********************  */

/*************************   AHB3 perpherals base addresses   **********************  */

/*************************   ABP1 perpherals base addresses   **********************  */

/*************************   ABP2 perpherals base addresses   **********************  */


/*************************   GPIO Register defination struct   **********************  */
typedef struct 
{
    volatile uint32_t MODER;        /*GPIO PORT Mode Register*/        
    volatile uint32_t OTYPER;       /*GPIO PORT Output type  Register*/    
    volatile uint32_t OSPEEDER;     /*GPIO PORT Output speed Register*/   
    volatile uint32_t PUPDR;        /*GPIO PORT PUllUP Pulldown Register*/   
    volatile uint32_t IDR;          /*GPIO PORT Input data Register*/
    volatile uint32_t ODR;          /*GPIO PORT Output data Register*/        
    volatile uint32_t BSRR;         /*GPIO PORT Bit set/reset Register*/    
    volatile uint32_t LCKR;         /*GPIO PORT Lock Register*/    
    volatile uint32_t AFR[2];       /*GPIO PORT Alternate function Register*/                    
}GPIO_RegDef_t;

/*************************   RCC Register defination struct   **********************  */



/*************************   GPIO Perphral  definations    **********************  */

#define GPIOA         ((GPIO_RegDef_t *)GPIOA_BASE_ADDRESS)
#define GPIOB         ((GPIO_RegDef_t *)GPIOB_BASE_ADDRESS)
#define GPIOC         ((GPIO_RegDef_t *)GPIOC_BASE_ADDRESS)
#define GPIOD         ((GPIO_RegDef_t *)GPIOD_BASE_ADDRESS)
#define GPIOE         ((GPIO_RegDef_t *)GPIOE_BASE_ADDRESS)
#define GPIOF         ((GPIO_RegDef_t *)GPIOF_BASE_ADDRESS)
#define GPIOG         ((GPIO_RegDef_t *)GPIOG_BASE_ADDRESS)
#define GPIOH         ((GPIO_RegDef_t *)GPIOH_BASE_ADDRESS)



#endif