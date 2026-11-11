#include <bits/stdc++.h>
#define GLFW_INCLUDE_GLU
#include <GLFW/glfw3.h>
using namespace std;
bool malha = false;

// Função chamada automaticamente pelo GLFW quando uma tecla é pressionada
void teclado(GLFWwindow* /*janela*/, int tecla, int /*scancode*/, int acao, int /*mods*/){
    
    // apertar R pra mudar o modo de visualizacao 
    if(tecla == GLFW_KEY_R && acao == GLFW_PRESS){
        // invertendo o estado
        malha = 1 - malha;
        
        if(malha) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // modo malha 
        else glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // modo solido
    }
}