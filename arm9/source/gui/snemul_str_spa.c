#include "typedefsTGDS.h"
#include "dsregs.h"
#include "dsregs_asm.h"

sint8*  g_snemulds_str_spa[] = 
{
		"Inicializando FS...\n",			/* 0 */
		"Fallo en FS, continúa igualmente...\n",				/* 1 */
		"¡FS Inicializado!\n",				/* 2 */
		"",								/* 3 */
		"SNEmulDS 0.6 Edición de Aniversario, "
		"1997-2007: ¡SNEmul tiene ya 10 años!",	/* 4 */
		"Créditos:",								/* 5 */
		"",								/* 6 */
		"",								/* 7 */
		"",								/* 8 */
		"",								/* 9 */
		"Ok \001",							/* 10 */
		"Cancelar \002",						/* 11 */
		"Aplicar \003",						/* 12 */
		"Guardar \004",						/* 13 */
		"",								/* 14 */
		"",								/* 15 */
		"",								/* 16 */
		"",								/* 17 */
		"",								/* 18 */
		"",								/* 19 */
		"Seleccionar ROM",					/* 20 */
		"Cargar Juego",					/* 21 */
		"Guardar Juego",					/* 22 */
		"Opciones",						/* 23 */
		"SPC Jukebox",						/* 24 */
		"Avanzado",						/* 25 */		
		"",								/* 26 */
		"Reset",						/* 27 */
		"Guardar SRAM",					/* 28 */
		"",								/* 29 */		
		"Sonido Habilitado",				/* 30 */
		"Sonido Deshabilitado",				/* 31 */
		"Velocidad:",						/* 32 */
		"VBlank disabled ",					/* 33 */
		"VBlank fast ",					/* 34 */
		"VBlank full ",								/* 35 */
		"Opciones de pantalla",		/* 36 */
		"Opciones de Fondos y Sprites",	/* 37 */
		"Hacks de Velocidad:",				/* 38 */		
		"Sin Hacks",					/* 39 */
		"Cycles Hacks",				/* 40 */
		"Interrumpir Hacks",			/* 41 */
		"Todos los Hacks",				/* 42 */
		"",							/* 43 */
		"HUD:",					/* 44 */
		"normal",				/* 45 */
		"ajustar",				/* 46 */
		"ajustar más",			/* 47 */
		"",							/* 48 */
		"YScroll:",					/* 49 */
		"medio",			/* 50 */
		"alto",				/* 51 */
		"bajo",			/* 52 */
		"+24",							/* 53 */
		"Escalado:",							/* 54 */
		"sin escalado",		/* 55 */
		"medio",			/* 56 */
		"pantalla completa",		/* 57 */
		"Capas afectadas por HUD:",							/* 58 */
		"",							/* 59 */
		"",		/* 60 */
		"",			/* 61 */
		"Los fondos y los Sprites pueden ser ordenados automáticamente "
		"o puedes escoger tu el orden "
		"(el número más bajo, significa una prioridad más alta).",	/* 62 */
		"",							/* 63 */
		"",							/* 64 */		
		"Orden automático",			/* 65 */
		"Capa #%d",					/* 66 */
		"Sprites",					/* 67 */
		"",							/* 68 */
		"OFF",						/* 69 */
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
		"Guardado de SRAM",	/* 82 */
		"",							/* 83 */
		"",							/* 84 */
		"Utiliza la expansión de memoria",			/* 85 */
		"",							/* 86 */
		"Partida guardada correctamente", /* 87 */
		"",							/* 88 */
		"",							/* 89 */
		"Título:",					/* 90 */
		"Tamaño:",					/* 91 */
		"Tipo de ROM:",				/* 92 */
		"Territorio:",					/* 93 */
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
		"Camara que sigue un sprite",	/* 112 */
		"Seleccionar sprite",	/* 113 */
		"Seguir el sprite elegido",	/* 114 */
		"Si se pierde el sprite:",	/* 115 */
		"congelar la pantalla",	/* 116 */
		"volver a la opcion YScroll",	/* 117 */
		"Sprite elegido: #%d",	/* 118 */
		"Ningun sprite elegido",	/* 119 */
		"IZQ/DER: cambiar de sprite",	/* 120 */
		"A: confirmar   B: cancelar",	/* 121 */
		"No hay sprites en pantalla. B: volver",	/* 122 */
		"Quita el escalado primero. B: volver",	/* 123 */
		"Ajustes del juego guardados",	/* 124 */
		"ERROR: no se pudo guardar",	/* 125 */
		"Movimiento:",	/* 126 */
		"suave",	/* 127 */
		"instantaneo",	/* 128 */
		"Sprites anclados",	/* 129 */
		"Anclar y mover sprites",	/* 130 */
		"Anclado activado",	/* 131 */
		"Quitar todos",	/* 132 */
		"Sprites anclados: %d",	/* 133 */
		"Solo funciona sin escalado",	/* 134 */
		"[ELEGIR]  grupo %d de 4",	/* 135 */
		"[MOVER]  grupo %d de 4",	/* 136 */
		"Sprites en el grupo: %d",	/* 137 */
		"Ajuste  X:%d  Y:%d",	/* 138 */
		"CRUZ: mover  (R: rapido)",	/* 139 */
		"X: ajuste 0   Y: elegir",	/* 140 */
		"No hay sprites en pantalla",	/* 141 */
		"Lista llena (32 sprites)",	/* 142 */
		"Este sprite: libre",	/* 143 */
		"Este sprite: grupo %d",	/* 144 */
		"IZQ/DER: sprite  L/R: grupo",	/* 145 */
		"A: anclar/soltar   Y: mover",	/* 146 */
		"START: aceptar   B: cancelar",	/* 147 */
		"Saltar esperas:",	/* 148 */
		"No",	/* 149 */
		"Seguro",	/* 150 */
		"Agresivo",	/* 151 */
		"X: altura: solo igual",	/* 152 */
		"X: altura: +/-%d",	/* 153 */
		"X: altura: cualquiera",	/* 154 */
		"Limitar a velocidad normal",	/* 155 */
		"Anclar subcapas",	/* 156 */
		"[SUBCAPA] prioridad %d",	/* 157 */
		"Sprites: %d  excluidos: %d",	/* 158 */
		"Sin anclar",	/* 159 */
		"Anclada en el grupo %d",	/* 160 */
		"IZQ/DER: elegir subcapa",	/* 161 */
		"A: cambiar grupo   Y: mover",	/* 162 */
		"X: excluir sprites",	/* 163 */
		"Elige antes un grupo con A",	/* 164 */
		"[EXCLUIR] prioridad %d",	/* 165 */
		"Excluir por: paleta",	/* 166 */
		"Excluir por: grafico",	/* 167 */
		"Excluir por: posicion",	/* 168 */
		"Este sprite: incluido",	/* 169 */
		"Este sprite: excluido",	/* 170 */
		"Este sprite: anclado aparte",	/* 171 */
		"A cambiaria %d sprites",	/* 172 */
		"IZQ/DER: sprite  X: tipo",	/* 173 */
		"A: excluir/incluir  Y: volver",	/* 174 */
		"Lista llena (24 reglas)",	/* 175 */
		"No hay sprites aqui ahora",	/* 176 */
};