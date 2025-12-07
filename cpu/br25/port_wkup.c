#include "typedef.h"
#include "irq.h"
#include "asm/gpio.h"

/**
 *Note: JL_WAKEUP is different from wake-up managed by PMU. Can be understood as an independent module. But in the case of low power consumption, the interrupt has no effect.
 */

static void (*port_wkup_irq_cbfun)(void) = NULL;
static u32 user_port = -1;;
/**
 * @brief pin interrupt function
 */
___interrupt
void port_wkup_irq_fun(void)
{
    if (JL_WAKEUP->CON3 & BIT(0)) {
        JL_WAKEUP->CON2 |= BIT(0);
        if (port_wkup_irq_cbfun) {
            port_wkup_irq_cbfun();
        }
    }
}
/**
 * @brief pin interrupt initialization
 * @param port The pin number of any pin: IO_PORTA_00......
 * @param trigger_edge trigger edge. 0: Rising edge trigger. 1; falling edge trigger
 * @param cbfun corresponding interrupt callback function
 */
void port_wkup_interrupt_init(u32 port, u8 trigger_edge, void (*cbfun)(void))
{
    JL_WAKEUP->CON0 &= ~BIT(0);
    gpio_set_die(port, 1);
    gpio_set_direction(port, 1);
    if (trigger_edge == 0) {
        JL_WAKEUP->CON1 &= ~BIT(0);
        gpio_set_pull_up(port, 0);
        gpio_set_pull_down(port, 1);
    } else {
        JL_WAKEUP->CON1 |= BIT(0);
        gpio_set_pull_up(port, 1);
        gpio_set_pull_down(port, 0);
    }
    user_port = port;
    if (cbfun) {
        port_wkup_irq_cbfun = cbfun;
    }
    request_irq(IRQ_PORT_IDX, 3, port_wkup_irq_fun, 0); //Register interrupt function
    JL_IOMAP->CON2 &= ~(0b111111 << 0);                 //Use inputchannel 0
    JL_IOMAP->CON2 |= (port << 0);
    JL_WAKEUP->CON2 |= BIT(0);                          //Clear pnd once
    JL_WAKEUP->CON0 |= BIT(0);                          //Pin interrupt enable
}

/**
 * @brief Turn off the interrupt function of this pin
 * @param port pin number: IO_PORTA_00......
 */
void port_wkup_interrupt_close(u32 port)
{
    JL_WAKEUP->CON0 &= ~BIT(0);
    if (port == user_port) {
        gpio_set_die(port, 0);
        gpio_set_direction(port, 1);
        gpio_set_pull_up(port, 0);
        gpio_set_pull_down(port, 0);
    }
}

/*********************************************************************************************************
 *******************************Usage examples are as follows ***************************************
 * ******************************************************************************************************/
void port_irq_cbfun(void)
{
    printf("Hello world !\n");
}
void my_port_wkup_test()
{
    port_wkup_interrupt_init(IO_PORTA_03, 0, port_irq_cbfun);//Rising edge trigger
    /* port_wkup_interrupt_init(IO_PORT_DP, 1, port_irq_cbfun);//Falling edge trigger */
    while (1);
}

