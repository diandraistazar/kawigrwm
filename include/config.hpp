using std::vector, std::array;

struct Configuration{
/* Gaps */
int gaps = 8;
array<int, 2> minmax_gaps = {0, 350};

/* Tags */
const unsigned int default_tag = 1;
const unsigned int tags = 4;

/* Layouts settings */
int box_length_layout = 2;

/*Layouts*/
const LayoutCODE default_layout = TILING_HORIZONTAL_LAYOUT;
const vector<LayoutCODE> layouts = {
	TILING_HORIZONTAL_LAYOUT,
	TILING_VERTICAL_LAYOUT,
	TILING_BOX_LAYOUT,
};

/* Modifers */
#define MOD    Mod4Mask
#define ALT    Mod1Mask
#define SHIFT  ShiftMask

#define STR(a) { .s = (const void*)(a) }
#define INT(a) { .i = (a) }
#define FLT(a) { .f = (a) }
#define NOARG  {0}

/* Keyboard keybind */
// ! please, use lower case for keysym
const vector<Key> keys = {
// mod         keysym           code	 arg
	{MOD|SHIFT,XK_e,            EXIT,    NOARG },
	{MOD|SHIFT,XK_q,            KILL,    NOARG },
	{MOD,      XK_j,            FOCUS,   INT(-1)},
	{MOD,      XK_k,            FOCUS,   INT(1)},
	
	// Adjust gaps
	{MOD|SHIFT,XK_equal,        ADJGAPS, INT(6)},
	{MOD|SHIFT,XK_minus,        ADJGAPS, INT(-6)},

	// Spawn program
	{MOD,      XK_Return,       SPAWN,   STR("alacritty")},
	{0,        XK_F9,           SPAWN,   STR("do-it.sh volume dec")},
	{0,        XK_F10,          SPAWN,   STR("do-it.sh volume inc")},
	{MOD|SHIFT,XK_F10,          SPAWN,   STR("do-it.sh volume mute")},
	{0,        XK_F7,           SPAWN,   STR("do-it.sh brightness dec")},
	{0,        XK_F8,           SPAWN,   STR("do-it.sh brightness inc")},

	// Adjust Workspace
	{MOD,      XK_1,            CHGWORK, INT(1)},
	{MOD,      XK_2,            CHGWORK, INT(2)},
	{MOD,      XK_3,            CHGWORK, INT(3)},
	{MOD,      XK_4,            CHGWORK, INT(4)},
	{MOD|SHIFT,XK_1,            MOVWIN,  INT(1)},
	{MOD|SHIFT,XK_2,            MOVWIN,  INT(2)},
	{MOD|SHIFT,XK_3,            MOVWIN,  INT(3)},
	{MOD|SHIFT,XK_4,            MOVWIN,  INT(4)},
	
	// Layout
	{MOD,      XK_i,            CHGLAY,  INT(-1)},
	{MOD,      XK_p,            CHGLAY,  INT(1)},
	{MOD,      XK_equal,        ADJLAY,  INT(1)},
	{MOD,      XK_minus,        ADJLAY,  INT(-1)},
};

const vector<Button> buttons = {
	{MOD,      Button1,  MOVRESZ,   INT(-1)},
	{MOD,      Button3,  MOVRESZ,   INT(1)},
};
};
