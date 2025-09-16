#include <GL/freeglut.h>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>   // Necessário para o std::stringstream
#include <iomanip>   // Necessário para o std::fixed e std::setprecision

// Enum para controlar a máquina de estados
enum GameState {
    ESTADO_INICIAL,
    ANIMANDO_TRANSLACAO,
    ESTADO_TRANSLADADO,
    ANIMANDO_ROTACAO,
    ESTADO_FINAL
};

// Estrutura para um vértice 3D
struct Vertex {
    float x, y, z;
};

// --- Variáveis Globais ---
GameState currentState = ESTADO_INICIAL;

// Vértices nos diferentes estados
Vertex initialVertices[5];
Vertex translatedVertices[5];
Vertex finalVertices[5];
Vertex currentVertices[5]; // Vértices a serem renderizados no frame atual

const char* vertexLabels[5] = {"A", "B", "C", "D", "E"};

// Variável de controle da animação (0.0 a 1.0)
float animationProgress = 0.0f;
const float ANIMATION_SPEED = 0.01f; // Ajuste para controlar a velocidade

// Configurações da câmera
float camX = 75.0f, camY = 75.0f, camZ = 90.0f;


// --- Funções do Programa ---

// Função para desenhar texto na tela
void drawText(float x, float y, float z, const std::string& text) {
    glRasterPos3f(x, y, z);
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    }
}

// Função para desenhar o poliedro (arestas, esferas e texto)
void drawPolyhedron() {
    // Desenha as arestas da base
    glColor3f(1.0f, 1.0f, 1.0f); // Branco
    glBegin(GL_LINE_LOOP);
    glVertex3f(currentVertices[0].x, currentVertices[0].y, currentVertices[0].z); // A
    glVertex3f(currentVertices[1].x, currentVertices[1].y, currentVertices[1].z); // B
    glVertex3f(currentVertices[2].x, currentVertices[2].y, currentVertices[2].z); // C
    glVertex3f(currentVertices[3].x, currentVertices[3].y, currentVertices[3].z); // D
    glEnd();

    // Desenha as arestas da pirâmide
    glBegin(GL_LINES);
    for (int i = 0; i < 4; ++i) {
        glVertex3f(currentVertices[i].x, currentVertices[i].y, currentVertices[i].z);
        glVertex3f(currentVertices[4].x, currentVertices[4].y, currentVertices[4].z); // E
    }
    glEnd();
    
    // Desenha as "bolinhas" e o texto em cada vértice
    for (int i = 0; i < 5; ++i) {
        glPushMatrix();
        glTranslatef(currentVertices[i].x, currentVertices[i].y, currentVertices[i].z);
        glColor3f(1.0f, 0.8f, 0.0f); // Amarelo
        glutSolidSphere(0.8, 16, 16); // Desenha a bolinha (esfera)
        glPopMatrix();
        
        // Prepara o texto para ser exibido
        std::stringstream ss;
        ss << std::fixed << std::setprecision(1) 
           << vertexLabels[i] << " (" << currentVertices[i].x 
           << ", " << currentVertices[i].y 
           << ", " << currentVertices[i].z << ")";
        
        glColor3f(1.0f, 1.0f, 1.0f); // Texto branco
        drawText(currentVertices[i].x + 1.2, currentVertices[i].y, currentVertices[i].z, ss.str());
    }
}

// Reseta a simulação para o estado inicial
void resetSimulation() {
    currentState = ESTADO_INICIAL;
    animationProgress = 0.0f;
    for (int i = 0; i < 5; ++i) {
        currentVertices[i] = initialVertices[i];
    }
}

// Função de inicialização de dados e do OpenGL
void init() {
    glClearColor(0.1f, 0.1f, 0.2f, 1.0f); // Fundo azul escuro
    glEnable(GL_DEPTH_TEST);

    // ESTADO 1: Coordenadas Iniciais
    initialVertices[0] = {10, 30, 0};  // A
    initialVertices[1] = {30, 30, 0};  // B
    initialVertices[2] = {30, 10, 0};  // C
    initialVertices[3] = {10, 10, 0};  // D
    initialVertices[4] = {20, 20, 25}; // E

    // ESTADO 2: Coordenadas Transladadas (D na origem)
    float transX = -10, transY = -10, transZ = 0;
    for (int i = 0; i < 5; ++i) {
        translatedVertices[i] = {
            initialVertices[i].x + transX,
            initialVertices[i].y + transY,
            initialVertices[i].z + transZ
        };
    }

    // ESTADO 3: Coordenadas Finais (Rotação Rx 90°)
    // A matriz de rotação Rx(+90) transforma (x, y, z) -> (x, z, -y) usando sistema a direita
    // mas a forma mais simples é aplicar a rotação sobre o ponto ja transladado.
    for (int i = 0; i < 5; ++i) {
        // Rotacao de +90 graus em torno do eixo X
        float oldY = translatedVertices[i].y;
        float oldZ = translatedVertices[i].z;
        finalVertices[i] = {
            translatedVertices[i].x,
            (oldY * 0) + (oldZ * -1), // cos(90)=0, -sin(90)=-1
            (oldY * 1) + (oldZ * 0)  // sin(90)=1,  cos(90)=0
        };
    }
    
    // Inicia com as coordenadas atuais sendo as iniciais
    resetSimulation();
}

// Função de renderização principal
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 800.0 / 600.0, 1.0, 200.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(camX, camY, camZ, 15, 15, 5, 0, 1, 0); // Câmera olhando para o centro do objeto

    // Desenha eixos para referência
    glBegin(GL_LINES);
    // X (vermelho)
    glColor3f(1, 0, 0); glVertex3f(0, 0, 0); glVertex3f(30, 0, 0);
    // Y (verde)
    glColor3f(0, 1, 0); glVertex3f(0, 0, 0); glVertex3f(0, 30, 0);
    // Z (azul)
    glColor3f(0, 0, 1); glVertex3f(0, 0, 0); glVertex3f(0, 0, 30);
    glEnd();

    drawPolyhedron();

    glutSwapBuffers();
}

// Função de callback do teclado
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case ' ': // Tecla Espaço
            if (currentState == ESTADO_INICIAL) {
                animationProgress = 0.0f;
                currentState = ANIMANDO_TRANSLACAO;
            } else if (currentState == ESTADO_TRANSLADADO) {
                animationProgress = 0.0f;
                currentState = ANIMANDO_ROTACAO;
            }
            break;
        case 13: // Tecla Enter
            resetSimulation();
            break;
        case 27: // Tecla ESC para sair
            glutLeaveMainLoop();
            break;
    }
    glutPostRedisplay();
}

// Função de timer para animação
void timer(int value) {
    bool needsRedraw = false;

    if (currentState == ANIMANDO_TRANSLACAO) {
        if (animationProgress < 1.0f) {
            animationProgress += ANIMATION_SPEED;
            // Interpolação Linear (Lerp) para cada vértice
            for (int i = 0; i < 5; ++i) {
                currentVertices[i].x = initialVertices[i].x + (translatedVertices[i].x - initialVertices[i].x) * animationProgress;
                currentVertices[i].y = initialVertices[i].y + (translatedVertices[i].y - initialVertices[i].y) * animationProgress;
                currentVertices[i].z = initialVertices[i].z + (translatedVertices[i].z - initialVertices[i].z) * animationProgress;
            }
        } else {
            animationProgress = 1.0f;
            for(int i=0; i<5; ++i) currentVertices[i] = translatedVertices[i];
            currentState = ESTADO_TRANSLADADO;
        }
        needsRedraw = true;
    } 
    else if (currentState == ANIMANDO_ROTACAO) {
         if (animationProgress < 1.0f) {
            animationProgress += ANIMATION_SPEED;
            for (int i = 0; i < 5; ++i) {
                currentVertices[i].x = translatedVertices[i].x + (finalVertices[i].x - translatedVertices[i].x) * animationProgress;
                currentVertices[i].y = translatedVertices[i].y + (finalVertices[i].y - translatedVertices[i].y) * animationProgress;
                currentVertices[i].z = translatedVertices[i].z + (finalVertices[i].z - translatedVertices[i].z) * animationProgress;
            }
        } else {
            animationProgress = 1.0f;
            for(int i=0; i<5; ++i) currentVertices[i] = finalVertices[i];
            currentState = ESTADO_FINAL;
        }
        needsRedraw = true;
    }

    if(needsRedraw){
        glutPostRedisplay(); // Pede ao GLUT para redesenhar a cena
    }
    
    glutTimerFunc(16, timer, 0); // Chama a si mesma a cada ~16ms (~60 FPS)
}

// Função principal
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1024, 768);
    glutCreateWindow("Transformacoes Geometricas - Poliedro");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, timer, 0); // Inicia o loop de animação
    
    std::cout << "------------------------------------------" << std::endl;
    std::cout << "Pressione ESPACO para avancar os passos." << std::endl;
    std::cout << "Pressione ENTER para reiniciar." << std::endl;
    std::cout << "Pressione ESC para sair." << std::endl;
    std::cout << "------------------------------------------" << std::endl;
    
    glutMainLoop();

    return 0;
}