#ifndef __FONT_OUT_H__
#define __FONT_OUT_H__

#include "generic/typedef.h"
#include "font/font_all.h"

/**
 * @brief Open the font library
 *
 * @param info: font information
 * @param language: language
 *
 * @returns TRUE: Open successfully FALSE: Open failed
 */
struct font_info *font_open(struct font_info *info, u8 language);
/**
 * @brief Get character width
 *
 * @param info
 * @param str
 * @param strlen
 *
 * @returns
 */
u16 font_text_width(struct font_info *info, u8 *str, u16 strlen);
u16 font_textw_width(struct font_info *info, u8 *str, u16 strlen);
u16 font_textu_width(struct font_info *info, u8 *str, u16 strlen);

/**
 * @brief font internal code display interface
 *
 * @param info
 * @param str
 * @param strlen
 *
 * @returns
 */
u16 font_textout(struct font_info *info, u8 *str, u16 strlen, u16 x, u16 y);
/**
 * @brief font unicode display interface
 *
 * @param info
 * @param str
 * @param strlen
 * @paramx
 * @param y
 *
 * @returns
 */
u16 font_textout_unicode(struct font_info *info, u8 *str, u16 strlen, u16 x, u16 y);
/**
 * @brief font utf8 display interface
 *
 * @param info
 * @param str
 * @param strlen
 * @param x
 * @param y
 *
 * @returns
 */
u16 font_textout_utf8(struct font_info *info, u8 *str, u16 strlen, u16 x, u16 y);
/**
 * @brief utf8 to internal code
 *
 * @param info
 * @param utf8
 * @param utf8len
 * @param ansi
 *
 * @returns
 */
u16 font_utf8toansi(struct font_info *info, u8 *utf8, u16 utf8len, u8 *ansi);
/**
 * @brief utf16 to internal code
 *
 * @param info
 * @param utf
 * @paramlen
 * @param ansi
 *
 * @returns
 */
u16 font_utf16toansi(struct font_info *info, u8 *utf, u16 len, u8 *ansi);
/**
 * @brief utf8 change utf16
 *
 * @param info
 * @param utf8
 * @param utf8len
 * @param utf16
 *
 * @returns
 */
u16 font_utf8toutf16(struct font_info *info, u8 *utf8, u16 utf8len, u16 *utf16);
/**
 * @brief font closed
 *
 * @param info
 */
void font_close(struct font_info *info);

#endif
