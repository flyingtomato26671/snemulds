#include "typedefsTGDS.h"
#include "dsregs.h"
#include "dsregs_asm.h"

sint8*  g_snemulds_str_nl[] = 
{
    "FS initialisatie...\n",      /* 0 */
    "FS fout, toch doorgaan...\n",        /* 1 */
    "FS gelukt!\n",       /* 2 */
    "",               /* 3 */
    "SNEmulDS 0.6 verjaardags editie, "
    "1997-2007: SNEmul is 10 jaar oud!", /* 4 */
    "Credits:",               /* 5 */
    "",               /* 6 */
    "",               /* 7 */
    "",               /* 8 */
    "",               /* 9 */
    "Ok \001",              /* 10 */
    "Annuleren \002",            /* 11 */
    "Toepassen \003",           /* 12 */
    "Opslaan \004",            /* 13 */
    "",               /* 14 */
    "",               /* 15 */
    "",               /* 16 */
    "",               /* 17 */
    "",               /* 18 */
    "",               /* 19 */
    "ROM kiezen",         /* 20 */
    "Spelsituatie laden",         /* 21 */
    "Spelsituatie opslaan",         /* 22 */
    "Opties",            /* 23 */
    "SPC Muziekspeler",            /* 24 */
    "Geavanceerd",           /* 25 */    
    "",               /* 26 */
    "Herstarten",            /* 27 */
    "SRAM opslaan",          /* 28 */
    "",               /* 29 */    
    "Geluid aan",        /* 30 */
    "Geluid uit",       /* 31 */
    "Snelheid:",           /* 32 */
		"VBlank disabled ",					/* 33 */
		"VBlank fast ",					/* 34 */
		"VBlank full ",								/* 35 */
    "Schermindeling opties",    /* 36 */
    "Achtergronden & sprite opties",  /* 37 */
    "Snelheid hacks:",       /* 38 */    
    "Geen hacks",         /* 39 */
    "Cycle hacks",       /* 40 */
    "Interrupt hacks",      /* 41 */
    "Alle hacks",       /* 42 */
    "",             /* 43 */
    "Schermteksten:",         /* 44 */
    "Normaal",       /* 45 */
    "Ingedrukt",       /* 46 */
    "Meer ingedrukt",      /* 47 */
    "",             /* 48 */
    "Schermpositie:",         /* 49 */
    "Midden",     /* 50 */
    "Boven",        /* 51 */
    "Onder",     /* 52 */
    "+24",             /* 53 */
    "Schaal:",             /* 54 */
    "Normaal",   /* 55 */
    "Bijna passend",     /* 56 */
    "Schermvullend",    /* 57 */
    "Layers affected by HUD:",             /* 58 */
    "",             /* 59 */
    "",   /* 60 */
    "",     /* 61 */
    "Achtergronden en sprites kunnen automatisch worden gesorteerd "
    "of je kunt de volgorde zelf instellen "
    "(een lager getal betekent een hogere prioriteit).", /* 62 */
    "",             /* 63 */
    "",             /* 64 */    
    "Automatische volgorde",     /* 65 */
    "Laag #%d",          /* 66 */
    "Sprites",          /* 67 */
    "",             /* 68 */
    "UIT",            /* 69 */
    "0",            /* 70 */
    "1",            /* 71 */
    "2",            /* 72 */
    "3",            /* 73 */
    "4",            /* 74 */
    "5",            /* 75 */
    "6",            /* 76 */
    "7",            /* 77 */    
    "8",            /* 78 */
    "9",            /* 79 */
    " ",            /* 80 */
    "X",            /* 81 */
    "SRAM opslaan",  /* 82 */
    "",             /* 83 */
    "",             /* 84 */
    "Gebruik het memory pak",     /* 85 */
    "",             /* 86 */
    "Spelsituatie is opgeslagen", /* 87 */
    "",             /* 88 */
    "",             /* 89 */
    "Titel:",         /* 90 */
    "Grootte:",          /* 91 */
    "ROM Type:",        /* 92 */
    "Land:",         /* 93 */
	"",							/* 94 */
	"",							/* 95 */
	"GFX config",				/* 96 */
	"Priority per tile for:",	/* 97 */
	"None",						/* 98 */
	"BG1",						/* 99 */
	"BG2",						/* 100 */
	"Block priority:",			/* 101 */
	"on",						/* 102 */
	"off",						/* 103 */	
	"Blank tile:",				/* 104 */
	"Fix graphics",				/* 105 */
	"BG%d",						/* 106 */
	"BG%d(low)",				/* 107 */
	"Sprites %d",				/* 108 */			
	"Config ",				/* 109 */	
	"Reset now ",				/* 110 */
	"GBA Macro Mode",				/* 111 */
		"Sprite camera",	/* 112 */
		"Select sprite",	/* 113 */
		"Follow the selected sprite",	/* 114 */
		"If the sprite is lost:",	/* 115 */
		"freeze the screen",	/* 116 */
		"go back to the YScroll option",	/* 117 */
		"Selected sprite: #%d",	/* 118 */
		"No sprite selected",	/* 119 */
		"LEFT/RIGHT: change sprite",	/* 120 */
		"A: confirm   B: cancel",	/* 121 */
		"No sprites on screen. B: back",	/* 122 */
		"Turn scaling off first. B: back",	/* 123 */
		"Game settings saved",	/* 124 */
		"ERROR: could not save settings",	/* 125 */
		"Motion:",	/* 126 */
		"smooth",	/* 127 */
		"instant",	/* 128 */
		"Anchored sprites",	/* 129 */
		"Anchor and move sprites",	/* 130 */
		"Anchoring enabled",	/* 131 */
		"Remove all",	/* 132 */
		"Anchored sprites: %d",	/* 133 */
		"Only works without scaling",	/* 134 */
		"[CHOOSE]  group %d of 4",	/* 135 */
		"[MOVE]  group %d of 4",	/* 136 */
		"Sprites in group: %d",	/* 137 */
		"Offset  X:%d  Y:%d",	/* 138 */
		"D-PAD: move  (R: faster)",	/* 139 */
		"X: offset 0   Y: choose",	/* 140 */
		"No sprites on screen",	/* 141 */
		"List full (32 sprites)",	/* 142 */
		"This sprite: not anchored",	/* 143 */
		"This sprite: group %d",	/* 144 */
		"LEFT/RIGHT: sprite  L/R: group",	/* 145 */
		"A: anchor/release   Y: move",	/* 146 */
		"START: accept   B: cancel",	/* 147 */
		"Skip waits:",	/* 148 */
		"Off",	/* 149 */
		"Safe",	/* 150 */
		"Aggressive",	/* 151 */
		"X: height: same only",	/* 152 */
		"X: height: +/-%d",	/* 153 */
		"X: height: any",	/* 154 */
		"Limit to normal speed",	/* 155 */
		"Anchor sprite priorities",	/* 156 */
		"[LAYER] priority %d",	/* 157 */
		"Sprites: %d  left out: %d",	/* 158 */
		"Not anchored",	/* 159 */
		"Anchored to group %d",	/* 160 */
		"LEFT/RIGHT: priority",	/* 161 */
		"A: change group   Y: move",	/* 162 */
		"X: leave out sprites",	/* 163 */
		"Choose a group with A first",	/* 164 */
		"[LEAVE OUT] priority %d",	/* 165 */
		"Leave out by: palette",	/* 166 */
		"Leave out by: graphic",	/* 167 */
		"Leave out by: position",	/* 168 */
		"This sprite: included",	/* 169 */
		"This sprite: left out",	/* 170 */
		"This sprite: own anchor",	/* 171 */
		"A would change %d sprites",	/* 172 */
		"LEFT/RIGHT: sprite  X: kind",	/* 173 */
		"A: out/in   Y: back",	/* 174 */
		"List full (24 rules)",	/* 175 */
		"No sprites here now",	/* 176 */
};