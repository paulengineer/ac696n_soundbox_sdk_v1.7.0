
#if 0

#include "system/includes.h"
#include "audio_spectrum.h"


#define LED_NUM_MAX         (18 * 6)
static u8 led_rgb_val_buf[24 * LED_NUM_MAX] __attribute__((aligned(4)));

void led_spi_init(void);
void led_spi_send_rgbbuf_isr(u8 *rgb_buf, u16 led_num);
void led_spi_rgb_to_24byte(u8 r, u8 g, u8 b, u8 *buf, int idx);

/***********************************************************************************************
 *Interface replacement area
***********************************************************************************************/
#define led_init()                          led_spi_init()
#define led_rgb_to_buf(r,g,b,buf,idx)       led_spi_rgb_to_24byte(r,g,b,buf,idx)
#define led_send_rgbbuf(buf,num)            led_spi_send_rgbbuf_isr(buf,num)


/***********************************************************************************************
                 ********            **
r:              *        *          *
               *          *        *
        *******            ********
        **           ********
g:        *         *        *
           *       *          *
            *******            ********
        ******           ********
b:            *         *        *
               *       *          *
                *******            ****
 *Running water lamp control driving principle:
 *1. Each mode will have a cycle ***********
 *2. Taking a lamp as an example, a mode cycle is divided into three colors, that is, each color has its own cycle.                     **
 *3. The core idea is: the three colors of a lamp have equal positions, and the positions of each lamp are equal between lamps.        **
 *4. Each color is divided into several stages in a cycle: darkest to brightest, brightest to maintain, brightest to darkest, darkest to maintain ***************
 *5. There can be phase differences between colors,
 *6. There may be phase differences in the counting values between lamps.
***********************************************************************************************/

struct led_rgb_t {
    u8 mode_idx;                                //The mode number that lights up
    u8 div_sec_num;                             //How many sections does a light strip have?
    u8 sec_led_num;                             //How many lights do each section have?
    u8 cnt_freq;                                //How often does Cnt increase? The unit is 10ms. The larger the value, the slower the light changes.
    u8 rgb_val_max[3];                          //The maximum value of a certain color value can be configured, usually 255
    u8 rgb_val_min[3];                          //The maximum value of a certain color value can be configured, usually 0
    int cnt[3];                                 //For a single lamp, the color change count value and the initial value of cnt are the phase differences of the three colors.
    int next_cnt_dir[3];                        //The transfer direction and transfer interval between lights of the same color. The cnt of the next light is the cnt+next_cnt_dir of the previous light.
    int next_sec_cnt_phase[3];                  //The phase difference between segments of the same color, that is, the initial value of the color cnt of the next segment of the light strip is the cnt+next sec cnt phase of the previous segment of the light strip.
    int cnt_unit[3];                            //How much is added to Cnt at one time? The larger the value, the faster the light changes. After Cnt is added to the maximum period value, it starts to increase again from 0.
    int cnt_max_prd[3];                         //The period of the entire pattern of a color, no matter how CNT is added, is mapped in this period, that is, cnt %= cnt_max_prd
    int pu_cnt_start[3];                        //Within a cycle, the time when the color value starts to rise, that is, the color starts to light up.
    int pu_cnt_end[3];                          //Within a cycle, the time when the color value ends rising, that is, when the color value reaches the maximum value
    int keep_cnt_start[3];                      //Within a cycle, the starting time when the color value maintains its maximum value is generally the time when the color value rises and ends.
    int keep_cnt_end[3];                        //Within a cycle, the color value maintains the maximum end time
    int pd_cnt_start[3];                        //Within a cycle, the time when the color value begins to decrease is generally the end time when the color value maintains its maximum value.
    int pd_cnt_end[3];                          //Within a cycle, the time when the color value drops ends, that is, the color value is no longer 0.
};

static struct led_rgb_t mode0_led_rgb = {
    .mode_idx           = 0,
    .div_sec_num        = 6,
    .sec_led_num        = 18,
    .cnt_freq           = 1,
//r:
    .rgb_val_max[   0]  = 255,      .rgb_val_min[   0]  = 0,
    .cnt[           0]  = 0,        .next_cnt_dir[  0]  = -10,
    .cnt_unit[      0]  = 1,        .cnt_max_prd[   0]  = 90,
    .pu_cnt_start[  0]  = 0,        .pu_cnt_end[    0]  = 30,
    .keep_cnt_start[0]  = 30,       .keep_cnt_end[  0]  = 30,
    .pd_cnt_start[  0]  = 30,       .pd_cnt_end[    0]  = 60,
//g:
    .rgb_val_max[   1]  = 255,      .rgb_val_min[   1]  = 0,
    .cnt[           1]  = 30,       .next_cnt_dir[  1]  = -10,
    .cnt_unit[      1]  = 1,        .cnt_max_prd[   1]  = 90,
    .pu_cnt_start[  1]  = 0,        .pu_cnt_end[    1]  = 30,
    .keep_cnt_start[1]  = 30,       .keep_cnt_end[  1]  = 30,
    .pd_cnt_start[  1]  = 30,       .pd_cnt_end[    1]  = 60,
//b:
    .rgb_val_max[   2]  = 255,      .rgb_val_min[   2]  = 0,
    .cnt[           2]  = 60,       .next_cnt_dir[  2]  = -10,
    .cnt_unit[      2]  = 1,        .cnt_max_prd[   2]  = 90,
    .pu_cnt_start[  2]  = 0,        .pu_cnt_end[    2]  = 30,
    .keep_cnt_start[2]  = 30,       .keep_cnt_end[  2]  = 30,
    .pd_cnt_start[  2]  = 30,       .pd_cnt_end[    2]  = 60,
};
static struct led_rgb_t mode1_led_rgb = {
    .mode_idx           = 1,
    .div_sec_num        = 6,
    .sec_led_num        = 18,
    .cnt_freq           = 1,
//r:
    .rgb_val_max[   0]  = 255,      .rgb_val_min[   0]  = 0,
    .cnt[           0]  = 0,        .next_cnt_dir[  0]  = 6,
    .cnt_unit[      0]  = 1,        .cnt_max_prd[   0]  = 108,
    .pu_cnt_start[  0]  = 0,        .pu_cnt_end[    0]  = 0,
    .keep_cnt_start[0]  = 0,        .keep_cnt_end[  0]  = 54,
    .pd_cnt_start[  0]  = 54,       .pd_cnt_end[    0]  = 54,
//g:
    .rgb_val_max[   1]  = 255,      .rgb_val_min[   1]  = 0,
    .cnt[           1]  = 36,       .next_cnt_dir[  1]  = 6,
    .cnt_unit[      1]  = 1,        .cnt_max_prd[   1]  = 108,
    .pu_cnt_start[  1]  = 0,        .pu_cnt_end[    1]  = 0,
    .keep_cnt_start[1]  = 0,        .keep_cnt_end[  1]  = 54,
    .pd_cnt_start[  1]  = 54,       .pd_cnt_end[    1]  = 54,
//b:
    .rgb_val_max[   2]  = 255,      .rgb_val_min[   2]  = 0,
    .cnt[           2]  = 72,       .next_cnt_dir[  2]  = 6,
    .cnt_unit[      2]  = 1,        .cnt_max_prd[   2]  = 108,
    .pu_cnt_start[  2]  = 0,        .pu_cnt_end[    2]  = 0,
    .keep_cnt_start[2]  = 0,        .keep_cnt_end[  2]  = 54,
    .pd_cnt_start[  2]  = 54,       .pd_cnt_end[    2]  = 54,
};
static struct led_rgb_t mode2_led_rgb = {
    .mode_idx           = 2,
    .div_sec_num        = 6,
    .sec_led_num        = 18,
    .cnt_freq           = 1,
//r:
    .rgb_val_max[   0]  = 255,      .rgb_val_min[   0]  = 0,
    .cnt[           0]  = 0,        .next_cnt_dir[  0]  = -5,
    .cnt_unit[      0]  = 1,        .cnt_max_prd[   0]  = 90,
    .pu_cnt_start[  0]  = 0,        .pu_cnt_end[    0]  = 0,
    .keep_cnt_start[0]  = 0,        .keep_cnt_end[  0]  = 30,
    .pd_cnt_start[  0]  = 30,       .pd_cnt_end[    0]  = 30,
//g:
    .rgb_val_max[   1]  = 255,      .rgb_val_min[   1]  = 0,
    .cnt[           1]  = 30,       .next_cnt_dir[  1]  = -5,
    .cnt_unit[      1]  = 1,        .cnt_max_prd[   1]  = 90,
    .pu_cnt_start[  1]  = 0,        .pu_cnt_end[    1]  = 0,
    .keep_cnt_start[1]  = 0,        .keep_cnt_end[  1]  = 30,
    .pd_cnt_start[  1]  = 30,       .pd_cnt_end[    1]  = 30,
//b:
    .rgb_val_max[   2]  = 255,      .rgb_val_min[   2]  = 0,
    .cnt[           2]  = 60,       .next_cnt_dir[  2]  = -5,
    .cnt_unit[      2]  = 1,        .cnt_max_prd[   2]  = 90,
    .pu_cnt_start[  2]  = 0,        .pu_cnt_end[    2]  = 0,
    .keep_cnt_start[2]  = 0,        .keep_cnt_end[  2]  = 30,
    .pd_cnt_start[  2]  = 30,       .pd_cnt_end[    2]  = 30,
};
static struct led_rgb_t mode3_led_rgb = {
    .mode_idx           = 3,
    .div_sec_num        = 6,
    .sec_led_num        = 18,
    .cnt_freq           = 1,
//r:
    .rgb_val_max[   0]  = 255,      .rgb_val_min[   0]  = 0,
    .cnt[           0]  = 0,        .next_cnt_dir[  0]  = 2,
    .cnt_unit[      0]  = 1,        .cnt_max_prd[   0]  = 108,
    .pu_cnt_start[  0]  = 0,        .pu_cnt_end[    0]  = 0,
    .keep_cnt_start[0]  = 0,        .keep_cnt_end[  0]  = 36,
    .pd_cnt_start[  0]  = 36,       .pd_cnt_end[    0]  = 36,
//g:
    .rgb_val_max[   1]  = 255,      .rgb_val_min[   1]  = 0,
    .cnt[           1]  = 36,       .next_cnt_dir[  1]  = 2,
    .cnt_unit[      1]  = 1,        .cnt_max_prd[   1]  = 108,
    .pu_cnt_start[  1]  = 0,        .pu_cnt_end[    1]  = 0,
    .keep_cnt_start[1]  = 0,        .keep_cnt_end[  1]  = 36,
    .pd_cnt_start[  1]  = 36,       .pd_cnt_end[    1]  = 36,
//b:
    .rgb_val_max[   2]  = 255,      .rgb_val_min[   2]  = 0,
    .cnt[           2]  = 72,       .next_cnt_dir[  2]  = 2,
    .cnt_unit[      2]  = 1,        .cnt_max_prd[   2]  = 108,
    .pu_cnt_start[  2]  = 0,        .pu_cnt_end[    2]  = 0,
    .keep_cnt_start[2]  = 0,        .keep_cnt_end[  2]  = 36,
    .pd_cnt_start[  2]  = 36,       .pd_cnt_end[    2]  = 36,
};
static struct led_rgb_t mode4_led_rgb = {
    .mode_idx           = 4,
    .div_sec_num        = 6,
    .sec_led_num        = 18,
    .cnt_freq           = 1,
//r:
    .rgb_val_max[   0]  = 255,      .rgb_val_min[   0]  = 0,
    .cnt[           0]  = 0,        .next_cnt_dir[  0]  = -12,
    .cnt_unit[      0]  = 1,        .cnt_max_prd[   0]  = 108,
    .pu_cnt_start[  0]  = 0,        .pu_cnt_end[    0]  = 12,
    .keep_cnt_start[0]  = 12,       .keep_cnt_end[  0]  = 24,
    .pd_cnt_start[  0]  = 24,       .pd_cnt_end[    0]  = 36,
//g:
    .rgb_val_max[   1]  = 255,      .rgb_val_min[   1]  = 0,
    .cnt[           1]  = 36,       .next_cnt_dir[  1]  = -12,
    .cnt_unit[      1]  = 1,        .cnt_max_prd[   1]  = 108,
    .pu_cnt_start[  1]  = 0,        .pu_cnt_end[    1]  = 12,
    .keep_cnt_start[1]  = 12,       .keep_cnt_end[  1]  = 24,
    .pd_cnt_start[  1]  = 24,       .pd_cnt_end[    1]  = 36,
//b:
    .rgb_val_max[   2]  = 255,      .rgb_val_min[   2]  = 0,
    .cnt[           2]  = 72,       .next_cnt_dir[  2]  = -12,
    .cnt_unit[      2]  = 1,        .cnt_max_prd[   2]  = 108,
    .pu_cnt_start[  2]  = 0,        .pu_cnt_end[    2]  = 12,
    .keep_cnt_start[2]  = 12,       .keep_cnt_end[  2]  = 24,
    .pd_cnt_start[  2]  = 24,       .pd_cnt_end[    2]  = 36,
};
static struct led_rgb_t mode5_led_rgb = {
    .mode_idx           = 5,
    .div_sec_num        = 6,
    .sec_led_num        = 18,
    .cnt_freq           = 1,
//r:
    .rgb_val_max[   0]  = 255,      .rgb_val_min[   0]  = 0,
    .cnt[           0]  = 0,        .next_cnt_dir[  0]  = 2,
    .cnt_unit[      0]  = 1,        .cnt_max_prd[   0]  = 108,
    .pu_cnt_start[  0]  = 0,        .pu_cnt_end[    0]  = 0,
    .keep_cnt_start[0]  = 0,        .keep_cnt_end[  0]  = 2,
    .pd_cnt_start[  0]  = 2,        .pd_cnt_end[    0]  = 2,
//g:
    .rgb_val_max[   1]  = 255,      .rgb_val_min[   1]  = 0,
    .cnt[           1]  = 36,       .next_cnt_dir[  1]  = 2,
    .cnt_unit[      1]  = 1,        .cnt_max_prd[   1]  = 108,
    .pu_cnt_start[  1]  = 0,        .pu_cnt_end[    1]  = 0,
    .keep_cnt_start[1]  = 0,        .keep_cnt_end[  1]  = 2,
    .pd_cnt_start[  1]  = 2,        .pd_cnt_end[    1]  = 2,
//b:
    .rgb_val_max[   2]  = 255,      .rgb_val_min[   2]  = 0,
    .cnt[           2]  = 72,       .next_cnt_dir[  2]  = 2,
    .cnt_unit[      2]  = 1,        .cnt_max_prd[   2]  = 108,
    .pu_cnt_start[  2]  = 0,        .pu_cnt_end[    2]  = 0,
    .keep_cnt_start[2]  = 0,        .keep_cnt_end[  2]  = 2,
    .pd_cnt_start[  2]  = 2,        .pd_cnt_end[    2]  = 2,
};
static struct led_rgb_t mode6_led_rgb = {
    .mode_idx           = 6,
    .div_sec_num        = 4,
    .sec_led_num        = 6,
    .cnt_freq           = 1,
//r:
    .rgb_val_max[   0]  = 255,      .rgb_val_min[   0]  = 200,
    .cnt[           0]  = 0,        .next_cnt_dir[  0]  = -18,
    .cnt_unit[      0]  = 1,        .cnt_max_prd[   0]  = 48,
    .pu_cnt_start[  0]  = 0,        .pu_cnt_end[    0]  = 0,
    .keep_cnt_start[0]  = 0,        .keep_cnt_end[  0]  = 24,
    .pd_cnt_start[  0]  = 24,        .pd_cnt_end[    0]  = 24,
    .next_sec_cnt_phase[0] = 18,
//g:
    .rgb_val_max[   1]  = 128,      .rgb_val_min[   1]  = 32,
    .cnt[           1]  = 0,        .next_cnt_dir[  1]  = 18,
    .cnt_unit[      1]  = 0,        .cnt_max_prd[   1]  = 108,
    .pu_cnt_start[  1]  = 0,        .pu_cnt_end[    1]  = 0,
    .keep_cnt_start[1]  = 0,        .keep_cnt_end[  1]  = 1,
    .pd_cnt_start[  1]  = 1,        .pd_cnt_end[    1]  = 108,
};
static struct led_rgb_t mode7_led_rgb = {
    .mode_idx           = 7,
    .div_sec_num        = 6,
    .sec_led_num        = 18,
    .cnt_freq           = 1,
//r:
    .rgb_val_max[   0]  = 255,      .rgb_val_min[   0]  = 255,
};
struct led_rgb_t *led_rgb_table[] = {
    &mode0_led_rgb,//running water lamp
    &mode1_led_rgb,//running water lamp
    &mode2_led_rgb,//running water lamp
    &mode3_led_rgb,//running water lamp
    &mode4_led_rgb,//running water lamp
    &mode5_led_rgb,//running water lamp
    &mode6_led_rgb,//for 4x6 fire effects
    &mode7_led_rgb,//Used to display the frequency energy of the song
};

extern spectrum_fft_hdl *spec_hdl;
static short db_data_old[32];
static short led_on_table[32];
/*
 *@brief To obtain spectrum energy, the board-level header file must define the audio macro #define AUDIO_SPECTRUM_CONFIG 1 //Frequency response energy value acquisition interface
 *@param p structure parameters of the audio interface
 */
void led_get_spectrum(void *p)
{
    spectrum_fft_hdl *hdl = p;
    if (hdl) {
        u8 db_num = audio_spectrum_fft_get_num(hdl);//Get the number of spectrums
        short *db_data = audio_spectrum_fft_get_val(hdl);//Get the storage spectrum value address
        if (!db_data) {
            return;
        }
        for (int i = 0; i < db_num; i++) {
            if (i < 32) {
                led_on_table[i] = db_data[i] - db_data_old[i];
                db_data_old[i] = db_data[i];
            }
        }
    }
}

/*
 *@brief The number of lights on a section of light strip
 *@param led_rgb The mode structure parameter
 *@param sec_num Which section of the light strip
 *@return The number of lights that can be turned on
 */
int get_led_sec_on_num(struct led_rgb_t *led_rgb, int sec_num)
{
    int on_num = led_rgb->sec_led_num;
    switch (led_rgb->mode_idx) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    case 5:
        break;
    case 6:
        break;
    case 7:
        if (spec_hdl) {
            short sum0 = 0;
            short sum1 = 0;
            int tmp = 32 / led_rgb->div_sec_num;
            for (short i = 0; i < tmp; i ++) {
                sum0 += led_on_table[i + sec_num * tmp];
                sum1 += db_data_old[i + sec_num * tmp];
            }
            sum0 /= 5;
            sum1 /= 5;
            short num = ((sum1 * led_rgb->sec_led_num / 90) + sum0);
            if (num < 0) {
                num = 0;
            }
            on_num = num % led_rgb->sec_led_num;
        }
        break;
    }
    return on_num;
}

/*
 *@brief Constrains the CNT value to be within the period value
 *@param led_rgb The mode structure parameter
 *@param color color number: 0, red 1, green 2, blue
 *@param cnt The count value corresponding to the color
 *@return mapped value
 */
int get_map_cnt(struct led_rgb_t *led_rgb, int colour, int cnt)
{
    if (led_rgb->cnt_max_prd[colour] == 0) {
        return 0;
    }
    while (cnt < 0) {
        cnt += led_rgb->cnt_max_prd[colour];
    }
    cnt %= led_rgb->cnt_max_prd[colour];
    return cnt;
}

/*
 *@brief Convert CNT values to RGB values
 *@param led_rgb The mode structure parameter
 *@param color color number: 0, red 1, green 2, blue
 *@param cnt The count value corresponding to the color
 *@return corresponding color brightness value
 */
u8 led_cnt_to_rgb_val(struct led_rgb_t *led_rgb, int colour, int cnt)
{
    u8 rgb_val = led_rgb->rgb_val_min[colour];
    int tmp_cnt = 0;
    int i = colour;
    int rgb_val_delta = led_rgb->rgb_val_max[i] - led_rgb->rgb_val_min[i];
    if ((led_rgb->pu_cnt_start[i] <= cnt) && (cnt < led_rgb->pu_cnt_end[i])) {              //Increasing interval
        tmp_cnt = cnt - led_rgb->pu_cnt_start[i] + 1;
        rgb_val = led_rgb->rgb_val_min[i] + (tmp_cnt * rgb_val_delta / (led_rgb->pu_cnt_end[i] - led_rgb->pu_cnt_start[i]));
    } else if ((led_rgb->keep_cnt_start[i] <= cnt) && (cnt < led_rgb->keep_cnt_end[i])) {   //high maintenance range
        rgb_val = led_rgb->rgb_val_max[i];
    } else if ((led_rgb->pd_cnt_start[i] <= cnt) && (cnt < led_rgb->pd_cnt_end[i])) {       //Decreasing interval
        tmp_cnt = led_rgb->pd_cnt_end[i] - cnt - 1;
        rgb_val = led_rgb->rgb_val_min[i] + (tmp_cnt * rgb_val_delta / (led_rgb->pd_cnt_end[i] - led_rgb->pd_cnt_start[i]));
    }
    return rgb_val;
}

/*
 *@brief Update RGB DMA buf data and send it out to update the light strip
 *@param led_rgb The mode structure parameter
 *@param cnt basic beat count value
 */
void led_rgb_upgrade(struct led_rgb_t *led_rgb, int cnt)
{
    u8 r_val = 0;
    u8 g_val = 0;
    u8 b_val = 0;
    if ((cnt % led_rgb->cnt_freq) == 0) {
        led_rgb->cnt[0] = get_map_cnt(led_rgb, 0, led_rgb->cnt[0] + led_rgb->cnt_unit[0]);
        led_rgb->cnt[1] = get_map_cnt(led_rgb, 1, led_rgb->cnt[1] + led_rgb->cnt_unit[1]);
        led_rgb->cnt[2] = get_map_cnt(led_rgb, 2, led_rgb->cnt[2] + led_rgb->cnt_unit[2]);
        for (int i = 0; i < led_rgb->div_sec_num; i ++) {
            int led_on_num = get_led_sec_on_num(led_rgb, i);
            for (int j = 0; j < led_rgb->sec_led_num; j ++) {
                r_val = led_cnt_to_rgb_val(led_rgb, 0, get_map_cnt(led_rgb, 0, led_rgb->cnt[0] + (i * led_rgb->next_sec_cnt_phase[0] + j) * led_rgb->next_cnt_dir[0]));
                g_val = led_cnt_to_rgb_val(led_rgb, 1, get_map_cnt(led_rgb, 1, led_rgb->cnt[1] + (i * led_rgb->next_sec_cnt_phase[1] + j) * led_rgb->next_cnt_dir[1]));
                b_val = led_cnt_to_rgb_val(led_rgb, 2, get_map_cnt(led_rgb, 2, led_rgb->cnt[2] + (i * led_rgb->next_sec_cnt_phase[2] + j) * led_rgb->next_cnt_dir[2]));
                if (j >= led_on_num) {
                    r_val = 0;
                    g_val = 0;
                    b_val = 0;
                }
                led_rgb_to_buf(r_val, g_val, b_val, led_rgb_val_buf, i * led_rgb->sec_led_num + j);
            }
        }
        led_send_rgbbuf(led_rgb_val_buf, led_rgb->div_sec_num * led_rgb->sec_led_num);
    }
}

/*
 *@brief Regular polling of each mode
 */
void led_rgb_scan(void *priv)
{
    static u32 step_cnt = 0;
    static u32 mode_idx = 0;
    static struct led_rgb_t *led_rgb = NULL;
    if ((step_cnt % 800) == 0) { //8s
        step_cnt = 0;
        led_rgb = led_rgb_table[mode_idx];
        mode_idx ++;
        if (mode_idx >= (sizeof(led_rgb_table) / 4)) {
            mode_idx = 0;
        }
    }
    led_rgb_upgrade(led_rgb, step_cnt);
    step_cnt ++;
}

void my_led_test(void)
{
    printf("******************  led test  *******************\n");
    led_init();
    sys_timer_add(NULL, led_rgb_scan, 10);
    sys_timer_add(spec_hdl, led_get_spectrum, 100);//Get energy value regularly
}

#endif

