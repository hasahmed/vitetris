#include <string.h>
#include "menu.h"
#include "internal.h"
#include "../constants.h"
#include "../input/input.h"
#include "../textgfx/textgfx.h"
#include "../draw/draw.h"
#include "../lang.h"

#if TWOPLAYER
int player_ = 0;
#endif

static int inp_keypr(int i)
{
	const char keypr[NUM_INPUT_KEYS] = {MVUP, MVDOWN, MVLEFT, MVRIGHT, A_BTN, B_BTN,
				MVUP, A_BTN, B_BTN, HARDDROP, MVDOWN};
	int k = keypr[i];
	if (player_)
		k |= player_==1 ? PLAYER_1 : PLAYER_2;
	if (i >= NUM_MENU_KEYS)
		k |= IN_GAME;
	return k;
}

void inp_printkeys(int dev, int x, int y)
{
	const char *k;
	int i;
	x += KEY_DISPLAY_WIDTH;
	setcurs(x, y);
	for (i = 0; i < NUM_INPUT_KEYS; i++) {
		k = getkeyfor_str(dev, inp_keypr(i));
		printstr(k);
		putnchars(' ', KEY_DISPLAY_WIDTH - strlen(k));
		if (i == NUM_MENU_KEYS-1) {
			x += MENU_INPUT_COL_SPACING;
			setcurs(x, y);
		} else
			newln(x);
	}
}

static int inp_setcurs(int x, int y, int i)
{
	if (i >= NUM_MENU_KEYS) {
		x += MENU_INPUT_SECOND_COL_OFFSET;
		i -= NUM_MENU_KEYS;
	}
	setcurs(x, y+i);
	return x;
}

void inputsetup_menu(int pl, int x, int y)
{
	const char *menu[NUM_INPUT_KEYS] = {
		" Up", "Dwn", "Lft", "Rgt", "  A", "  B",
		" Rotate ", " Rot cw ", NULL, "Harddrop", "Softdrop"
	};
	char rot_acw[ROTATION_STRING_SIZE] = " Rot acw";
	int dev = 0;
	int i = 0;
	int xx, k;
#ifdef JOYSTICK
	int devlist = num_joyst;
	if (devlist) {
		i = -1;
		setcurs(x, y);
		newln(x);
		y++;
	}
#endif
	spellword(rot_acw+ROTATION_ACW_SPELLWORD_OFFSET);
	menu[ROTATION_ACW_MENU_INDEX] = rot_acw;
	drawmenu(menu, NUM_MENU_KEYS, i, x, y, NULL);
	drawmenu(menu+NUM_MENU_KEYS, NUM_INGAME_KEYS, -1, x+MENU_INPUT_SECOND_COL_OFFSET, y, NULL);
#ifdef TWOPLAYER
	player_ = pl;
#endif
	while (1) {
#ifdef JOYSTICK
		if (devlist && i==-1) {
			if (!inp_devlist(&dev, x, y-INPUT_BOX_BORDER_OFFSET))
				return;
			printmenuitem(menu[0], 1);
			i = 0;
		}
#endif
		inp_printkeys(dev, x, y);
		xx = inp_setcurs(x, y, i);
		refreshwin(-1);
		k = setkeymapping(dev, inp_keypr(i));
#ifdef JOYSTICK
		if (devlist && (k==MVUP && !i || k=='\t' && i==NUM_INPUT_KEYS-1)) {
			printmenuitem(menu[i], 0);
			i = -1;
			continue;
		}
#endif
		if (k==MVUP && !i)
			k = MVDOWN;
		else if (k==MVDOWN && i==NUM_INPUT_KEYS-1) {
			printmenuitem(menu[NUM_INPUT_KEYS-1], 0);
			inp_setcurs(x, y, i=0);
			printmenuitem(menu[0], 1);
			continue;
		}
		switch (handle_menuitem_2cols(menu, NUM_INPUT_KEYS, &i, NUM_MENU_KEYS,
					      xx, y+i%NUM_MENU_KEYS, NULL, k)) {
		case 0:
		case 2:
			return;
		case 3:
			inp_setcurs(x, y, i);
			printmenuitem(menu[i], 1);
		}
	}
}

#ifndef NO_MENU
static void printhelp(int x, int y)
{
	setcurs(x, y);
	printstr("ESC to clear, TAB to skip,");  newln(x);
	printstr("ENTER to return");
}

void inputsetup_box(int pl, int x, int y)
{
	int h = INPUT_MENU_HEIGHT;
#ifdef JOYSTICK
	if (num_joyst)
		h++;
#endif
	clearbox(x-INPUT_BOX_BORDER_OFFSET, y, 0, h+INPUT_BOX_HEIGHT_PADDING);
	printhelp(x+INPUT_BOX_PADDING_X, y+h+INPUT_BOX_PADDING_Y);
	setcurs(x, y);
	printmenuitem("Input Setup", 1);
#ifdef TWOPLAYER
	if (!pl)
		printstr(" single");
	printstr(" player");
	if (pl)
		putch(pl+'0');
#endif
	drawbox(x, y+INPUT_BOX_BORDER_OFFSET, OPTIONS_BOX_WIDTH, h, NULL);
	inputsetup_menu(pl, x+INPUT_BOX_BORDER_OFFSET, y+INPUT_BOX_PADDING_Y);
	clearbox(x, y, 0, h+INPUT_BOX_HEIGHT_PADDING);
}
#endif
