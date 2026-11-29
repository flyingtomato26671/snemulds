/*
 * SNEmulDS portuguese translation
 * by MsK`
 */

 #include "typedefsTGDS.h"
#include "dsregs.h"
#include "dsregs_asm.h"

sint8*  g_snemulds_str_pt[] = 
{
		"Inicializando o sistema...\n",			/* 0 */
		"Falhado, continua na mesma...\n",				/* 1 */
		"Sistema inicializado corretamente!\n",				/* 2 */
		"",								/* 3 */
		"SNEmulDS 0.6 especial aniversário, "
		    "1997-2007: SNEmul tem 10 anos!",	/* 4 */
		"Créditos:",								/* 5 */		
		"",								/* 6 */
		"",								/* 7 */
		"",								/* 8 */
		"",							/* 9 */
		"Confirmar \001",							/* 10 */
		"Anular \002",						/* 11 */
		"Aplicar \003",								/* 12 */
		"Guardar \004",							/* 13 */
		"",								/* 14 */
		"",								/* 15 */
		"",								/* 16 */
		"",								/* 17 */
		"",								/* 18 */
		"",								/* 19 */
		"Escolher o jogo",					/* 20 */
		"Cargar jogo",					/* 21 */
		"Guardar jogo",					/* 22 */
		"Opcões",						/* 23 */
		"Jukebox SPC",						/* 24 */
		"Avançada",						/* 25 */
		"",								/* 26 */
		"Reset",						/* 27 */
		"Guardar SRAM",					/* 28 */
		"",								/* 29 */		
		"Som ativado",						/* 30 */
		"Som desativado",					/* 31 */
		"Velocidade:",						/* 32 */
		"VBlank disabled ",					/* 33 */
		"VBlank fast ",					/* 34 */
		"VBlank full ",								/* 35 */
		"Opções ecrã",					/* 36 */
		"Opções décors et sprites",					/* 37 */
		"Optimizações:",				/* 38 */
		"Nenhuma optimização",					/* 39 */
		"Optimizações dos ciclos",				/* 40 */
		"Optimizações dos interrupts",			/* 41 */
		"Todas as optimizações",				/* 42 */
		"",							/* 43 */
		"HUD:",							/* 44 */
		"normal",				/* 45 */
		"esmagado",				/* 46 */
		"muito esmagado",			/* 47 */
		"",							/* 48 */
		"Vertical:",							/* 49 */
		"meio",			/* 50 */
		"cima",				/* 51 */
		"baixo",			/* 52 */
		"+24",							/* 53 */
		"Deformação:",							/* 54 */
		"nenhuma",		/* 55 */
		"ligeira",			/* 56 */
		"fullscreen",		/* 57 */
		"Layers affected by HUD:",							/* 58 */
		"",							/* 59 */
		"",		/* 60 */
		"",			/* 61 */
		"Os planos e os sprites podem ser ordernados automaticamente, "
		    "ou então pode escolher a ordem (maís o valor é fraco, maís a "
		    "prioridade é grande).", /* 62 */
		"",							/* 63 */
		"",							/* 64 */		
		"Ordem dos planos e dos sprites automática",	/* 65 */
		"Plano %d",					/* 66 */
		"Sprites",						/* 67 */
		"",							/* 68 */
		"escondido",						/* 69 */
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
		" ",							/* 80 */
		"X",						/* 81 */
		"A guardar para a SRAM",	/* 82 */
		"",							/* 83 */
		"",							/* 84 */
		"Usa uma extensão de memória",			/* 85 */
		"",							/* 86 */
		"Partida guardada", /* 87 */
		"",							/* 88 */
		"",							/* 89 */
		"Título:",					/* 90 */
		"Tamanho:",					/* 91 */
		"Tipo de ROM:",				/* 92 */
		"País:",					/* 93 */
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