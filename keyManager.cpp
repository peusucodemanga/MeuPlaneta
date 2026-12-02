#include <bits/stdc++.h>
#define GLFW_INCLUDE_GLU
#include <GLFW/glfw3.h>
using namespace std;

bool malha = false;
bool setaEsquerdaPressionada = false;
bool setaDireitaPressionada = false;
bool cameraProximaBool = false;
bool setaCimaPressionada = false;
bool setaBaixoPressionada = false;
bool voar = false;

// Função chamada automaticamente pelo GLFW quando uma tecla é pressionada
void teclado(GLFWwindow* /*janela*/, int tecla, int /*scancode*/, int acao, int /*mods*/){
    // apertar R pra mudar o modo de visualizacao 
    if(tecla == GLFW_KEY_R && acao == GLFW_PRESS){
        // invertendo o estado
        malha = 1 - malha;
        
        if(malha) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // modo malha 
        else glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // modo solido
    }

    //prevencao de bug, antes quando eu apertava pro lado ele ia e parava do nada
    if (acao == GLFW_REPEAT)return;
    
    const bool pressionada = acao == GLFW_PRESS;

    if(tecla == GLFW_KEY_LEFT || tecla == GLFW_KEY_A) setaEsquerdaPressionada = pressionada;
    if(tecla == GLFW_KEY_RIGHT || tecla == GLFW_KEY_D) setaDireitaPressionada = pressionada;

    if(tecla == GLFW_KEY_UP || tecla == GLFW_KEY_W)  setaCimaPressionada = pressionada;
    if(tecla == GLFW_KEY_DOWN|| tecla == GLFW_KEY_S) setaBaixoPressionada = pressionada;
    if(tecla == GLFW_KEY_C && pressionada && cameraProximaBool) voar = !voar;
    if(tecla == GLFW_KEY_F && pressionada) cameraProximaBool = !cameraProximaBool;

}