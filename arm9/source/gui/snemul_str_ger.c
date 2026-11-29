#include "typedefsTGDS.h"
#include "dsregs.h"
#include "dsregs_asm.h"

sint8*  g_snemulds_str_ger[] = 
{
		"FS Initialisierung...\n",			/* 0 */
		"FS Fehler, trotzdem fortfahren...\n",				/* 1 */
		"FS erfolgreich!\n",				/* 2 */
		"",								/* 3 */
		"SNEmulDS 0.6 Geburtstagsausgabe, "
		"1997-2007: SNEmul wird 10 Jahre alt!",	/* 4 */
		"Credits:",								/* 5 */
		"",								/* 6 */
		"",								/* 7 */
		"",								/* 8 */
		"",								/* 9 */
		"Ok \001",							/* 10 */
		"Abbrechen \002",						/* 11 */
		"Übernehmen \003",						/* 12 */
		"Speichern \004",						/* 13 */
		"",								/* 14 */
		"",								/* 15 */
		"",								/* 16 */
		"",								/* 17 */
		"",								/* 18 */
		"",								/* 19 */
		"ROM auswählen",					/* 20 */
		"Spielstand laden",					/* 21 */
		"Spielstand speichern",					/* 22 */
		"Optionen",						/* 23 */
		"SPC Jukebox",						/* 24 */
		"Erweitert",						/* 25 */		
		"",								/* 26 */
		"Reset",						/* 27 */
		"SRAM speichern",					/* 28 */
		"",								/* 29 */		
		"Sound an",				/* 30 */
		"Sound aus",				/* 31 */
		"Geschwindigkeit:",						/* 32 */
		"VBlank disabled ",					/* 33 */
		"VBlank fast ",					/* 34 */
		"VBlank full ",								/* 35 */
		"Bildschirm Optionen",		/* 36 */
		"Hintergrund & Sprites Optionen",	/* 37 */
		"Speed Hacks:",				/* 38 */		
		"Keine Hacks",					/* 39 */
		"Hacks Zykeln",				/* 40 */
		"Hacks Unterbrechen",			/* 41 */
		"Full Hacks",				/* 42 */
		"",							/* 43 */
		"HUD:",					/* 44 */
		"normal",				/* 45 */
		"quetschen",				/* 46 */
		"stark quetschen",			/* 47 */
		"",							/* 48 */
		"YScroll:",					/* 49 */
		"mitte",			/* 50 */
		"oben",				/* 51 */
		"unten",			/* 52 */
		"+24",							/* 53 */
		"Skalieren:",							/* 54 */
		"keine skalierung",		/* 55 */
		"mittel",			/* 56 */
		"vollbild",		/* 57 */
		"Layers affected by HUD:",							/* 58 */
		"",							/* 59 */
		"",		/* 60 */
		"",			/* 61 */
		"Die hintergründe und Sprites werden automatisch angeordnet "
		"du kannst sie aber auch selber ordnen "
		"(je niedriger die Nummer, desto höher die Priorität).",	/* 62 */
		"",							/* 63 */
		"",							/* 64 */		
		"Automatische Anordnung",			/* 65 */
		"Ebene #%d",					/* 66 */
		"Sprites",					/* 67 */
		"",							/* 68 */
		"AUS",						/* 69 */
		"0",						/* 70 */
		"1",						/* 71 */
		"2",						/* 72 */
		"3",						/* 73 */
		"4",						/* 74 */
		"5",						/* 75 */
		"6",						/* 76 */
		"7",						/* 77 */		
		"8",						/* 78 */
		"9",						/* 79 */
		" ",						/* 80 */
		"X",						/* 81 */
		"SRAM Speicherung",	/* 82 */
		"",							/* 83 */
		"",							/* 84 */
		"Memory Pak benutzen",			/* 85 */
		"",							/* 86 */
		"Spielstand erfolgreich gespeichert", /* 87 */
		"",							/* 88 */
		"",							/* 89 */
		"Name:",					/* 90 */
		"Größe:",					/* 91 */
		"ROM Typ:",				/* 92 */
		"Sprache:",					/* 93 */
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

