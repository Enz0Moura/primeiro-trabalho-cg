//*****************************************************
//
// QuadradoVerde.c
// Um programa OpenGL simples que abre uma janela GLUT
// e faz o desenho de um quadrado verde em fundo branco
//
//*****************************************************
#include "geometry.h"
#include <stdlib.h>
#include <stdio.h>
#include <GL/glut.h>
#define MAX_GEOMETRIES 100

Geometry* geometries[MAX_GEOMETRIES];
int geometry_count = 0;
int selected_geometry = 0;

void InicializaGeometrias(void)
{
	
	Point vertices[4] = {
    {-0.8f, -0.8f},
    {-0.8f,  0.8f},
    { 0.8f,  0.8f},
    { 0.8f, -0.8f}
	};

    Rectangle * rectangle = RectangleFabric.create(vertices);
    rectangle->base.set_color(
        (Geometry*) rectangle,
        (Color) {0.0f, 1.0f, 0.0f}
    );

	geometries[geometry_count++] = (Geometry*) rectangle;

    Line* line = LineFabric.create(
        PointFabric.create(-0.8f, -0.8f),
        PointFabric.create(0.8f, 0.8f)
    );
    line->base.set_color(
    (Geometry*) line,
    (Color) {0.0f, 0.0f, 1.0f}
    );

    geometries[geometry_count++] = (Geometry*) line ;
}

void Desenha(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    for (int i = 0; i < geometry_count; i++) {

        Geometry *geometry = geometries[i];

        geometry->draw(geometry);
    }

    glFlush();
}

// Funcao callback chamada quando o tamanho da janela eh alterado
void AlteraTamanhoJanela(GLsizei w, GLsizei h)
{
	// Evita a divisao por zero
	if(h == 0) h = 1;

	// Especifica as dimensoes da Viewport
	glViewport(0, 0, w, h);

	// Inicializa o sistema de coordenadas
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	// Estabelece a janela de selecao (esquerda, direita, inferior,
	// superior) mantendo a proporcao com a janela de visualizacao
	if (w <= h)
		gluOrtho2D (-1.0f, 1.0f, -1.0f*h/w, 1.0f*h/w);
	else
		gluOrtho2D (-1.0f*w/h, 1.0f*w/h, -1.0f, 1.0f);
}

// Funcao callback chamada para gerenciar eventos de teclas
void Teclado(unsigned char key, int x, int y)
{
    if (key == 27)
        exit(0);

    if (geometry_count == 0)
        return;

    Geometry *selected = geometries[selected_geometry];

    switch (key) {

        case 'R':
        case 'r':
            selected->set_color(
                selected,
                (Color){1.0f, 0.0f, 0.0f}
            );
            break;

        case 'G':
        case 'g':
            selected->set_color(
                selected,
                (Color){0.0f, 1.0f, 0.0f}
            );
            break;

        case 'B':
        case 'b':
            selected->set_color(
                selected,
                (Color){0.0f, 0.0f, 1.0f}
            );
            break;
    }

    glutPostRedisplay();
}
           
// Função callback chamada para gerenciar eventos do mouse
void GerenciaMouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON)
         if (state == GLUT_DOWN) {
                  // Executarah uma acao definida pelo programador 
                 // quando o usuario clicar com o botao do mouse (LMB)
                 
         }
    glutPostRedisplay();
}

// Função callback chamada para gerenciar eventos do teclado   
// para teclas especiais, tais como F1, PgDn e Home
void TeclasEspeciais(int key, int x, int y)
{
    if (geometry_count == 0)
        return;

    switch (key) {

        case GLUT_KEY_UP:

            selected_geometry =
                (selected_geometry + 1)
                % geometry_count;

            break;

        case GLUT_KEY_DOWN:

            selected_geometry =
                (selected_geometry - 1 + geometry_count)
                % geometry_count;

            break;
    }

    printf(
        "Geometria selecionada: %s Na posição %d\n",
        geometries[selected_geometry]->name,
        selected_geometry
    );

    glutPostRedisplay();
}

// Funcao responsavel por inicializar parametros e variaveis
void Inicializa (void)
{
	// Define a cor de fundo da janela de visualizaca como branca
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	
	// Altera a cor dos vertices para verde inicialmente
	//glColor3f(0.0f, 1.0f, 0.0f);

}

// Programa Principal
int main(int argc, char **argv)
{
	glutInit(&argc, argv);

	InicializaGeometrias();

	// Define do modo de operacao da GLUT
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

	// Especifica a posicao inicial da janela GLUT
	glutInitWindowPosition(5,5);

	// Especifica o tamanho inicial em pixels da janela GLUT
	glutInitWindowSize(450,450);

	// Cria a janela passando como argumento o titulo da mesma
	glutCreateWindow("Geometrias OpenGL");

	// Registra a funcao callback de redesenho da janela de visualizacao
	glutDisplayFunc(Desenha);

	// Registra a funcao callback de redimensionamento da janela de visualizacao
	glutReshapeFunc(AlteraTamanhoJanela);

	// Registra a funcao callback para tratamento das teclas ASCII
	glutKeyboardFunc (Teclado);
	// Registra a funcao callback para tratamento do mouse
	glutMouseFunc(GerenciaMouse);
	// Registra a funcao callback para tratamento das teclas especiais (F1, Home, etc...)
        glutSpecialFunc(TeclasEspeciais); 

	// Chama a funcao responsavel por fazer as inicializacoes
	Inicializa();

	// Inicia o processamento e aguarda interacoes do usuario
	glutMainLoop();

	return 0;
}
