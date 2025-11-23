//Tasse Jerry Arole  3GI 2024-2025
//
#include <time.h>// Fournit des fonctions pour manipuler et obtenir le temps.

#include <math.h>//Fournit des fonctions mathématiques.

#include <stdio.h>//Fournit des fonctions pour les opérations d'entrée/sortie standard.

#include <stdlib.h>//Fournit des fonctions utilitaires générales.

#include <string.h>//Fournit des fonctions pour manipuler les chaînes de caractères.

#include <GL/glu.h>//: Utilisée pour les utilitaires OpenGL.

#include <stdbool.h>// Déclare un type booléen (true/false).

#include <windows.h>//Contient les définitions pour l'API Windows.

#include "../include/algorithms/header.h" //


#include "../include/GL/glut.h"// Fournit les fonctions pour utiliser la bibliothèque GLUT (OpenGL Utility Toolkit) pour la gestion des fenêtres et des événements.

#include "../include/algorithms/fcfs.h"//Inclut des fichiers d'en-tête pour les différents algorithmes de planification.
#include "../include/algorithms/rr.h"//
#include "../include/algorithms/sjf.h"//

#define WIN_WIDTH 1500 //Largeur de la fenetre
#define WIN_HEIGHT 800 //hauteur de la fenetre

#define FONT GLUT_BITMAP_TIMES_ROMAN_24 //famille de polices utilisée

#define NUM_ALGORITHMS 3 //nombre d'algorithmes implémentés

#define ALGO(a, b, c) {"FCFS", "RR", "SJF"} // algorithms
//

void vide(); // ignore the mouse key press
void start();//
void popup();//
void Initialisation();//
void closeWindows(int W);//
float convert(double x); //
void Axis(); //
void drawStartButton();//
void draw(int i_colour);//
float random(float min, float max);//
void drawRectangle(char *side);//
void drawDescZone(char *desc, int i_colour);//
bool onButton(int indexButton, int x, int y);//
// colour of button when clicked : fcfs->0 • ps->1 • rr->2 • sjf->3
void drawAlgorithmButtons(int n, int i_colour);//
// ----------------------------------------------------------------
void creation(int x, int y, int w, int h, char *type);//
void clickMouse(int button, int state, int x, int y);//
void drawButton(const char *text, int x, int y, int i_colour);//

typedef struct// structure permettant definissant la structure des boutons de notre interface 
{
	int x;
	int y;
	int w;
	int h;
} Button;

Button buttons[NUM_ALGORITHMS+1]; // start->0 • fcfs->1 • rr->2• sjf->3
int indexButton = 0;

Process processes[NUM_PROCESSES];// nbre de processus
int algoUsed = 0; // fcfs->1 • rr->2 • sjf->3
Process processes[NUM_PROCESSES];

int mainFrame;// l'id de notre fenetre principale 
int popupFrame;// l'id de notre fenetre affichant le message
bool s = true; // Do not generate processes while `Start` is pressed many times

float *s_y; // start_y
float *processWidth; //
float *processHeight; //
// ===============================================================

int main(int argc, char *argv[]) // fonction principale
{
	glutInit(&argc, argv); // initialise GLUT
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); // configure le mode d'affichage

	glutInitWindowSize(WIN_WIDTH, WIN_HEIGHT); // taille de la fenetre
	glutInitWindowPosition(150, 150); // position de la fenetre par rapport au coin gauche sup de l'écran

	mainFrame = glutCreateWindow("SIMULATION DE PROCESSUS"); // créé la fenetre

	glutDisplayFunc(start); // Définit la fonction de rappel pour l'affichage de la fenêtre.

	glutMouseFunc(clickMouse); // Définit la fonction de rappel pour les événements de la souris.

	glutMainLoop(); // Lance la boucle de rendu et de gestion des évenements.

	return 0;
}
// ===============================================================

void vide() {} // Fonction vide pour ignorer les appuis sur la touche de la souris.



void pop() // Affiche un message d'erreur si aucun algorithme n'est sélectionné. Initialise l'OpenGL, définit la couleur, et affiche le texte à la position spécifiée.


{
	Initialisation();
	glColor3f(1.0, 1.0, 1.0);
	glRasterPos2f(75, 300);

	char *text = "Please select an algorithm!"; // message affiché a la fenetre en cas de non selection d'un quelconque algorithme
	for (const char *t = text; *t != '\0'; t++) //
	{
		glutBitmapCharacter(FONT, *t); // affiche simplement le texte avec la police.
	}
	glutSwapBuffers();

	Sleep(2000);
	closeWindows(popupFrame); // pour fermer notre fenetre d'erreur automatiquement apres 2 secondes
}

void start() // Initialise l'affichage en appelant la fonction draw.:


{
	draw(-1);
}

void popup() // Crée une fenêtre popup pour afficher un message d'erreur.


{
	popupFrame = glutCreateWindow("ERROR"); // nom de la fenetre qui affiche le message d'erreur

	glutPositionWindow(600, 300); // position de la fenetre
	glutReshapeWindow(300, 150);

	glutDisplayFunc(pop);
}

void Initialisation() // fonction qui permet de fixer le repere de travail
{
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, WIN_WIDTH, WIN_HEIGHT, 0, -1, 1); // (0,0) -> (ww,wh)
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glClearColor(0.1, 0.1, 0.1, 0.1); // couleur du back ground
	glClear(GL_COLOR_BUFFER_BIT);
}

void closeWindows(int W) // procédure de fermeture d'une fenetre 
{
	glutDestroyWindow(W);
}

float convert(double x) // fonction permettant de definir une couleur 
{
	return x / RAND_MAX;
}

void drawStartButton() // definition du bouton qui lance la generation des processus
{
	drawButton("CLICK HERE !", WIN_WIDTH * 0.5, WIN_HEIGHT * 0.875, -1); // bouton pour demarrer l'algo choisi
}

void draw(int i_colour)
{
	Initialisation();

	drawRectangle("left"); // pour dessiner le rectangle de gauche
	drawStartButton();
	drawAlgorithmButtons(NUM_ALGORITHMS, i_colour);
	drawDescZone(NULL, i_colour);

	glutSwapBuffers(); // because of GLUT_DOUBLE : glFlush <=> GLUT_SINGLE
}

float random(float min, float max)
{
	return min + rand() % (int)(max - min);
}

void drawRectangle(char *side) // pour créer les rectangles
{
	glColor3f(0.1, 1.0, 1.0); // couleur des bords
	glPointSize(5); //epaisseur du stylo
	creation(WIN_WIDTH * 0.01 , WIN_HEIGHT * 0.125, WIN_WIDTH * 0.23, WIN_HEIGHT * 0.70, "frame"); // Mesures du cadre gauche
}

void drawDescZone(char *desc, int i_colour)
{
	if (desc == NULL)
	{
		glColor3f(1.0, 1.0, 1.0);
		creation(WIN_WIDTH * 0.25, WIN_HEIGHT * 0.125, WIN_WIDTH * 0.52, WIN_HEIGHT * 0.125, "frame");
	}
	else
	{
		start();
		drawAlgorithmButtons(NUM_ALGORITHMS, i_colour);

		glColor3f(0.2, 0.2, 0.2);
		creation(WIN_WIDTH * 0.25, WIN_HEIGHT * 0.125, WIN_WIDTH * 0.73, WIN_HEIGHT * 0.125, "button");


		glColor3f(2.0, 1.0, 1.0);
		creation(WIN_WIDTH * 0.25, WIN_HEIGHT * 0.125, WIN_WIDTH * 0.73, WIN_HEIGHT * 0.125, "frame"); // cadre qui contient le texte du principe

		glColor3f(1.0, 1.0, 1.0);
		glRasterPos2f(WIN_WIDTH * 0.28, WIN_HEIGHT * 0.1586); // position du texte d'indication 
		
		for (const char *d = desc; *d != '\0'; d++) // indication sur le stylo pour revenir a la ligne 
		{
			if (*d == '\n') // indication lorsqu'on va a la ligne
			{
				glRasterPos2f(WIN_WIDTH * 0.26, WIN_HEIGHT * 0.1916); // position du stylo a la ligne pour le texte d'indication
				continue;
			}
			glutBitmapCharacter(FONT, *d);
		}

		glutSwapBuffers();
	}
}

bool onButton(int indexButton, int x, int y) // verifie si les coordonnées d'un point sont dans un bouton
{
	if ( x >= buttons[indexButton].x && x <= (buttons[indexButton].x + buttons[indexButton].w) && \
			y >= buttons[indexButton].y && y <= (buttons[indexButton].y + buttons[indexButton].h) )
	{
		return true; // Les coordonnées sont à l'intérieur du bouton
	}
	return false; // Les coordonnées ne sont pas à l'intérieur du bouton
}

void drawAlgorithmButtons(int n, int i_colour) //dessin des boutons de l'interface
{
	int w = WIN_WIDTH /10; //largeur du bouton
	int eps = WIN_WIDTH /70; // position par rapport a la fenetre
	int n_esp = WIN_WIDTH /115; //espace entre les boutons
	char *algo[NUM_ALGORITHMS] = ALGO(a, b, c);

	int start_x = WIN_WIDTH * 0.25 + eps, start_y = WIN_HEIGHT * 0.0625;// coordonne du premier bouton
	for (int i = 0; i < n; i++)
	{
		start_x += n_esp;
		if (i == i_colour)
		{
			drawButton(algo[i], start_x, start_y, 1);
		}
		else
		{
			drawButton(algo[i], start_x, start_y, -1);
		}
		start_x += w;
	}
}

void creation(int x, int y, int w, int h, char *type) // definition des caracteristiques d'un bouton et d'une fenetre
{
	if ( type == "button" )
	{
		glBegin(GL_QUADS);// creation d'un quadrilatere
	}
	if ( type == "frame" )
	{
		glBegin(GL_LINE_LOOP); // creation des lignes
	}
	glVertex2f(x, y); // upper left corner
	glVertex2f(x+w, y); // upper right corner
	glVertex2f(x+w, y+h); // lower right corner
	glVertex2f(x, y+h); // lower left corner
	glEnd();
}
void Axis() // fonction qui trace les 2 axes du diagramme de Gantt
{
	glutSwapBuffers();

	glColor3f(1.0, 1.0, 1.0); // Définit la couleur à blanc
	glBegin(GL_LINES); // Commence à dessiner des lignes(x axis)

		glVertex2f(WIN_WIDTH * 0.25, WIN_HEIGHT * 0.75); // Premier sommet de la ligne (x1, y1)
		glVertex2f(WIN_WIDTH * 0.75, WIN_HEIGHT * 0.75); // Deuxième sommet de la ligne (x2, y2)
	glEnd();

	glBegin(GL_LINES); 
		// y axis
		glVertex2f(WIN_WIDTH * 0.25, WIN_HEIGHT * 0.75);
		glVertex2f(WIN_WIDTH * 0.25, WIN_HEIGHT * 0.26);
	glEnd(); // Termine de dessiner des lignes

	float esp = (WIN_WIDTH * 0.5) / (NUM_PROCESSES + 1);
	float w = WIN_WIDTH * 0.25;
	for (int i = 0; i<= (NUM_PROCESSES * 10); i+=10) // graduation de 10 en 10 de l'axe x en fonction du nbre de processus
	{
		char texte[3];
		sprintf(texte, "%d", i);

		glRasterPos2f(w, WIN_HEIGHT * 0.79); //position du texte
		for (char* c = texte; *c != '\0'; c++)
		{
			glutBitmapCharacter(FONT, *c); // police
		}
		w+=esp;
	}

	glutSwapBuffers(); // Échange les buffers pour afficher le contenu dessiné
}
void generation(int value) // fonction qui permet de montrer la generation des processus dans le 1er cadran
{
	while (*processWidth < value)
	{
		Sleep(5); // pour mettre en pause le programme chaque 5 ms afin de créér l'effet de chargement du processus

		glutSwapBuffers(); // pour swapper le buffer avant et arriere 

		creation(WIN_WIDTH * 0.02, *s_y, *processWidth, *processHeight, "button");

		glutSwapBuffers();

		*processWidth += 1;
	}
}

void clickMouse(int button, int state, int x, int y) // fonction qui gere la validités des clics  de la souris
{
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) // action valide pour la souris clic gauche
	{
		if (onButton(1, x, y)) // position du bouton FCFS
		{
			drawDescZone(fcfs_desc(), 0);
			algoUsed = 1;
		}

		if (onButton(2, x, y)) // position du bouton  RR
		{
			drawDescZone(rr_desc(), 1);
			algoUsed = 2;
		}

		if (onButton(3, x, y)) // position du bouton SJF
		{
			drawDescZone(sjf_desc(), 2);
			algoUsed = 3;
		}

		if (onButton(0, x, y))
		{
			if (algoUsed == 0)
			{
				popup();
			}
			else
			{
				if (s)
				{
					s= false;

					srand(time(NULL));
					for (int i = 0; i < NUM_PROCESSES; i++)
					{
						processes[i].id = i + 1;
						processes[i].priority = (int)random(RAND_MAX*0.25, RAND_MAX);
						processes[i].burst_time = (int)random(1, 10);
						processes[i].remaining_time = processes[i].burst_time;
						processes[i].colour[0] = random(RAND_MAX*0.35, RAND_MAX) / RAND_MAX;
						processes[i].colour[1] = random(RAND_MAX*0.35, RAND_MAX) / RAND_MAX;
						processes[i].colour[2] = random(RAND_MAX*0.35, RAND_MAX) / RAND_MAX;
					}

					// BEGIN ===
					float esp = WIN_HEIGHT * 0.01;
						
					processWidth = malloc(sizeof(float));
					*processWidth = 0.0;

					processHeight = malloc(sizeof(float));
					*processHeight = ( (WIN_HEIGHT / 2) - ((NUM_PROCESSES + 1) * esp) ) / NUM_PROCESSES;

					s_y = malloc(sizeof(float));
					*s_y = WIN_HEIGHT * 0.25;

					srand(time(NULL));

					for (int i = 0; i < NUM_PROCESSES; i++)
					{
						*s_y += esp;
						glColor3f(processes[i].colour[0], processes[i].colour[1], processes[i].colour[2]); // génerer les couleurs des processus aléatoirement
						generation((int)(processes[i].burst_time * WIN_WIDTH * 0.021));
						*s_y += *processHeight;

						*processWidth = 0.0;
					}
					free(s_y);
					free(processHeight);
					// END =====
				}

				glutSwapBuffers();
				glColor3f(0.0, 0.0, 0.0); // couleur de fond de notre diagramme de GANTT

				creation(WIN_WIDTH * 0.25, WIN_HEIGHT * 0.25, WIN_WIDTH * 0.5, WIN_HEIGHT * 0.5, "button");


				creation(WIN_WIDTH * 0.77, WIN_HEIGHT * 0.26, WIN_WIDTH * 0.21, WIN_HEIGHT * 0.48, "button");
				glutSwapBuffers();

				Axis();

				switch (algoUsed) // deroule la simulation en fonction de l'algo choisi
				{
					case 1:
						fcfs(processes);
						break;
					case 2:
						rr(processes);
						break;
					case 3:
						sjf(processes);
						break;
					default:
						printf("Unknown Error !");
						break;
				}
			}
		}
	}
}

void drawButton(const char *text, int x, int y, int i_colour)
{
	glPointSize(5);

	int textWidth = 0;
	for (const char *t = text; *t != '\0'; t++)
	{
		textWidth += glutBitmapWidth(FONT, *t);
	}

	int buttonWidth = textWidth + (WIN_WIDTH /120);
	int buttonHeight = WIN_HEIGHT / 20;

	if (i_colour == -1)
	{
		glColor3f(1.0, 1.0, 1.0);
	}
	else
	{
		glColor3f(1.0, 1.0, 0.0);
	}
	creation(x - textWidth / 2, y, buttonWidth, buttonHeight, "button");

	// --------
	buttons[indexButton].x = x - textWidth / 2;
	buttons[indexButton].y = y;
	buttons[indexButton].w = buttonWidth;
	buttons[indexButton].h = buttonHeight;
	indexButton++;
	// --------

	glColor3f(0.0, 0.0, 0.0);
	glRasterPos2f(x - textWidth / 2 + (buttonWidth - textWidth) / 2, y + (buttonHeight + WIN_HEIGHT * 0.023) / 2);
	for (const char *t = text; *t != '\0'; t++)
	{
		glutBitmapCharacter(FONT, *t);
	}
}