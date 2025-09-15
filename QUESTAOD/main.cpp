#include <iostream>
#include <vector>
#include <cmath>
#include <GL/freeglut.h>

// Enum para definir o modo de desenho atual
enum DrawMode {
    NONE,
    DRAW_CIRCLE,
    DRAW_ELLIPSE
};

// Estrutura para representar um ponto 2D
struct Point {
    int x, y;
};

// Estrutura para armazenar as informações de uma forma
// Usada para redesenhar todas as formas na tela
struct Shape {
    DrawMode type;
    Point center;
    int rx, ry; // rx para raio do círculo e raio X da elipse, ry para raio Y da elipse
};

// --- Variáveis Globais de Estado ---

// Lista de todas as formas a serem desenhadas na tela
std::vector<Shape> shapes;

// Estado atual da interface
DrawMode currentMode = NONE;
int mouseClickCount = 0;
Point tempPoints[3]; // Armazena os pontos temporários para criar uma nova forma

// Dimensões da janela
const int windowWidth = 800;
const int windowHeight = 600;


// --- Funções de Desenho ---

// Função auxiliar para desenhar um pixel na tela
void drawPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

// Desenha os 8 pontos simétricos do círculo
void drawCirclePoints(int xc, int yc, int x, int y) {
    drawPixel(xc + x, yc + y);
    drawPixel(xc - x, yc + y);
    drawPixel(xc + x, yc - y);
    drawPixel(xc - x, yc - y);
    drawPixel(xc + y, yc + x);
    drawPixel(xc - y, yc + x);
    drawPixel(xc + y, yc - x);
    drawPixel(xc - y, yc - x);
}

// Algoritmo do Ponto Médio para Círculo
void midpointCircle(Point center, int radius) {
    int x = 0;
    int y = radius;
    int p = 1 - radius;

    drawCirclePoints(center.x, center.y, x, y);

    while (x < y) {
        x++;
        if (p < 0) {
            p += 2 * x + 1;
        } else {
            y--;
            p += 2 * (x - y) + 1;
        }
        drawCirclePoints(center.x, center.y, x, y);
    }
}

// Desenha os 4 pontos simétricos da elipse
void drawEllipsePoints(int xc, int yc, int x, int y) {
    drawPixel(xc + x, yc + y);
    drawPixel(xc - x, yc + y);
    drawPixel(xc + x, yc - y);
    drawPixel(xc - x, yc - y);
}

// Algoritmo do Ponto Médio para Elipse
void midpointEllipse(Point center, int rx, int ry) {
    // Região 1
    int x = 0;
    int y = ry;
    long long rx2 = (long long)rx * rx;
    long long ry2 = (long long)ry * ry;
    long long p1 = ry2 - rx2 * ry + (0.25 * rx2);

    drawEllipsePoints(center.x, center.y, x, y);

    while ((2 * ry2 * x) < (2 * rx2 * y)) {
        x++;
        if (p1 < 0) {
            p1 += 2 * ry2 * x + ry2;
        } else {
            y--;
            p1 += 2 * ry2 * x - 2 * rx2 * y + ry2;
        }
        drawEllipsePoints(center.x, center.y, x, y);
    }

    // Região 2
    long long p2 = ry2 * (x + 0.5) * (x + 0.5) + rx2 * (y - 1) * (y - 1) - rx2 * ry2;
    while (y > 0) {
        y--;
        if (p2 > 0) {
            p2 += -2 * rx2 * y + rx2;
        } else {
            x++;
            p2 += 2 * ry2 * x - 2 * rx2 * y + rx2;
        }
        drawEllipsePoints(center.x, center.y, x, y);
    }
}


// --- Funções de Callback do GLUT ---

void display() {
    // NÃO limpa a tela aqui, para que os desenhos persistam.
    // A limpeza só ocorrerá quando o usuário apertar espaço.
    // O GLUT_SINGLE buffer garante que o desenho seja direto na tela.
    // Se estivesse usando GLUT_DOUBLE, precisaria limpar e redesenhar tudo.

    // A abordagem mais robusta é limpar e redesenhar tudo a cada frame.
    // Vamos usar essa abordagem, pois é mais padrão no OpenGL.
    glClear(GL_COLOR_BUFFER_BIT);

    // Define a cor do desenho para branco
    glColor3f(1.0, 1.0, 1.0);

    // Percorre a lista de formas e desenha cada uma
    for (const auto& shape : shapes) {
        if (shape.type == DRAW_CIRCLE) {
            midpointCircle(shape.center, shape.rx);
        } else if (shape.type == DRAW_ELLIPSE) {
            midpointEllipse(shape.center, shape.rx, shape.ry);
        }
    }

    // Força a execução dos comandos de desenho
    glFlush();
}

void mouseClick(int button, int state, int x, int y) {
    // Apenas processa o clique quando o botão esquerdo é pressionado
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        // Converte as coordenadas do mouse para o sistema de coordenadas do mundo
        Point currentPoint = {x, windowHeight - y};
        std::cout << "Clique em: (" << currentPoint.x << ", " << currentPoint.y << ")\n";

        if (currentMode == DRAW_CIRCLE) {
            if (mouseClickCount == 0) {
                tempPoints[0] = currentPoint; // Armazena o centro
                mouseClickCount++;
                std::cout << "Centro do circulo definido. Clique novamente para definir o raio.\n";
            } else {
                tempPoints[1] = currentPoint; // Armazena o ponto final do raio
                // Calcula o raio como a distância euclidiana
                int radius = static_cast<int>(sqrt(pow(tempPoints[1].x - tempPoints[0].x, 2) + pow(tempPoints[1].y - tempPoints[0].y, 2)));
                
                // Adiciona o novo círculo à lista de formas
                shapes.push_back({DRAW_CIRCLE, tempPoints[0], radius, radius});
                
                std::cout << "Circulo criado com raio: " << radius << "\n";
                mouseClickCount = 0; // Reseta para o próximo círculo
                glutPostRedisplay(); // Solicita que a tela seja redesenhada
            }
        } else if (currentMode == DRAW_ELLIPSE) {
            if (mouseClickCount == 0) {
                tempPoints[0] = currentPoint; // Armazena o centro
                mouseClickCount++;
                std::cout << "Centro da elipse definido. Clique para definir o raio X.\n";
            } else if (mouseClickCount == 1) {
                tempPoints[1] = currentPoint; // Armazena o ponto final do raio X
                mouseClickCount++;
                std::cout << "Raio X definido. Clique para definir o raio Y.\n";
            } else {
                tempPoints[2] = currentPoint; // Armazena o ponto final do raio Y
                
                // Calcula os raios como a distância horizontal e vertical do centro
                int rx = abs(tempPoints[1].x - tempPoints[0].x);
                int ry = abs(tempPoints[2].y - tempPoints[0].y);

                // Adiciona a nova elipse à lista de formas
                shapes.push_back({DRAW_ELLIPSE, tempPoints[0], rx, ry});

                std::cout << "Elipse criada com raios: (" << rx << ", " << ry << ")\n";
                mouseClickCount = 0; // Reseta para a próxima elipse
                glutPostRedisplay(); // Solicita que a tela seja redesenhada
            }
        }
    }
}

void keyboard(unsigned char key, int x, int y) {
    // Verifica se a tecla pressionada foi a barra de espaço
    if (key == ' ') { // ASCII para a barra de espaço é 32 ou ' '
        std::cout << "Tela limpa!\n";
        shapes.clear();       // Limpa o vetor de formas
        glutPostRedisplay();  // Solicita que a tela seja redesenhada (agora vazia)
    }
}

void processMenuEvents(int option) {
    mouseClickCount = 0; // Reseta a contagem de cliques ao mudar de modo
    switch (option) {
        case DRAW_CIRCLE:
            currentMode = DRAW_CIRCLE;
            std::cout << "Modo: Desenhar Circulo. Clique para definir o centro.\n";
            break;
        case DRAW_ELLIPSE:
            currentMode = DRAW_ELLIPSE;
            std::cout << "Modo: Desenhar Elipse. Clique para definir o centro.\n";
            break;
    }
}

void createMenu() {
    int menu = glutCreateMenu(processMenuEvents);
    glutAddMenuEntry("Desenhar Circulo (Ponto Medio)", DRAW_CIRCLE);
    glutAddMenuEntry("Desenhar Elipse (Ponto Medio)", DRAW_ELLIPSE);
    glutAttachMenu(GLUT_RIGHT_BUTTON); // Associa o menu ao botão direito do mouse
}

void init() {
    // Define a cor de fundo (preto)
    glClearColor(0.0, 0.0, 0.0, 1.0);
    // Configura o sistema de coordenadas 2D
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, windowWidth, 0, windowHeight);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB); // Modo de buffer único
    glutInitWindowSize(windowWidth, windowHeight);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Algoritmos de Curvas - Ponto Medio");

    init(); // Função de inicialização

    // Registra as funções de callback
    glutDisplayFunc(display);
    glutMouseFunc(mouseClick);
    glutKeyboardFunc(keyboard);

    // Cria o menu
    createMenu();

    std::cout << "Instrucoes:\n";
    std::cout << "1. Clique com o botao direito para selecionar a forma a ser desenhada.\n";
    std::cout << "2. Siga as instrucoes no console para clicar na tela e definir a forma.\n";
    std::cout << "3. Pressione a BARRA DE ESPACO para limpar todos os desenhos.\n";

    glutMainLoop(); // Inicia o loop principal do GLUT
    return 0;
}

 // g++ -fdiagnostics-color=always -g "C:\Projetos CG\QUESTAOD/main.cpp" -o "C:\Projetos CG\QUESTAOD/main.exe" -IC:/msys64/mingw64/include -LC:/msys64/mingw64/lib -lfreeglut -lopengl32 -lglu32