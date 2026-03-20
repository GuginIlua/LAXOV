// Ang41.cpp: определяет точку входа для консольного приложения.
//

#include "stdafx.h"
// Recursive subdivision of triangle to form Sierpinski gasket *

#include "GLUT.H"

typedef float point2[2];

// initial triangle 

point2 v[] = { { -1.0f, -1.0f },{ 1.0f, -1.0f },{ 1.0f, 1.0f },{ -1.0f, 1.0f } };

int n;

void quad(point2 a, point2 b, point2 c, point2 d)

/* display one triangle  */
{
	glBegin(GL_QUADS);
	glVertex2fv(a);
	glVertex2fv(b);
	glVertex2fv(c);
	glVertex2fv(d);
	glEnd();
}

void divide_quad(point2 a, point2 b, point2 c, point2 d, int m)
{
    point2 a1, a2, b1, b2, c1, c2, d1, d2, m1, m2, m3, m4;
    int j;

    if (m > 0)
    {
        for (j = 0; j < 2; j++) a1[j] = (2 * a[j] + b[j]) / 3;
        for (j = 0; j < 2; j++) a2[j] = (a[j] + 2 * b[j]) / 3;
        for (j = 0; j < 2; j++) b1[j] = (3*b[j] + c[j]) / 4;
        for (j = 0; j < 2; j++) b2[j] = (b[j] + 3 * c[j]) / 4;
        for (j = 0; j < 2; j++) c1[j] = (2*c[j] + d[j]) / 3;
        for (j = 0; j < 2; j++) c2[j] = (c[j] + 2 * d[j]) / 3;
        for (j = 0; j < 2; j++) d1[j] = (3*d[j] + a[j]) / 4;
        for (j = 0; j < 2; j++) d2[j] = (d[j] + 3 * a[j]) / 4;

        for (j = 0; j < 2; j++) m1[j] = (2 * d2[j] +  b1[j]) / 3;
        for (j = 0; j < 2; j++) m2[j] = (d2[j] + 2 * b1[j]) / 3;
        for (j = 0; j < 2; j++) m3[j] = (d1[j] + 2 * b2[j]) / 3;
        for (j = 0; j < 2; j++) m4[j] = (2* d1[j] + b2[j]) / 3;

        divide_quad(a, a1, m1, d2, m - 1);
        divide_quad(a1, a2, m2, m1, m - 1);
        divide_quad(a2, b, b1, m2, m - 1);
        divide_quad(m2, b1, b2, m3, m - 1);
        divide_quad(m3, b2, c, c1, m - 1);
        divide_quad(m4, m3, c1, c2, m - 1);
        divide_quad(d1, m4, c2, d, m - 1);
        divide_quad(d2, m1, m4, d1, m - 1);
    }

    

    else(quad(a, b, c, d));
}


void display(void)
{


	glClear(GL_COLOR_BUFFER_BIT);
	divide_quad(v[0], v[1], v[2], v[3], n);
	glFlush();
}

void myinit()
{

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-2.0, 2.0, -2.0, 2.0);
	glMatrixMode(GL_MODELVIEW);
	glClearColor(1.0, 1.0, 1.0, 1.0);
	glColor3f(0.0, 0.0, 0.0);
}

int main(int argc, char **argv)
{
	n = 3; 
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(500, 500);
	glutCreateWindow("Gasket");
	glutDisplayFunc(display);
	myinit();
	glutMainLoop();
}

