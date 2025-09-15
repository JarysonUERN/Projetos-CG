#include <iostream>
#include <GL/glut.h>
#include <cmath> // Para sin() e cos()

// --- Variáveis Globais ---

enum ProjectionType {
    ORTHOGRAPHIC,
    OBLIQUE_CAVALIER,
    OBLIQUE_CABINET,
    PERSPECTIVE_1_POINT,
    PERSPECTIVE_2_POINTS,
    PERSPECTIVE_3_POINTS
};

int currentProjection = ORTHOGRAPHIC;
float rotationAngleX = 25.0f;
float rotationAngleY = -35.0f;

// --- Funções de Desenho ---

void drawCube() {
    glBegin(GL_QUADS);
    // Face Frontal (Vermelha)
    glColor3f(1.0, 0.0, 0.0);
    glVertex3f(-0.5, -0.5, 0.5); glVertex3f(0.5, -0.5, 0.5); glVertex3f(0.5, 0.5, 0.5); glVertex3f(-0.5, 0.5, 0.5);
    // Face Traseira (Laranja)
    glColor3f(1.0, 0.5, 0.0);
    glVertex3f(-0.5, -0.5, -0.5); glVertex3f(-0.5, 0.5, -0.5); glVertex3f(0.5, 0.5, -0.5); glVertex3f(0.5, -0.5, -0.5);
    // Face Superior (Verde)
    glColor3f(0.0, 1.0, 0.0);
    glVertex3f(-0.5, 0.5, 0.5); glVertex3f(0.5, 0.5, 0.5); glVertex3f(0.5, 0.5, -0.5); glVertex3f(-0.5, 0.5, -0.5);
    // Face Inferior (Azul)
    glColor3f(0.0, 0.0, 1.0);
    glVertex3f(-0.5, -0.5, 0.5); glVertex3f(-0.5, -0.5, -0.5); glVertex3f(0.5, -0.5, -0.5); glVertex3f(0.5, -0.5, 0.5);
    // Face Direita (Amarela)
    glColor3f(1.0, 1.0, 0.0);
    glVertex3f(0.5, -0.5, 0.5); glVertex3f(0.5, -0.5, -0.5); glVertex3f(0.5, 0.5, -0.5); glVertex3f(0.5, 0.5, 0.5);
    // Face Esquerda (Magenta)
    glColor3f(1.0, 0.0, 1.0);
    glVertex3f(-0.5, -0.5, 0.5); glVertex3f(-0.5, 0.5, 0.5); glVertex3f(-0.5, 0.5, -0.5); glVertex3f(-0.5, -0.5, -0.5);
    glEnd();
}

// --- Funções de Callback do GLUT ---

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // --- 1. Configuração da Projeção (Câmera / Lente) ---
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    switch (currentProjection) {
        case ORTHOGRAPHIC:
            glOrtho(-2.0, 2.0, -2.0, 2.0, -10.0, 10.0);
            break;

        case OBLIQUE_CAVALIER: {
            glOrtho(-2.0, 2.0, -2.0, 2.0, -10.0, 10.0);
            float L = 1.0;
            float alpha_rad = 45.0f * 3.14159f / 180.0f;
            float m[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
            m[8] = -L * cos(alpha_rad);
            m[9] = -L * sin(alpha_rad);
            glMultMatrixf(m);
            break;
        }

        case OBLIQUE_CABINET: {
            glOrtho(-2.0, 2.0, -2.0, 2.0, -10.0, 10.0);
            float L = 0.5;
            float alpha_rad = 63.4f * 3.14159f / 180.0f; // Ângulo mais tradicional para Cabinet
            float m[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
            m[8] = -L * cos(alpha_rad);
            m[9] = -L * sin(alpha_rad);
            glMultMatrixf(m);
            break;
        }

        case PERSPECTIVE_1_POINT:
        case PERSPECTIVE_2_POINTS:
        case PERSPECTIVE_3_POINTS:
            gluPerspective(45.0, 800.0 / 600.0, 1.0, 20.0);
            break;
    }

    // --- 2. Configuração da Visualização (Posição da Câmera) e do Modelo ---
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // ***** CORREÇÃO FINAL APLICADA AQUI *****
    // A translação para trás só é necessária para a projeção ORTOGRÁFICA padrão.
    // Para as oblíquas, o objeto deve permanecer na origem para evitar o problema de clipping.
    if (currentProjection == ORTHOGRAPHIC) {
         glTranslatef(0.0, 0.0, -5.0);
    } else if (currentProjection >= PERSPECTIVE_1_POINT) {
        switch (currentProjection) {
            case PERSPECTIVE_1_POINT:
                gluLookAt(0.0, 0.0, 5.0,  0.0, 0.0, 0.0,  0.0, 1.0, 0.0);
                break;
            case PERSPECTIVE_2_POINTS:
                gluLookAt(2.5, 1.5, 4.0,  0.0, 0.0, 0.0,  0.0, 1.0, 0.0);
                break;
            case PERSPECTIVE_3_POINTS:
                gluLookAt(2.5, 3.5, 4.0,  0.0, 0.0, 0.0,  0.0, 1.0, 0.0);
                break;
        }
    }
    // Para OBLIQUE_CAVALIER e OBLIQUE_CABINET, nenhuma translação de câmera é feita.

    // --- 3. Transformações do Modelo (Rotação do Objeto) ---
    if (currentProjection != PERSPECTIVE_1_POINT) {
        glRotatef(rotationAngleX, 1.0, 0.0, 0.0);
        glRotatef(rotationAngleY, 0.0, 1.0, 0.0);
    }

    // --- 4. Desenha o objeto ---
    drawCube();

    glutSwapBuffers();
}


void reshape(int width, int height) {
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
    glutPostRedisplay(); // Redesenha a cena ao redimensionar a janela
}


void menuCallback(int value) {
    if (value == -1) return;
    currentProjection = value;
    glutPostRedisplay();
}


void createMenu() {
    glutCreateMenu(menuCallback);
    glutAddMenuEntry("Projecao Paralela Ortografica", ORTHOGRAPHIC);
    glutAddMenuEntry("Projecao Paralela Obliqua Cavaleira", OBLIQUE_CAVALIER);
    glutAddMenuEntry("Projecao Paralela Obliqua Cabinet", OBLIQUE_CABINET);
    glutAddMenuEntry("--------------------------------", -1);
    glutAddMenuEntry("Projecao Perspectiva (1 Ponto de Fuga)", PERSPECTIVE_1_POINT);
    glutAddMenuEntry("Projecao Perspectiva (2 Pontos de Fuga)", PERSPECTIVE_2_POINTS);
    glutAddMenuEntry("Projecao Perspectiva (3 Pontos de Fuga)", PERSPECTIVE_3_POINTS);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}


void init() {
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    glEnable(GL_DEPTH_TEST);
}

// --- Função Principal ---

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("C++ / OpenGL - Projecoes (Versao Final)");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    createMenu();

    std::cout << "Versao Final - O problema de clipping foi corrigido." << std::endl;
    std::cout << "Clique com o BOTAO DIREITO para abrir o menu." << std::endl;

    glutMainLoop();
    return 0;
}
// g++ -fdiagnostics-color=always -g "C:\Projetos CG\QUESTAOC/main.cpp" -o "C:\Projetos CG\QUESTAOC/main.exe" -IC:/msys64/mingw64/include -LC:/msys64/mingw64/lib -lfreeglut -lopengl32 -lglu32
