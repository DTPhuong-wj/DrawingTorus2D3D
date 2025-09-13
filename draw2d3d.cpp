#include <GL/glut.h>
#include <cmath>
#include <cstdlib>

bool mouseDown = false;
int lastX, lastY;
float rotX = 20.0f, rotY = 30.0f;
int mode = 1;

void drawTorus2D(float outerR, float innerR, int segments) {
    glBegin(GL_TRIANGLE_STRIP);
    for (int i = 0; i <= segments; i++) {
        float theta = 2.0f * M_PI * i / segments;
        float x = cos(theta), y = sin(theta);

        glVertex2f(outerR * x, outerR * y);
        glVertex2f(innerR * x, innerR * y);
    }
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (mode == 1) {
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluOrtho2D(-1.5, 1.5, -1.5, 1.5);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glDisable(GL_LIGHTING);
        glColor4f(0.9f, 0.2f, 0.5f, 0.6f);
        drawTorus2D(1.0f, 0.5f, 100);

    } else {        
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(45.0, 1.0, 0.1, 50.0);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        gluLookAt(0,0,4,  0,0,0,  0,1,0);

        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
        GLfloat lightPos[] = {2,4,2,1};
        glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

        GLfloat mat_diffuse[] = {0.2f, 0.7f, 0.9f, 1};
        glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);

        glRotatef(rotX, 1,0,0);
        glRotatef(rotY, 0,1,0);

        glutSolidTorus(0.3, 1.0, 30, 60);
    }

    glutSwapBuffers();
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        mouseDown = (state == GLUT_DOWN);
        lastX = x; lastY = y;
    }
}

void motion(int x, int y) {
    if (mouseDown && mode == 2) {
        rotX += (y - lastY) * 0.5f;
        rotY += (x - lastX) * 0.5f;
        lastX = x; lastY = y;
        glutPostRedisplay();
    }
}

void keyboard(unsigned char key, int, int) {
    if (key == 27) exit(0);
    if (key == '1') { mode = 1; glutPostRedisplay(); }
    if (key == '2') { mode = 2; glutPostRedisplay(); }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(600, 600);
    glutCreateWindow("Torus 2D & 3D");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glClearColor(0, 0, 0, 1);

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}

