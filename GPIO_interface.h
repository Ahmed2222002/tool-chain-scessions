#ifndef GPIO_interface_H
#define GPIO_interface_H
typedef enum{
    GPIO_PORTA=0,
	GPIO_PORTB,
	GPIO_PORTC,
	GPIO_PORTD,
	GPIO_PORTE,
	GPIO_PORTF,
	GPIO_PORTG,
	GPIO_PORTH
}Port_t;

typedef enum{
    GPIO_PIN0=0,
	GPIO_PIN1,
	GPIO_PIN2,
	GPIO_PIN3,
	GPIO_PIN4,
	GPIO_PIN5,
	GPIO_PIN6,
	GPIO_PIN7,
	GPIO_PIN8,
	GPIO_PIN9,
	GPIO_PIN10,
	GPIO_PIN11,
	GPIO_PIN12,
	GPIO_PIN13,
	GPIO_PIN14,
	GPIO_PIN15
}Pin_t;

typedef enum{
    INPUT=0,
    OUTPUT,
    ALTERNATE_FUNCTION,
    ANALOG
}Mode_t;

typedef enum{
    LOW=0,
    MEDIUM,
    FAST,
    HIGH
}Output_Speed_t;

typedef enum{
    PUSH_PULL=0,
    OPEN_DRAIN
}Output_Type_t;

typedef enum{
    AF0,
    AF1,
    AF2,
    AF3,
    AF4,
    AF5,
    AF6,
    AF7,
    AF8,
    AF9,
    AF10,
    AF11,
    AF12,
    AF14,
    AF15
}AltFunc_t;

typedef enum{
    NO_PULL_UP,
    PULL_UP,
    PULL_DOWN
}PullUpDown_t;

typedef enum{
    LOGIC_LOW=0,
    LOGIC_HIGH
}VoltLevel_t;

typedef struct 
{
    Port_t port;
    Pin_t pinNumber;
    Mode_t Mode;
    Output_Speed_t Speed;
    Output_Type_t outputType;
    AltFunc_t AltFunc;
    PullUpDown_t pulltype;
}GPIO_PinConfig_t;


uint32_t GPIO_u8PinInit(GPIO_PinConfig_t* pinconfig);
uint32_t GPIO_u8WriteBitValue(Port_t port, Pin_t pinNum, VoltLevel_t pinVal);
uint32_t GPIO_u8ToggelPinValue(Port_t port, Pin_t pinNum);
uint32_t GPIO_u8ReadPinValue(Port_t port, Pin_t pinNum, VoltLevel_t* pinVal);


#endif
