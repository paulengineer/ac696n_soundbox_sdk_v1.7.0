#include "key_driver.h"
#include "iokey.h"
#include "gpio.h"
#include "system/event.h"
#include "app_config.h"
#include "asm/clock.h"

#if TCFG_IOKEY_ENABLE

static const struct iokey_platform_data *__this = NULL;

u8 io_get_key_value(void);

#if MOUSE_KEY_SCAN_MODE
struct key_driver_para iokey_scan_para = {
    .scan_time 	  	  = 5,				//Key scanning frequency, unit: ms
    .last_key 		  = NO_KEY,  		//The last get_value key value is initialized to NO_KEY;
    .filter_time  	  = 2,				//Button debounce delay;
    .long_time 		  = 5,  			//Key press to determine the number of long presses
    .hold_time 		  = (5 + 0),   	//Key press to determine the number of holds
    .click_delay_time = 20,				//The number of delays to wait for combos after the button is lifted
    .key_type		  = KEY_DRIVER_TYPE_IO,
    .get_value 		  = io_get_key_value,
};
#else
//Button driver scan parameter list
struct key_driver_para iokey_scan_para = {
    .scan_time 	  	  = 10,				//Key scanning frequency, unit: ms
    .last_key 		  = NO_KEY,  		//The last get_value key value is initialized to NO_KEY;
    .filter_time  	  = 4,				//Button debounce delay;
    .long_time 		  = 75,  			//Key press to determine the number of long presses
    .hold_time 		  = (75 + 15),  	//Key press to determine the number of holds
    .click_delay_time = 20,				//The number of delays to wait for combos after the button is lifted
    .key_type		  = KEY_DRIVER_TYPE_IO,
    .get_value 		  = io_get_key_value,
};
#endif

#define MARK_BIT_VALUE(b, v) 		do {if ((v & (~BIT(7))) < 7) b |= BIT(v & (~BIT(7)));} while(0)

static void key_io_pull_down_input(u8 key_io)
{
    gpio_direction_input(key_io);
    gpio_set_pull_down(key_io, 1);
    gpio_set_pull_up(key_io, 0);
    gpio_set_die(key_io, 1);
}


static void key_io_pull_up_input(u8 key_io)
{
    gpio_direction_input(key_io);
    gpio_set_pull_down(key_io, 0);
    gpio_set_pull_up(key_io, 1);
    gpio_set_die(key_io, 1);
}

static void key_io_output_high(u8 key_io)
{
    gpio_set_pull_down(key_io, 0);
    gpio_set_pull_up(key_io, 0);
    gpio_direction_output(key_io, 1);
}

static void key_io_output_low(u8 key_io)
{
    gpio_set_pull_down(key_io, 0);
    gpio_set_pull_up(key_io, 0);
    gpio_direction_output(key_io, 0);
}

static int get_io_key_value(u8 key_io)
{
    return gpio_read(key_io);
}


static void key_io_reset(void)
{
    int i;

    for (i = 0; i < __this->num; i++) {
        switch (__this->port[i].connect_way) {
        case ONE_PORT_TO_HIGH:
            key_io_pull_down_input(__this->port[i].key_type.one_io.port);
            break;

        case ONE_PORT_TO_LOW:
#if (TCFG_IO_MULTIPLEX_WITH_SD == ENABLE)
            if (TCFG_MULTIPLEX_PORT != __this->port[i].key_type.one_io.port) {
                key_io_pull_up_input(__this->port[i].key_type.one_io.port);
            }
#else

            key_io_pull_up_input(__this->port[i].key_type.one_io.port);
#endif
            break;

        case DOUBLE_PORT_TO_IO:
            break;

        default:
            ASSERT(0, "IO KEY CONNECT ERR!!!");
            break;
        }
    }
}


#if MULT_KEY_ENABLE
extern const struct key_remap_data iokey_remap_data;
static u8 iokey_value_remap(u8 bit_mark)
{
    for (int i = 0; i < iokey_remap_data.remap_num; i++) {
        if (iokey_remap_data.table[i].bit_value == bit_mark) {
            return iokey_remap_data.table[i].remap_value;
        }
    }

    return NO_KEY;
}
#endif


#if TCFG_IO_MULTIPLEX_WITH_SD == ENABLE
static u8 mult_key_value = 1;
static void udelay(u32 usec)
{
    JL_TIMER0->CON = BIT(14);
    JL_TIMER0->CNT = 0;
    JL_TIMER0->PRD = clk_get("lsb") / 1000000L  * usec;
    JL_TIMER0->CON = BIT(0); //lsb clk
    while ((JL_TIMER0->CON & BIT(15)) == 0);
    JL_TIMER0->CON = BIT(14);
}
extern u8 sd_io_suspend(u8 sdx, u8 sd_io);
extern u8 sd_io_resume(u8 sdx, u8 sd_io);
void sd_mult_io_detect(void *arg)
{
    static u32 cnt = 0;
    if (sd_io_suspend(1, 1) == 0) {
        gpio_set_direction(TCFG_MULTIPLEX_PORT, 0);
        gpio_write(TCFG_MULTIPLEX_PORT, 0);
        udelay(10);
        gpio_set_die(TCFG_MULTIPLEX_PORT, 1);
        gpio_set_pull_down(TCFG_MULTIPLEX_PORT, 0);
        gpio_set_pull_up(TCFG_MULTIPLEX_PORT, 1);
        gpio_set_direction(TCFG_MULTIPLEX_PORT, 1);
        udelay(10);
        mult_key_value = gpio_read(TCFG_MULTIPLEX_PORT);
        sd_io_resume(1, 1);
    }
}
#endif

__attribute__((weak)) u8 iokey_filter_hook(u8 io_state)
{
    return 0;
}

u8 io_get_key_value(void)
{
    int i;

    u8 press_value = 0;
    u8 read_value = 0;
    u8 read_io;
    u8 write_io;
    u8 connect_way;
    u8 ret_value = NO_KEY;
    u8 bit_mark = 0;

    if (!__this->enable) {
        return NO_KEY;
    }

    //Scan the single io button first
    for (i = 0; i < __this->num; i++) {
        connect_way = __this->port[i].connect_way;

        if (connect_way == ONE_PORT_TO_HIGH) {
            press_value = 1;
        } else if (connect_way == ONE_PORT_TO_LOW) {
            press_value = 0;
        } else {
            continue;
        }

        read_io = __this->port[i].key_type.one_io.port;

#if (TCFG_IO_MULTIPLEX_WITH_SD == ENABLE)
        if (read_io == TCFG_MULTIPLEX_PORT) {
            read_value = mult_key_value;
        } else {
            read_value = get_io_key_value(read_io);
        }
#else
        read_value = get_io_key_value(read_io);
#endif
        if (iokey_filter_hook(read_value)) {
#ifdef TCFG_IOKEY_TIME_REDEFINE
            extern struct key_driver_para iokey_scan_user_para;
            iokey_scan_user_para.filter_cnt = 0;
            iokey_scan_user_para.press_cnt = 0;
            iokey_scan_user_para.click_cnt = 0;
            iokey_scan_user_para.click_delay_cnt = 0;
            iokey_scan_user_para.last_key = NO_KEY;
#else
            iokey_scan_para.filter_cnt = 0;
            iokey_scan_para.press_cnt = 0;
            iokey_scan_para.click_cnt = 0;
            iokey_scan_para.click_delay_cnt = 0;
            iokey_scan_para.last_key = NO_KEY;
#endif
            return NO_KEY;
        }
        if (read_value == press_value) {
            ret_value = __this->port[i].key_value;
#if MULT_KEY_ENABLE
            MARK_BIT_VALUE(bit_mark, ret_value);  //Mark pressed keys
#else
            goto _iokey_get_value_end;
#endif
        }
    }

    //Then scan the two IO key-press methods, in_port: pull-up input, out_port: output low
    for (i = 0; i < __this->num; i++) {
        connect_way = __this->port[i].connect_way;
        if (connect_way == DOUBLE_PORT_TO_IO) {//Standard dual io
            press_value = 0;
            read_io = __this->port[i].key_type.two_io.in_port;
            key_io_output_low(__this->port[i].key_type.two_io.out_port);  //Output low
            key_io_pull_up_input(read_io); 	//Pull up
            read_value = get_io_key_value(read_io);
            key_io_reset(); //The button is initialized to single io detection state
            if (read_value == press_value) {
                ret_value = __this->port[i].key_value;
#if MULT_KEY_ENABLE
                MARK_BIT_VALUE(bit_mark, ret_value);	//Mark pressed keys
#else
                goto _iokey_get_value_end;
#endif
            }
        }
    }

#if MULT_KEY_ENABLE
    bit_mark = iokey_value_remap(bit_mark);  //Key combination remaps key value
    ret_value = (bit_mark != NO_KEY) ? bit_mark : ret_value;
#endif

_iokey_get_value_end:
    return ret_value;
}



int iokey_init(const struct iokey_platform_data *iokey_data)
{
    int i;

    __this = iokey_data;
    if (__this == NULL) {
        return -EINVAL;
    }
    if (!__this->enable) {
        return KEY_NOT_SUPPORT;
    }

    key_io_reset();

    return 0;
}

#endif  /* #if TCFG_IOKEY_ENABLE */

