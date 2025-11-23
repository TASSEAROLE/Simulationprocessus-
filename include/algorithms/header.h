#define WIN_WIDTH 1500 // window's width
#define WIN_HEIGHT 800 // window's height
#define NUM_PROCESSES 5 //nombre de processus géneré aléatoirement

#ifndef hV
#define hV

#include <time.h>
#include <stdio.h>
#include <stdlib.h>

#include "../GL/glut.h"

typedef struct
{
	int id; 			// [|1;n|]  • 0
	int priority;		// [|0;10|] • 1
	int burst_time;		// [|1;10|] 
	int remaining_time; // (-)burst_time
	float colour[3];	// attribut des couleurs aux processus sur l'interface  pour les differenciés lors de leur genération
} Process;

void tempo(int value, float x, float y, int w, float h);

void creation(int x, int y, int w, int h, char *type);

void sortProcesses(Process processes[], int attr);

void permute(Process *p1, Process *p2);

void printp(Process p, int x, int y, float h);

void scheduling(Process processes[]);

void sub(int *t, int q);

#endif
