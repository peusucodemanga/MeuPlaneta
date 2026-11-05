#include <bits/stdc++.h>
#define GLFW_INCLUDE_GLU
#include <GLFW/glfw3.h>

#include "Esfera.h"
using namespace std;


// variavel para alternar os modos de exibicao.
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

void configurarCamera(int largura, int altura, float raio){
    float escala = max(1.0f, raio / 0.25f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    //(angulo de visao, proporcao da tela, near, far)
    gluPerspective(60.0, double(largura) / altura, 0.1 * escala, 100.0 * escala);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    // eyeX, eyeY, eyeZ
    // centerX, centerY, centerZ
    // upX, upY, upZ
    gluLookAt(
    0.0, 2.0 * escala, 7.0 * escala,  // De frente, um pouco acima
    0.0, 0.0, 0.0,  
    0.0, 1.0, 0.0
);
}

bool lerNumero(string texto, float& valor){
    if (texto.empty() || (!isdigit(static_cast<unsigned char>(texto[0])) &&
        texto[0] != '.' && texto[0] != ',' && texto[0] != '-' && texto[0] != '+'))
        return false;
    replace(texto.begin(), texto.end(), ',', '.');
    char* fim = nullptr;
    valor = strtof(texto.c_str(), &fim);
    return fim != texto.c_str() && *fim == '\0' && isfinite(valor);
}

string lerPosicao(int argc, char* argv[], GLfloat* posicao, float& raio, float& distanciaGrid){
    if (argc > 3)
        throw runtime_error("Use: \'nomeDoExecutavel\' <raio> <E|D,C|B,F|T>");
    
    raio = 0.25f;
    string codigo = "E,C,F";
    bool leuRaio = false, leuCodigo = false;

    for (int i = 1; i < argc; i++){
        float valor = 0.0f;
        if (!leuRaio && lerNumero(argv[i], valor)){
            if (valor <= 0.0f)
                throw runtime_error("O raio deve ser maior que zero.");
            raio = valor;
            leuRaio = true;
        } else if (!leuCodigo){
            codigo = argv[i];
            if (codigo.size() < 5)
                throw runtime_error("Use: \'nomeDoExecutavel\' <raio> <E|D,C|B,F|T>");
            leuCodigo = true;
        } else {
            throw runtime_error("Use: \'nomeDoExecutavel\' <raio> <E|D,C|B,F|T>");
        }
    }

    distanciaGrid = max(1.5f, 6.0f * raio);

    // setando posicao com base na string
    posicao[0] = codigo[0] == 'E' ? -distanciaGrid : distanciaGrid;
    posicao[1] = codigo[2] == 'C' ?  distanciaGrid : -distanciaGrid;
    posicao[2] = codigo[4] == 'T' ? -distanciaGrid : distanciaGrid;
    posicao[3] = 1.0f; 
    return codigo;
}

void proporcaoTela(int largura, int altura){
        double proporcao = double(largura) / altura;
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();

        //Bia falou em aula que aqui era a parte do cone da camera
        glFrustum(-0.05 * proporcao, 0.05 * proporcao, -0.05, 0.05, 0.1, 100.0);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glTranslatef(0.0f, 0.0f, -6.0f);
        // glRotatef(20.0f, 1.0f, 0.0f, 0.0f);
        // glRotatef(-30.0f, 0.0f, 1.0f, 0.0f);
}

void configurarPontoDeLuz(GLfloat posicaoLuz[4]){
    const GLfloat semAmbienteGlobal[] = {0.0f, 0.0f, 0.0f, 1.0f};
    const GLfloat ambiente[] = {0.2f, 0.2f, 0.2f, 1.0f};
    const GLfloat difusa[] = {1.4f, 1.4f, 1.4f, 1.4f};
    const GLfloat especular[] = {0.5f, 0.5f, 0.5f, 1.0f};

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, semAmbienteGlobal);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);
    glLightfv(GL_LIGHT0, GL_SPECULAR, especular);
    glDisable(GL_LIGHTING);
    
    glColor3f(1.0f, 1.0f, 0.0f);
    glPointSize(8.0f);
    glBegin(GL_POINTS);
    glVertex3fv(posicaoLuz);
    glEnd();
    glEnable(GL_LIGHTING);
}

void desenharGridSol(float d){
    //coordenadas das retas pra mosrtar o grid de onde o Sol poderia ficar
    const GLfloat quinas[8][3] = {
        {-d, -d, -d}, { d, -d, -d},
        { d,  d, -d}, {-d,  d, -d},
        {-d, -d,  d}, { d, -d,  d},
        { d,  d,  d}, {-d,  d,  d}
    };
    const int arestas[12][2] = {
        {0,1}, {1,2}, {2,3}, {3,0},
        {4,5}, {5,6}, {6,7}, {7,4},
        {0,4}, {1,5}, {2,6}, {3,7}
    };

    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT |
                 GL_LINE_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glLineWidth(1.0f);
    glColor4f(0.35f, 0.35f, 0.35f, 0.45f);

    
    //Fazendo as linhas em SI >:(
    glBegin(GL_LINES);
    for (const auto& aresta : arestas){
        glVertex3fv(quinas[aresta[0]]);
        glVertex3fv(quinas[aresta[1]]);
    }
    glEnd();
    glPopAttrib();
}

int main(int argc, char *argv[]){
    GLfloat posicaoLuz[4];
    float raio = 0.25f;
    float distanciaGrid = 1.5f;
    string codigo;
    
    //checando erro no argcarv
    try {
        codigo = lerPosicao(argc, argv, posicaoLuz, raio, distanciaGrid);
    } catch (const exception& erro) {
        cerr << erro.what() << '\n';
        return 1;
    }
    
    if(!glfwInit()) return 1;

    int largura = 600, altura = 600;

    string titulo = "Super MINI FLIGHT simulator :D - " + codigo;
    GLFWwindow* janela = glfwCreateWindow(largura, altura, titulo.c_str(), nullptr, nullptr);
    
    if(!janela){
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(janela);
    glfwSetKeyCallback(janela, teclado);

    glfwSwapInterval(1);
    glEnable(GL_DEPTH_TEST);

    // instanciando objetos e chamando funcoes :D
    Esfera planeta(raio, 36, 18);
    Esfera sol(raio * 4.0f, 72, 36);

    while(!glfwWindowShouldClose(janela)){
        glfwGetFramebufferSize(janela, &largura, &altura);
        if (largura <= 0 || altura <= 0) {
            glfwWaitEvents();
            continue;
        }
        glViewport(0, 0, largura, altura);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // Deixando a tela sem mudar a proporção
        proporcaoTela(largura, altura);
        
        // ajustando a posicao da camera para ver a terra e o sol
        configurarCamera(largura, altura, raio);
        
        // A posicao e aplicada depois das transformacoes da camera.
        glLightfv(GL_LIGHT0, GL_POSITION, posicaoLuz);
        
        //Colocando a luz >:DDD
        configurarPontoDeLuz(posicaoLuz);
        
        // resenha esferica
        const GLfloat especularTerra[] = {0.35f, 0.35f, 0.35f, 1.0f};
        glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, especularTerra);
        glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 32.0f);
        glColor3f(0.1f, 0.45f, 0.9f);
        planeta.desenhar();
        desenharGridSol(distanciaGrid);

        // setando as coisas pro sol.
        glPushMatrix();
        // movendo o sol pra longe
        glTranslatef(posicaoLuz[0], posicaoLuz[1], posicaoLuz[2]);

        glDisable(GL_LIGHTING);
        glColor3f(1.0f, 1.0f, 0.0f);
        sol.desenhar();
        glEnable(GL_LIGHTING);

        glPopMatrix();

        glfwSwapBuffers(janela);
        glfwPollEvents();
    }

    glfwDestroyWindow(janela);
    glfwTerminate();
    return 0;
}