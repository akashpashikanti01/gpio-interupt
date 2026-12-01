#include "stm32l432xx.h"

#define BUTTON_PIN  (1U << 0)  // PA0
#define LED_PIN     (1U << 3)  // PB3

// 1. Enable clocks
void clock_init(void)
{
    // GPIOA clock
    RCC->AHB2ENR |= (1U << 0);

    // GPIOB clock
    RCC->AHB2ENR |= (1U << 1);

    // SYSCFG clock
    RCC->APB2ENR |= (1U << 0);
}

// 2. Configure GPIO
void gpio_init(void)
{
    // PA0: Input mode (00)
    GPIOA->MODER &= ~(3U << 0);

    // PA0: Pull-up (01)
    GPIOA->PUPDR &= ~(3U << 0);
    GPIOA->PUPDR |=  (1U << 0);

    // PB3: Output mode (01)
    GPIOB->MODER &= ~(3U << 6);
    GPIOB->MODER |=  (1U << 6);

    // LED initially OFF
    GPIOB->BSRR = (1U << (3 + 16));
}

// 3. Configure EXTI
void exti_init(void)
{
    // Connect EXTI0 to PA0
    // Port A selection = 000
    SYSCFG->EXTICR[0] &= ~(0xFU << 0);

    // Enable EXTI0 interrupt
    EXTI->IMR1 |= BUTTON_PIN;

    // Falling edge enabled
    EXTI->FTSR1 |= BUTTON_PIN;

    // Rising edge disabled
    EXTI->RTSR1 &= ~BUTTON_PIN;

    // Clear pending flag
    EXTI->PR1 = BUTTON_PIN;
}

// 4. Configure NVIC
void nvic_init(void)
{
    // Enable EXTI0 interrupt
    NVIC->ISER[0] = (1U << EXTI0_IRQn);
}

// 5. Interrupt handler
void EXTI0_IRQHandler(void)
{
    if(EXTI->PR1 & BUTTON_PIN)
    {
        // Clear pending flag
        EXTI->PR1 = BUTTON_PIN;

        // Turn ON LED
        GPIOB->BSRR = LED_PIN;
    }
}

// 6. Main function
int main(void)
{
    clock_init();

    gpio_init();

    exti_init();

    nvic_init();

    while(1)
    {
        // Normal program execution
    }
}