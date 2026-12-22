/*
 * The game's variables in its data segment that are known, by their offset
 * in it. Written by tools/dg_names.py, which says where each name comes from.
 */
#ifndef DG_NAMES_H
#define DG_NAMES_H
#define DG_ITEMS                     0x11f6 /* the items (weapons, then accessories): 48 records of 0x34 bytes, price +4, bundle +6 */
#define DG_ITEM_NAMES                0x1f90 /* the items' names: the first 48 of DG_TEXTS, as DG_ITEMS */
#define DG_TEXTS                     0x1f90 /* the game's texts: 286 far pointers */
#define DG_AI_KIND_NAMES             0x2074 /* the kinds of computer player's names (Moron, Shooter ...) */
#define DG_CFG_BIOS_KEYBOARD         0x502e /* setting BIOS_KEYBOARD in scorch.cfg (word) */
#define DG_KBD_STATE                 0x5034 /* its keyboard handler's state (INT 9) */
#define DG_CFG_MAXPLAYERS            0x50d4 /* setting MAXPLAYERS in scorch.cfg (word) */
#define DG_CFG_TEAM_MODE             0x50ea /* setting TEAM_MODE in scorch.cfg (word) */
#define DG_CFG_FAST_COMPUTERS        0x50ee /* setting FAST_COMPUTERS in scorch.cfg (word) */
#define DG_CFG_CHANGING_WIND         0x50fa /* setting CHANGING_WIND in scorch.cfg (word) */
#define DG_CFG_EXTRA_DIRT            0x50fc /* setting EXTRA_DIRT in scorch.cfg (word) */
#define DG_CFG_USELESS_ITEMS         0x50fe /* setting USELESS_ITEMS in scorch.cfg (word) */
#define DG_CFG_LOWMEM                0x510a /* setting LOWMEM in scorch.cfg (word) */
#define DG_CFG_SKY                   0x5110 /* setting SKY in scorch.cfg (word) */
#define DG_CFG_EXPLOSION_SCALE       0x5112 /* setting EXPLOSION_SCALE in scorch.cfg (word) */
#define DG_CFG_DAMAGE_TANKS_ON_IMPACT 0x5114 /* setting DAMAGE_TANKS_ON_IMPACT in scorch.cfg (word) */
#define DG_CFG_FALLING_DELAY         0x5116 /* setting FALLING_DELAY in scorch.cfg (word) */
#define DG_CFG_TALKING_TANKS         0x5118 /* setting TALKING_TANKS in scorch.cfg (word) */
#define DG_CFG_TALK_PROBABILITY      0x511a /* setting TALK_PROBABILITY in scorch.cfg (word) */
#define DG_CFG_TALK_DELAY            0x511c /* setting TALK_DELAY in scorch.cfg (word) */
#define DG_CFG_TUNNELLING            0x513a /* setting TUNNELLING in scorch.cfg (word) */
#define DG_CFG_HOSTILE_ENVIRONMENT   0x513c /* setting HOSTILE_ENVIRONMENT in scorch.cfg (word) */
#define DG_CFG_EDGES_EXTEND          0x513e /* setting EDGES_EXTEND in scorch.cfg (word) */
#define DG_CFG_FIRE_DELAY            0x5140 /* setting FIRE_DELAY in scorch.cfg (word) */
#define DG_CFG_STATUS_BAR            0x5142 /* setting STATUS_BAR in scorch.cfg (word) */
#define DG_CFG_FLY_SOUND             0x5146 /* setting FLY_SOUND in scorch.cfg (word) */
#define DG_CFG_SCORING               0x5148 /* setting SCORING in scorch.cfg (word) */
#define DG_CFG_FREE_MARKET           0x514a /* setting FREE_MARKET in scorch.cfg (word) */
#define DG_CFG_RANDOM_LAND           0x5150 /* setting RANDOM_LAND in scorch.cfg (word) */
#define DG_CFG_ELASTIC               0x5156 /* setting ELASTIC in scorch.cfg (word) */
#define DG_CFG_SUSPEND_DIRT          0x5158 /* setting SUSPEND_DIRT in scorch.cfg (word) */
#define DG_WIND                      0x515a /* the wind, as the status line shows it */
#define DG_CFG_MAX_WIND              0x515c /* setting MAX_WIND in scorch.cfg (word) */
#define DG_CFG_COMPUTERS_BUY         0x515e /* setting COMPUTERS_BUY in scorch.cfg (word) */
#define DG_CFG_MAXROUNDS             0x5160 /* setting MAXROUNDS in scorch.cfg (word) */
#define DG_CFG_FALLING_TANKS         0x5162 /* setting FALLING_TANKS in scorch.cfg (word) */
#define DG_CFG_TRACE                 0x5168 /* setting TRACE in scorch.cfg (word) */
#define DG_CFG_INITIAL_CASH          0x516a /* setting INITIAL_CASH in scorch.cfg (dword) */
#define DG_CFG_LAND1                 0x516e /* setting LAND1 in scorch.cfg (word) */
#define DG_CFG_LAND2                 0x5170 /* setting LAND2 in scorch.cfg (word) */
#define DG_CFG_FLATLAND              0x5172 /* setting FLATLAND in scorch.cfg (word) */
#define DG_CFG_AIR_VISCOSITY         0x5180 /* setting AIR_VISCOSITY in scorch.cfg (word) */
#define DG_CUR_TANK                  0x5182 /* far pointer: the tank whose turn it is (the turn routine keeps its tank here) */
#define DG_CFG_DIE_COMMENTS          0x5188 /* setting DIE_COMMENTS in scorch.cfg (word) */
#define DG_CFG_PLAY_MODE             0x5188 /* setting PLAY_MODE in scorch.cfg (word) */
#define DG_CFG_ARMS                  0x518a /* setting ARMS in scorch.cfg (word) */
#define DG_CFG_PLAY_ORDER            0x519c /* setting PLAY_ORDER in scorch.cfg (word) */
#define DG_CFG_BOMB_ICON             0x51a2 /* setting BOMB_ICON in scorch.cfg (word) */
#define DG_TK_TAB                    0x6734 /* the tank shapes' sizes */
#define DG_PAL_BUF                   0x6862 /* the colour table being set (hal.c) */
#define DG_MODES                     0x6b66 /* the screen modes: records of 0x44 bytes */
#define DG_MODE_COUNT                0x6dca /* how many screen modes */
#define DG_CFG_GRAPHICS_MODE         0x6e26 /* setting GRAPHICS_MODE in scorch.cfg (word) */
#define DG_CFG_MOUSE_RATE            0x6e44 /* setting MOUSE_RATE in scorch.cfg (word) */
#define DG_FG_COLOR                  0x99c9 /* the graphics library: the colour (byte) */
#define DG_FG_COLORW                 0x99ca /* the graphics library: the colour twice (VESA fills) */
#define DG_FG_VSEG                   0x9a48 /* the graphics library: the picture segment of getimage/putimage */
#define DG_FG_RBANK                  0x9fd4 /* the graphics library: far pointer, switch the bank for reading */
#define DG_FG_WBANK                  0x9fdc /* the graphics library: far pointer, switch the bank for writing */
#define DG_FG_PITCH                  0xb964 /* the graphics library: bytes per row */
#define DG_FG_PLANES                 0xbb20 /* the graphics library: Mode X map masks */
#define DG_FG_LBANK                  0xbb31 /* the graphics library: VESA, the line's current bank */
#define DG_KEY_BUF_HEAD              0xd0b2 /* its key buffer */
#define DG_KEYS_HELD                 0xd2be /* its tables of keys held */
#define DG_TANKS                     0xd568 /* the tanks' records, 0xCA bytes each (DG_TANKS + 0xCA * n), fields TANK_* */
#define DG_TIMER_TICKS               0xee78 /* the game's timer tick count (its INT 8 handler) */
#define DG_CFG_POINTER               0xef44 /* setting POINTER in scorch.cfg (word) */
#define DG_CFG_SOUND                 0xef46 /* setting SOUND in scorch.cfg (word) */
#define TANK_RED                     0x1c   /* in a tank's record: its colour, red (0 to 63) */
#define TANK_GREEN                   0x1e   /* its colour, green */
#define TANK_BLUE                    0x20   /* its colour, blue */
#define TANK_TEAM                    0x30   /* its team, from 0 (the scores screen's "Team %d" is it plus one) */
#define TANK_ANGLE                   0x92   /* its angle (the status line's "Angle") */
#define TANK_MAXPOWER                0x9c   /* the most power it can have (1000 at full health) */
#define TANK_POWER                   0x9e   /* its power (the status line's "Power") */
#define TANK_ITEMS                   0xb2   /* far pointer to its count of each item, a word each in DG_ITEMS order */
#define TANK_NAME                    0xb6   /* far pointer to its name */
#define TANK_SCORE                   0xba   /* its score, a big number (the score routine gives it, but with SCORING 2) */
#define TANK_CASH                    0xbe   /* its cash, a big number (0c07:02c4 sets one from a long; INITIAL_CASH at the start) */
#endif
