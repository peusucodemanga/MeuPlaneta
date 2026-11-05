#include <bits/stdc++.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#define GLFW_INCLUDE_NONE
#include "Esfera.h"

using namespace std;

void bolinhaGigante(){
    
}

string lerPosicao(int argc, char* argv[], GLfloat* posicao) {
    if (argc > 2)
        throw runtime_error(":( errou");
    
    string codigo = argc == 2 ? argv[1] : "E,C,F";

    posicao[0] = codigo[0] == 'E' ? -1.0f : 1.0f;
    posicao[1] = codigo[2] == 'C' ?  1.0f : -1.0f;
    posicao[2] = codigo[4] == 'T' ? -1.0f : 1.0f;
    posicao[3] = 1.0f; 
    return codigo;
}

void configurarPontoDeLuz() {
    const GLfloat ambiente[] = {0.2f, 0.2f, 0.2f, 1.0f};
    const GLfloat difusa[] = {1.0f, 1.0f, 1.0f, 1.0f};
    const GLfloat especular[] = {0.5f, 0.5f, 0.5f, 1.0f};

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, especular);
}

int main(int argc, char *argv[]) {
    if (!glfwInit()) return 1;

    // int raio = atoi(argv[1]);
    // calcular com base no tamanho do raio
    int largura = 600, altura = 600; 

    GLFWwindow* janela = glfwCreateWindow(largura, altura, "Super MINI FLIGHT simulator :D", nullptr, nullptr);
    if (!janela) {
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(janela);
    if (!gladLoadGL(glfwGetProcAddress) || !GLAD_GL_VERSION_3_3) {
        glfwDestroyWindow(janela);
        glfwTerminate();
        return 1;
    }
    
    glfwSwapInterval(1);
    glEnable(GL_DEPTH_TEST);

    Esfera planeta(0.5,36,18);

    while (!glfwWindowShouldClose(janela)) {
        glfwGetFramebufferSize(janela, &largura, &altura);
        glViewport(0, 0, largura, altura);
        
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // resenha esferica
        planeta.desenhar();

        glfwSwapBuffers(janela);
        glfwPollEvents();
    }

    glfwDestroyWindow(janela);
    glfwTerminate();
    return 0;
}