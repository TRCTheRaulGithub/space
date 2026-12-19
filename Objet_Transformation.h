#ifndef _TRANS_H_
#define _TRANS_H_

#include <windows.h>
#include "objet_effet.h"
#include "graph.h"
#include <math.h>
#include <assert.h>

#define NOMOVE 0
#define ZOOMIN 1
#define ROTATION 2
#define ROTOZOOMIN 3
#define PETALES 4
#define ZARB 5
#define TUNNEL 6
#define CYCLONE 7
#define HORIZOOM 9
#define VERTIZOOM 10
#define RAYSUN 11
#define BIROTOZOOM 13
#define BIZOOM 14
#define ROTOSUN 15
#define BOX 16
#define WATERZOOM 8
#define GALAXY 12
#define ROTOTUNNEL 17
#define VERTIPERSP 18
#define HORIPERSP 19
#define CYCLOFLOWER 20
#define ILLUSION 21
#define SWIRLOUT 22
#define IMPLOSE 23
#define ZOOMOUT 24
#define SHADOWIN 25
#define ROTOZOOMOUT 26

// les shifts
#define NOSHIFT 0
#define BASSSHIFT 1
#define TOPLEFTSHIFT 2
#define TOPSHIFT 3
#define TOPRIGHTSHIFT 4
#define RIGHTSHIFT 5
#define BOTTOMRIGHTSHIFT 6
#define BOTTOMSHIFT 7
#define BOTTOMLEFTSHIFT 8
#define LEFTSHIFT 9

#define MAX_WIDTH 1024
#define MAX_HEIGHT 768

typedef unsigned short USHORT;
typedef unsigned char UCHAR;
typedef unsigned int UINT;

// copie de mémoire inversée (copie depuis source + nb vers dest) en octets
inline void MemCopyInv(void *dest, void *source, UINT nb) {
#if defined(_M_X64) || defined(__x86_64__)
	USHORT* d = static_cast<USHORT*>(dest);
	const USHORT* s = static_cast<const USHORT*>(source);
	int count = static_cast<int>(nb >> 1);
	for (int i = 0; i < count; ++i) {
		d[i] = s[count - 1 - i];
	}
#else
	__asm {
		pushad

		mov esi, [source]
		mov ecx, nb
		mov edi, [dest]
		sub ecx, 2
		xor edx, edx
		
boucle:
		add edx, 2
		mov ax, [esi + ecx]
		sub ecx, 2
		mov [edi + edx - 2], ax
		jns boucle

		popad
	}
#endif
}

// les différents renders
void FadeOut(USHORT *screen, UINT nb_x, UINT nb_y, int mode555, int supportMMX);
void Quick(USHORT *screen, UINT nb_x, UINT nb_y, int mode555, int supportMMX);
void Normal(USHORT *screen, USHORT *screenback, UINT nb_x, UINT nb_y, int mode555, int supportMMX, int nb_pix = 0);
void Slow(USHORT *screen, USHORT *screenback, UINT nb_x, UINT nb_y, int mode555, int supportMMX, int nb_pix = 0);
void FastWater(USHORT *screen, USHORT *screenback, UINT nb_x, UINT nb_y, int mode555, int supportMMX, int nb_pix = 0);
void NormalWater(USHORT *screen, USHORT *screenback, UINT nb_x, UINT nb_y, int mode555, int supportMMX, int nb_pix = 0);

// les transformations mathématiques
struct MathTrans {
	static int enabled;
	static UINT type;
	static int newtrans;
	UINT nexttype;
	int random;
	int noise;
	int shift;
	int slide;
	int time2;
	int* sourcecoordtable;
	int n_x, n_y;
	UINT old_nb_x, old_nb_y;
	UINT old_nb_x2, old_nb_y2;
	int* presourcecoordtable;
	float* distance_angle[2];
	UINT taille;
	UINT taille2;
	int deplacement_x, deplacement_y;
	int delta_nbx, delta_nby;
	int center_x, center_y;			
	int center_x2, center_y2;		
	int old_pos, pos;
	float coef_x, coef_y;
	float distancemax;
	float coef_x2, coef_y2;
	float distancemax2;
	MathTrans();
	~MathTrans();
	void Recalculate(int sliding = FALSE, int num = 0, int pre = FALSE);
	void Render(USHORT **ecran_courant, USHORT **ecran_precedent, UINT nb_x, UINT nb_y, int supportMMX, int accel, int calc_x, int calc_y, bool bassdetected);
};

// les différents mirroirs
void Horizontal(USHORT *screen, USHORT *screenback, UINT nb_x, UINT nb_y, int pitch);
void Vertical(USHORT *screen, USHORT *screenback, UINT nb_x, UINT nb_y, int pitch);
void Double(USHORT *screen, USHORT *screenback, UINT nb_x, UINT nb_y, int pitch);

#endif
