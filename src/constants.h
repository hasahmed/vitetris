/* constants.h - Centralized magic number definitions */
#ifndef CONSTANTS_H
#define CONSTANTS_H

/* Input timing constants (milliseconds) */
#define INPUT_POLL_INTERVAL 55
#define KEYPRESS_WAIT_TIMEOUT 100
#define KEYPRESS_BLOCK_TIMEOUT 1000
#define TERM_RESIZE_CHECK_INTERVAL 80
#define NETWORK_WAIT_TIMEOUT 500

/* Game board dimensions */
#define BOARD_WIDTH 10
#define BOARD_HEIGHT 20
#define BOARD_HEIGHT_24LINE 24
#define BOARD_VISIBLE_HEIGHT 19
#define BOARD_X_OFFSET 11
#define BOARD_LEFT_MARGIN 9

/* Buffer sizes */
#define CONFIG_LINE_BUFFER_SIZE 80
#define CONFIG_KEY_BUFFER_SIZE 12
#define HOSTNAME_BUFFER_SIZE 84
#define FILENAME_BUFFER_SIZE 16
#define HISCORE_LINE_BUFFER_SIZE 16
#define MAX_PATH_BUFFER 320

/* Input keypress constants */
#define NUM_INPUT_KEYS 11
#define NUM_INPUT_KEY_NAMES 12
#define INPUT_CHR_MAX 10
#define KEYPRESS_MASK 63

/* High score constants */
#define MAX_HISCORES 10
#define HISCORE_NAME_WIDTH 12

/* Network constants */
#define DEFAULT_NETWORK_PORT 34034
#define MAX_PORT_NUMBER 65535
#define MAX_PLAYERLIST 10

/* Terminal/Display constants */
#define MIN_TERM_WIDTH 32
#define MIN_TERM_HEIGHT 20
#define DEFAULT_TERM_HEIGHT_24 24

/* Menu layout constants */
#define MENU_INPUT_COL_SPACING 17
#define MENU_INPUT_SECOND_COL_OFFSET 12
#define MENU_NUM_ITEMS 11
#define MENU_PANEL_Y 12
#define STARTUP_MENU_Y 7
#define OPTIONS_BOX_WIDTH 31
#define OPTIONS_BOX_HEIGHT 10

/* Encoding/Decoding constants */
#define ENCODE_TERMINATOR 60
#define ENCODE_INVALID_CHAR 254
#define ENCODE_INVALID_CHAR2 255
#define ENCODE_BASE_OFFSET 20
#define ENCODE_BASE_OFFSET2 44
#define ENCODE_BASE_OFFSET3 50
#define ENCODE_BASE_OFFSET4 64
#define ENCODE_BASE_OFFSET5 97
#define ENCODE_BASE_OFFSET6 127
#define ENCODE_RANGE1_END 15
#define ENCODE_RANGE2_END 40
#define ENCODE_RANGE3_START 44
#define ENCODE_RANGE3_END 50

/* 2-player constants */
#define TWOPLAYER_COL_OFFSET_35 35
#define TWOPLAYER_SEPARATOR_Y 10
#define MAX_GARBAGE_LINES 12
#define GARBAGE_OVERFLOW_OFFSET 12

/* Color constants */
#define NUM_COLORS 10
#define BOARD_FRAME_COLOR_ACTIVE 17
#define TETROMINO_OVERLAY_OFFSET 10

/* Board drawing dimensions */
#define BOARD_DRAW_WIDTH 20
#define BOARD_DRAW_HEIGHT 20
#define BOARD_TOP_Y 3
#define BOARD_FRAME_UNDERSCORE_WIDTH 5
#define STATS_Y_1P 10
#define PANEL_Y_SPACING 4
#define STATS_SCORE_Y 2
#define STATS_LEVEL_Y 6
#define STATS_LINES_Y 10
#define NEXT_X_OFFSET_1P 1
#define NEXT_Y_1P 15
#define DRAW_PANEL_X_2P 17

#endif /* CONSTANTS_H */
