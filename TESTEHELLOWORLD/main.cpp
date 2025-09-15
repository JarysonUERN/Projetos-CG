#include <iostream>
#define GLEW_STATIC // Necessário para linkagem estática do GLEW no Windows
#include <GL/glew.h>
#include <GLFW/glfw3.h>

int main() {
    // Inicializa GLFW
    if (!glfwInit()) {
        std::cerr << "Erro ao inicializar GLFW!" << std::endl;
        return -1;
    }

    // Define dicas para a versão do OpenGL 3.3 Core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Cria a janela
    GLFWwindow* window = glfwCreateWindow(800, 600, "Teste OpenGL Detalhado", NULL, NULL);
    if (window == NULL) {
        std::cerr << "Falha ao criar a janela GLFW!" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Inicializa GLEW
    if (glewInit() != GLEW_OK) {
        std::cerr << "Falha ao inicializar GLEW!" << std::endl;
        return -1;
    }

    std::cout << "Setup Concluido! Versao OpenGL: " << glGetString(GL_VERSION) << std::endl;

    // Loop principal da aplicação
    while (!glfwWindowShouldClose(window)) {
        // Limpa a tela com uma cor
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Troca os buffers da janela (desenho duplo)
        glfwSwapBuffers(window);

        // Processa eventos (teclado, mouse, fechar janela)
        glfwPollEvents();
    }

    // Finaliza GLFW
    glfwTerminate();
    return 0;
}