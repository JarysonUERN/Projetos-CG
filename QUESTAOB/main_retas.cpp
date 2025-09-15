#include <windows.h>
#include <GL/glut.h>
#include <iostream>
#include <vector>
#include <cmath>
// Enum para identificar o algoritmo selecionado
enum AlgoritmoReta { ANALITICA, DDA, BRESENHAM };
AlgoritmoReta algoritmoAtual = ANALITICA;


// Estrutura para armazenar uma linha
struct Linha {
    int x1, y1, x2, y2;
};

// Vetor para armazenar todas as linhas desenhadas
std::vector<Linha> linhas;

// Vetor temporário para armazenar os pontos da linha em construção
std::vector<int> pontos; // Armazena x1, y1, x2, y2


// Função para tratar tecla para apagar as linhas (Backspace)
void keyboard(unsigned char key, int x, int y) {
    if (key == 32) { // Backspace
        if (!linhas.empty()) {
            linhas.pop_back();
            glutPostRedisplay();
        }
    }
}

// Função para desenhar um pixel na tela
void desenhaPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

// Algoritmo da Equação Analítica
void retaAnalitica(int x1, int y1, int x2, int y2) {
    float m = (float)(y2 - y1) / (x2 - x1);
    float b = y1 - m * x1;

    if (std::abs(x2 - x1) > std::abs(y2 - y1)) {
        if (x1 > x2) {
            std::swap(x1, x2);
            std::swap(y1, y2);
        }
        for (int x = x1; x <= x2; ++x) {
            int y = round(m * x + b);
            desenhaPixel(x, y);
        }
    } else {
        if (y1 > y2) {
            std::swap(x1, x2);
            std::swap(y1, y2);
        }
        m = (float)(x2 - x1) / (y2 - y1);
        b = x1 - m * y1;
        for (int y = y1; y <= y2; ++y) {
            int x = round(m * y + b);
            desenhaPixel(x, y);
        }
    }
}

// Algoritmo DDA
void retaDDA(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int passos;

    if (abs(dx) > abs(dy)) {
        passos = abs(dx);
    } else {
        passos = abs(dy);
    }

    float x_incr = (float)dx / passos;
    float y_incr = (float)dy / passos;

    float x = x1;
    float y = y1;

    for (int i = 0; i <= passos; ++i) {
        desenhaPixel(round(x), round(y));
        x += x_incr;
        y += y_incr;
    }
}

// Algoritmo de Bresenham
void retaBresenham(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        desenhaPixel(x1, y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

// Função de display do GLUT
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 1.0, 1.0); // Cor branca

    // Desenha todas as linhas armazenadas
    for (const auto& linha : linhas) {
        switch (algoritmoAtual) {
            case ANALITICA:
                retaAnalitica(linha.x1, linha.y1, linha.x2, linha.y2);
                break;
            case DDA:
                retaDDA(linha.x1, linha.y1, linha.x2, linha.y2);
                break;
            case BRESENHAM:
                retaBresenham(linha.x1, linha.y1, linha.x2, linha.y2);
                break;
        }
    }

    glFlush();
}

// Função de clique do mouse
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        // Inverte a coordenada Y, pois o OpenGL considera o canto inferior esquerdo como (0,0)
        pontos.push_back(x);
        pontos.push_back(glutGet(GLUT_WINDOW_HEIGHT) - y);

        if (pontos.size() == 4) {
            // Adiciona a linha ao vetor de linhas
            Linha novaLinha = { pontos[0], pontos[1], pontos[2], pontos[3] };
            linhas.push_back(novaLinha);
            pontos.clear();
            glutPostRedisplay();
        }
    }
}

// Função para processar o menu
void processaMenu(int option) {
    algoritmoAtual = (AlgoritmoReta)option;
    pontos.clear();
    glutPostRedisplay(); // Limpa a tela ao trocar de algoritmo
    std::cout << "Algoritmo selecionado: " << option << std::endl;
}

// Função para criar o menu
void criaMenu() {
    glutCreateMenu(processaMenu);
    glutAddMenuEntry("Equacao Analitica", ANALITICA);
    glutAddMenuEntry("DDA", DDA);
    glutAddMenuEntry("Bresenham", BRESENHAM);
    glutAttachMenu(GLUT_RIGHT_BUTTON); // Atacha o menu ao botão direito do mouse
}

// Função de inicialização
void init() {
    glClearColor(0.0, 0.0, 0.0, 1.0); // Fundo preto
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, 800, 0, 600); // Define o sistema de coordenadas
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Algoritmos de Reta - OpenGL");

    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard); // Adiciona tratamento de teclado
    criaMenu();

    glutMainLoop();
    return 0;
}