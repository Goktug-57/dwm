/* See LICENSE file for copyright and license details. */

/* appearance */
static const unsigned int borderpx  = 0;        /* border pixel of windows */
static const int startwithgaps	     = 1;	 /* 1 means gaps are used by default */
static const unsigned int gappx     = 5;       /* default gap between windows in pixels */
static const unsigned int snap      = 32;       /* snap pixel */
static const int showbar            = 12;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
static const char *fonts[]          = { ":size=15" };
static const char dmenufont[]       = "JetBrainsMono Nerd Font:size=13";
static const char col_gray1[]       = "#222222";
static const char col_gray2[]       = "#444444";
static const char col_gray3[]       = "#bbbbbb";
static const char col_gray4[]       = "#eeeeee";
static const char col_cyan[]        = "#005577";
#include "/home/goktug/.cache/wal/colors-wal-dwm.h"
/*static const char *colors[][3]      = {
	//               fg         bg         border   
	[SchemeNorm] = { col_gray3, col_gray1, col_gray2 },
	[SchemeSel]  = { col_gray4, col_cyan,  col_cyan  },
}; */

/* tagging */
static const char *tags[] = { "", "", "", "", "", "6", "", "8", "", " "};

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class      			instance    title       tags mask     isfloating   monitor */
	{ "Brave-browser",  NULL,       NULL,       1 << 2,       0,           -1 },
	{ "steam",          NULL, 			NULL, 			1 << 4, 			0, 					 -1 },
	{ "Steam",          NULL, 			NULL, 			1 << 4, 			0, 					 -1 },
	{ "steamwebhelper", NULL, 			NULL, 			1 << 4, 			0, 					 -1 },
	{ "steamwebhelper", "steam", 		NULL, 			1 << 4, 			0, 					 -1 },
	{ "Spotify",  			NULL,       NULL,       1 << 3,       0,           -1 },
	//{ "st",  						NULL,       NULL,       1 << 9,       0,           -1 },
};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 1;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },
#define SESSION_FILE "/tmp/dwm-session"

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

#include <X11/XF86keysym.h>
/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-fn", dmenufont, "-nb", col_gray1, "-nf", col_gray3, "-sb", col_cyan, "-sf", col_gray4, NULL };
static const char *termcmd[]  = { "st", NULL };
static const char *rofi[] = {"rofi", "-show", "drun", "-theme", "~/.config/rofi/config.rasi", NULL};
static const char *screenlock[] = {"slock", NULL};//{"betterlockscreen", "-l", NULL};
static const char *brave[] = {"brave-browser", NULL};
static const char *filemanager[] = {"nautilus", NULL};
static const char *wp[] = {"wallpapermenu", NULL};
static const char *tr[] = {"setxkbmap", "tr", NULL};
static const char *us[] = {"setxkbmap" ,"us" , NULL};
static const char *ssa[] = {"screenshot", "-a", NULL};
static const char *ssf[] = {"screenshot", "-f", NULL};

#include "movestack.c"
static const Key keys[] = {
	/* modifier                     key        function        argument */
	{ MODKEY,                       XK_d,      spawn,          {.v = rofi } },
	{ MODKEY,                       XK_Return, spawn,          {.v = termcmd } },
	{ MODKEY|ShiftMask, 						XK_w,  		 spawn, 				 {.v = wp } },
	{ MODKEY,                       XK_b,      togglebar,      {0} }, 			 // toggle bar 
	{ MODKEY,                       XK_Right,  focusstack,     {.i = +1 } }, // change focus
	{ MODKEY,                       XK_Left,   focusstack,     {.i = -1 } }, // change focus
	{ MODKEY|ShiftMask,             XK_Right,  movestack,      {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_Left,   movestack,      {.i = -1 } },
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },
	{ MODKEY,                       XK_p,      incnmaster,     {.i = -1 } },
	{ MODKEY|ControlMask,           XK_Left,   setmfact,       {.f = -0.05} },
	{ MODKEY|ControlMask,           XK_Right,  setmfact,       {.f = +0.05} },
	{ MODKEY,                       XK_z,      zoom,           {0} },
	{ MODKEY,                       XK_Tab,    view,           {0} },
	{ MODKEY|ShiftMask,             XK_q,      killclient,     {0} },
	{ MODKEY,                       XK_t,      setlayout,      {.v = &layouts[0]} },
	{ MODKEY|ShiftMask,             XK_f,      setlayout,      {.v = &layouts[1]} },
	{ MODKEY,                       XK_m,      setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                       XK_space,  setlayout,      {0} },
	{ MODKEY, 					  					XK_f,      togglefullscr,  {0} },
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, {0} },
	{ MODKEY, 											XK_minus,  setgaps, 			 {.i = -5 } },
	{ MODKEY, 											XK_equal,  setgaps, 			 {.i = +5 } },
	{ MODKEY|ShiftMask, 						XK_minus,  setgaps, 			 {.i = GAP_RESET } },
	{ MODKEY|ShiftMask, 						XK_equal,  setgaps, 			 {.i = GAP_TOGGLE} },
	{ MODKEY|ShiftMask,                       XK_Tab,      view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)
	TAGKEYS(                        XK_0,                      9)
	{ MODKEY|ShiftMask,             XK_e,      quit,           {0} },
	{ MODKEY|ShiftMask, 						XK_r, 		 quit, 					 {1} },
	{ MODKEY|ShiftMask, 						XK_x,      spawn, 				 {.v = screenlock} },
	{ MODKEY|ShiftMask, 						XK_b,      spawn, 				 {.v = brave} },
	{ MODKEY|ShiftMask, 						XK_n,      spawn, 				 {.v = filemanager} },
	{ MODKEY|ShiftMask, 						XK_t,      spawn, 				 {.v = tr} },
	{ MODKEY|ShiftMask, 						XK_u,      spawn, 				 {.v = us} },
	{ MODKEY|ShiftMask, 						XK_a,      spawn, 				 {.v = ssa} },
	{ MODKEY|ShiftMask, 						XK_s,      spawn, 				 {.v = ssf} },

	/* Backlight controls */
  { 0, XF86XK_MonBrightnessUp,         spawn, SHCMD("brightnessctl set +10%") },    /* brightness up */
  { 0, XF86XK_MonBrightnessDown,       spawn, SHCMD("brightnessctl set 10%-") },    /* brightness down */

    /* Audio controls */
  { 0, XF86XK_AudioRaiseVolume,        spawn, SHCMD("pactl set-sink-volume @DEFAULT_SINK@ +10%") },
  { 0, XF86XK_AudioLowerVolume,        spawn, SHCMD("pactl set-sink-volume @DEFAULT_SINK@ -10%") },
  { 0, XF86XK_AudioMute,               spawn, SHCMD("pactl set-sink-mute @DEFAULT_SINK@ toggle") },
	{ 0, XF86XK_AudioMicMute,            spawn, SHCMD("pactl set-source-mute @DEFAULT_SOURCE@ toggle") },

    /* Media keys */
  { 0, XF86XK_AudioPlay,               spawn, SHCMD("playerctl --player=spotify play-pause") },
	{ 0, XF86XK_AudioNext,               spawn, SHCMD("playerctl next") },
  { 0, XF86XK_AudioPrev,               spawn, SHCMD("playerctl --player=brave play-pause") },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};

