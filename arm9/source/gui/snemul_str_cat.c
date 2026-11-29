#include "typedefsTGDS.h"
#include "dsregs.h"
#include "dsregs_asm.h"

sint8*  g_snemulds_str_cat[] = 
{
		"FS Iniciant el sistema...\n",			/* 0 */
		"FS Error, continuar igualment...\n",				/* 1 */
		"FS Succés!\n",				/* 2 */
		"",								/* 3 */
		"SNEmulDS 0.6 versió d'aniversari, "
		"1997-2007: SNEmul fa 10 anys!",	/* 4 */
		"Crèdits:",								/* 5 */
		"",								/* 6 */
		"",								/* 7 */
		"",								/* 8 */
		"",								/* 9 */
		"Confirmar \001",							/* 10 */
		"Cancel·lar \002",						/* 11 */
		"Aplicar \003",						/* 12 */
		"Guardar \004",						/* 13 */
		"",								/* 14 */
		"",								/* 15 */
		"",								/* 16 */
		"",								/* 17 */
		"",								/* 18 */
		"",								/* 19 */
		"Seleccionar ROM",					/* 20 */
		"Carregar Partida",					/* 21 */
		"Guardar Partida",					/* 22 */
		"Opcions",						/* 23 */
		"SPC Jukebox",						/* 24 */
		"Opcions Avançades",						/* 25 */		
		"",								/* 26 */
		"Reset",						/* 27 */
		"Save SRAM",					/* 28 */
		"",								/* 29 */		
		"Sò activat",				/* 30 */
		"Sò desactivat",				/* 31 */
		"Velocitat:",						/* 32 */
		"VBlank disabled ",					/* 33 */
		"VBlank fast ",					/* 34 */
		"VBlank full ",								/* 35 */
		"Opcions del Screen Layout",		/* 36 */
		"Opcions de Backgrounds i Sprites",	/* 37 */
		"Optimització",				/* 38 */		
		"Sense Optimització",					/* 39 */
		"Optimització per cicles",				/* 40 */
		"Interrompre Optimització",			/* 41 */
		"Totes les Optimitzacions",				/* 42 */
		"",							/* 43 */
		"HUD:",					/* 44 */
		"normal",				/* 45 */
		"ajustar",				/* 46 */
		"ajustar més",			/* 47 */
		"",							/* 48 */
		"PosicióY:",					/* 49 */
		"Central",			/* 50 */
		"Dalt",				/* 51 */
		"Baix",			/* 52 */
		"+24",							/* 53 */
		"Escala:",							/* 54 */
		"sense escala",		/* 55 */
		"mitjana",			/* 56 */
		"pantalla completa",		/* 57 */
		"Capes afectades per HUD:",							/* 58 */
		"",							/* 59 */
		"",		/* 60 */
		"",			/* 61 */
		"Les backgrounds i els sprites poden ser ordenades automàticament "
		"o tu pots seleccionar el ordre "
		"(el numero més baix, es el que te una prioritat més alta).",	/* 62 */
		"",							/* 63 */
		"",							/* 64 */		
		"Ordenar automaticament",			/* 65 */
		"Capes #%d",					/* 66 */
		"Sprites",					/* 67 */
		"",							/* 68 */
		"desactivat",						/* 69 */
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
		"Guardar SRAM",	/* 82 */
		"",							/* 83 */
		"",							/* 84 */
		"Usar memory pak",			/* 85 */
		"",							/* 86 */
		"Partida guardada amb èxit", /* 87 */
		"",							/* 88 */
		"",							/* 89 */
		"Títol:",					/* 90 */
		"Tamany:",					/* 91 */
		"Tipus de ROM:",				/* 92 */
		"Regió:",					/* 93 */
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
		"Camera que segueix un sprite",	/* 112 */
		"Seleccionar sprite",	/* 113 */
		"Seguir el sprite triat",	/* 114 */
		"Si es perd el sprite:",	/* 115 */
		"congelar la pantalla",	/* 116 */
		"tornar a l'opcio YScroll",	/* 117 */
		"Sprite triat: #%d",	/* 118 */
		"Cap sprite triat",	/* 119 */
		"ESQ/DRETA: canviar de sprite",	/* 120 */
		"A: confirmar   B: cancelar",	/* 121 */
		"No hi ha sprites en pantalla. B: tornar",	/* 122 */
		"Treu l'escalat primer. B: tornar",	/* 123 */
		"Ajustes del joc desats",	/* 124 */
		"ERROR: no s'ha pogut desar",	/* 125 */
		"Moviment:",	/* 126 */
		"suau",	/* 127 */
		"instantani",	/* 128 */
		"Sprites ancorats",	/* 129 */
		"Ancorar i moure sprites",	/* 130 */
		"Ancoratge activat",	/* 131 */
		"Treure tots",	/* 132 */
		"Sprites ancorats: %d",	/* 133 */
		"Nomes funciona sense escalat",	/* 134 */
		"[TRIAR]  grup %d de 4",	/* 135 */
		"[MOURE]  grup %d de 4",	/* 136 */
		"Sprites al grup: %d",	/* 137 */
		"Ajust  X:%d  Y:%d",	/* 138 */
		"CREUETA: moure (R: rapid)",	/* 139 */
		"X: ajust 0   Y: triar",	/* 140 */
		"No hi ha sprites",	/* 141 */
		"Llista plena (32 sprites)",	/* 142 */
		"Aquest sprite: lliure",	/* 143 */
		"Aquest sprite: grup %d",	/* 144 */
		"ESQ/DRETA: sprite L/R: grup",	/* 145 */
		"A: ancorar/deixar  Y: moure",	/* 146 */
		"START: acceptar  B: cancelar",	/* 147 */
		"Saltar esperes:",	/* 148 */
		"No",	/* 149 */
		"Segur",	/* 150 */
		"Agressiu",	/* 151 */
		"X: alcada: nomes igual",	/* 152 */
		"X: alcada: +/-%d",	/* 153 */
		"X: alcada: qualsevol",	/* 154 */
		"Limitar a velocitat normal",	/* 155 */
		"Ancorar subcapes",	/* 156 */
		"[SUBCAPA] prioritat %d",	/* 157 */
		"Sprites: %d  exclosos: %d",	/* 158 */
		"Sense ancorar",	/* 159 */
		"Ancorada al grup %d",	/* 160 */
		"ESQ/DRE: triar subcapa",	/* 161 */
		"A: canviar grup   Y: moure",	/* 162 */
		"X: excloure sprites",	/* 163 */
		"Tria abans un grup amb A",	/* 164 */
		"[EXCLOURE] prioritat %d",	/* 165 */
		"Excloure per: paleta",	/* 166 */
		"Excloure per: grafic",	/* 167 */
		"Excloure per: posicio",	/* 168 */
		"Aquest sprite: inclos",	/* 169 */
		"Aquest sprite: exclos",	/* 170 */
		"Aquest sprite: ancorat a part",	/* 171 */
		"A canviaria %d sprites",	/* 172 */
		"ESQ/DRE: sprite  X: tipus",	/* 173 */
		"A: excloure/incloure  Y: enrere",	/* 174 */
		"Llista plena (24 regles)",	/* 175 */
		"No hi ha sprites aqui ara",	/* 176 */
};

