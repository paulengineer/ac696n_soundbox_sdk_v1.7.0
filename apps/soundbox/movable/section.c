#include "app_config.h"

1:
#if (TCFG_CODE_RUN_RAM_FM_MODE)
#if (!TCFG_LED7_RUN_RAM)
.gpio_ram
.LED_code
#endif

.usr_timer_code
.timer_code
.cbuf_code
.fm_data_code
.pcm_code
.audio_dec_pcm_code
.audio_track_code
.stream_code_nor_run		// Data stream common output processing
.mixer_code_nor_run			// Mixer data flow pass-through output
.audio_codec_code			// Decoding task flow
.audio_codec_code_read_file	// Decode read file
.audio_src_code_nor_run		// audio_src run processing
.src_base_code_nor_run		// src_base run processing
.audio_dac_code_nor_run		// audio_dac common output operation processing
.audio_cfifo_code_nor_run	// audio_cfifo normal operation processing

#endif

2:
#if (AUDIO_EFFECTS_VBASS_AT_RAM)
.vbss_code
.audio_vbass_code
#endif

3:
#if (TCFG_VM_SPI_CODE_AT_RAM_DYANMIC)
.spi_code
#endif

4:
#if (AUDIO_EFFECTS_DRC_AT_RAM)
.drc_run_code
.sw_drc_code
.drc_code
#endif

