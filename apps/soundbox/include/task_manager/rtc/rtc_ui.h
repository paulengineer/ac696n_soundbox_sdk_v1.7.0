//==================================================================================//
//                        			RTC mode data structure //
//==================================================================================//
/*
Display content, the display content is fixed in each mode, and the enumeration is finite;
*/
enum rtc_menu_mode {
    UI_RTC_ACTION_SHOW_TIME,   //Show time
    UI_RTC_ACTION_SHOW_DATE,   //Show date
    UI_RTC_ACTION_YEAR_SET,    //year setting
    UI_RTC_ACTION_MONTH_SET,   //Month settings
    UI_RTC_ACTION_DAY_SET,     //day setting
    UI_RTC_ACTION_HOUR_SET,    //time setting
    UI_RTC_ACTION_MINUTE_SET,  //Settings
    UI_RTC_ACTION_ALARM_UP,    //Alarm rings
    UI_RTC_ACTION_STRING_SET,//Set character
};

struct ui_rtc_time {
    u16 Year;
    u8 Month;
    u8 Day;
    u8 Hour;
    u8 Min;
    u8 Sec;
};


struct ui_rtc_display {
    enum rtc_menu_mode rtc_menu; //Used to choose whether to flash/steady on;
    struct ui_rtc_time time;
    const char *str;
};


struct ui_rtc_display *rtc_ui_get_display_buf();


