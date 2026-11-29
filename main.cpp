/*

instrucoes de compilacao e execucao:

g++ main.cpp -o simulador -lglfw -lGL -lGLU
./simulador <raio> <posicao do sol ([E,D], [C,B], [F,T])>
E = Esquerda, D = Direita, C = Cima, B = Baixo, F = Frente, T = Tras.

A tecla F muda a visao!
A tecla R alterna entre o modo de visualizacao solido e em malha!
A tecla C alterna entre decolar e pousar na camera proxima.

*/
#include <bits/stdc++.h>
#define GLFW_INCLUDE_GLU
#include <GLFW/glfw3.h>
#include "Esfera.h"
#include "keyManager.cpp"
#include "camManager.cpp"

using namespace std;

bool lerNumero(string texto, float& valor){
    if(texto.empty() || (!isdigit(static_cast<unsigned char>(texto[0])) &&
        texto[0] != '.' && texto[0] != ',' && texto[0] != '-' && texto[0] != '+'))
        return false;
    replace(texto.begin(), texto.end(), ',', '.');
    char* fim = nullptr;
    valor = strtof(texto.c_str(), &fim);
    return fim != texto.c_str() && *fim == '\0' && isfinite(valor);
}

string lerPosicao(int argc, char* argv[], GLfloat* posicao, float& raio, float& distanciaGrid){
    if(argc > 3)
        throw runtime_error("Use: \'nomeDoExecutavel\' <raio> <E|D,C|B,F|T>");

    raio = 0.25f;
    string codigo = "E,C,F";
    bool leuRaio = false, leuCodigo = false;

    for (int i = 1; i < argc; i++){
        float valor = 0.0f;
        if(!leuRaio && lerNumero(argv[i], valor)){
            if(valor <= 0.0f)
                throw runtime_error("O raio deve ser maior que zero.");
            raio = valor;
            leuRaio = true;
        } else if(!leuCodigo){
            codigo = argv[i];
            if(codigo.size() < 5)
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

void configurarCamera(int largura, int altura, const Camera& camera, double planoProximo, double planoDistante){
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, double(largura) / altura, planoProximo, planoDistante);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    camera.aplicarVisao();
}

void configurarPontoDeLuz(GLfloat posicaoLuz[4]){
    const GLfloat ambienteGlobal[] = {0.25f, 0.25f, 0.25f, 1.0f};
    const GLfloat ambiente[] = {0.2f, 0.2f, 0.2f, 1.0f};
    const GLfloat difusa[] = {1.4f, 1.4f, 1.4f, 1.4f};
    const GLfloat especular[] = {0.5f, 0.5f, 0.5f, 1.0f};

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambienteGlobal);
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

void movimentarCameraProxima(Camera& cameraProxima, float dt, float raio,
    double altitudeChao, double altitudeVoo, double duracaoAnimacao,
    double& progressoVoo, double deltaAlvo,
    double& velocidadeCurva, double& velocidadeAngular,
    double normalPos[3], double frenteVoo[3]){
    const double passoAltura = (dt / duracaoAnimacao) * 0.35;

    if(voar) progressoVoo = min(1.0, progressoVoo + passoAltura);
    else progressoVoo = max(0.0, progressoVoo - passoAltura);

    // Nos primeiros 30% (decolagem) ou ultimos 30% (pouso) o aviao corre na pista (t = 0);
    // entre 30% e 100% ele sobe/desce suavemente enquanto avanca rapido para frente.
    double t;
    if(progressoVoo <= 0.3) t = 0.0;
    else t = pow((progressoVoo - 0.3) / 0.7, 2.0) * (3.0 - 2.0 * ((progressoVoo - 0.3) / 0.7));
    const double rOrbita = raio + altitudeChao + (altitudeVoo - altitudeChao) * t;

    if(progressoVoo > 0.0){
        // Curva para a esquerda/direita rotacionando o vetor de direcao do voo em torno da normal radial
        double anguloCurva = 0.0;
        if(setaEsquerdaPressionada) anguloCurva -= velocidadeCurva * t * dt;
        if(setaDireitaPressionada)  anguloCurva += velocidadeCurva * t * dt;
        if(setaBaixoPressionada){
            if(velocidadeAngular > -2.0) velocidadeAngular = velocidadeAngular - (velocidadeAngular * 0.03);
            if(velocidadeCurva > -2.0) velocidadeCurva = velocidadeCurva - (velocidadeCurva * 0.03);
        }
        if(setaCimaPressionada){
            if(velocidadeAngular < 2.0) velocidadeAngular = velocidadeAngular + (velocidadeAngular * 0.03);
            if(velocidadeCurva < 2.0) velocidadeCurva = velocidadeCurva + (velocidadeCurva * 0.03);
        }

        if(anguloCurva != 0.0){
            // Vetor direita = frenteVoo x normalPos
            const double direita[3] = {
                frenteVoo[1] * normalPos[2] - frenteVoo[2] * normalPos[1],
                frenteVoo[2] * normalPos[0] - frenteVoo[0] * normalPos[2],
                frenteVoo[0] * normalPos[1] - frenteVoo[1] * normalPos[0]
            };
            const double cCurva = cos(anguloCurva);
            const double sCurva = sin(anguloCurva);
            for (int i = 0; i < 3; i++)
                frenteVoo[i] = cCurva * frenteVoo[i] + sCurva * direita[i];
        }

        // Acelera na pista antes de subir na decolagem e continua avancando na pista apos tocar o chao no pouso
        const double passo = (velocidadeAngular * progressoVoo * progressoVoo + 0.3 * sin(progressoVoo * PI)) * dt;
        const double cPasso = cos(passo);
        const double sPasso = sin(passo);
        for (int i = 0; i < 3; i++){
            const double novaNormal = cPasso * normalPos[i] + sPasso * frenteVoo[i];
            const double novaFrente = -sPasso * normalPos[i] + cPasso * frenteVoo[i];
            normalPos[i] = novaNormal;
            frenteVoo[i] = novaFrente;
        }

        // Re-ortonormalizacao para evitar erro numerico acumulado
        const double normaN = sqrt(normalPos[0] * normalPos[0] + normalPos[1] * normalPos[1] + normalPos[2] * normalPos[2]);
        for (int i = 0; i < 3; i++) normalPos[i] /= normaN;

        const double proj = frenteVoo[0] * normalPos[0] + frenteVoo[1] * normalPos[1] + frenteVoo[2] * normalPos[2];
        for (int i = 0; i < 3; i++) frenteVoo[i] -= proj * normalPos[i];
        const double normaF = sqrt(frenteVoo[0] * frenteVoo[0] + frenteVoo[1] * frenteVoo[1] + frenteVoo[2] * frenteVoo[2]);
        for (int i = 0; i < 3; i++) frenteVoo[i] /= normaF;
    }

    cameraProxima.updateCamera(rOrbita * normalPos[0], rOrbita * normalPos[1], rOrbita * normalPos[2],
        rOrbita * (cos(deltaAlvo + (voar ? -0.35 : 0.35) * t * (1.0 - t)) * normalPos[0] + sin(deltaAlvo) * frenteVoo[0]),
        rOrbita * (cos(deltaAlvo + (voar ? -0.35 : 0.35) * t * (1.0 - t)) * normalPos[1] + sin(deltaAlvo) * frenteVoo[1]),
        rOrbita * (cos(deltaAlvo + (voar ? -0.35 : 0.35) * t * (1.0 - t)) * normalPos[2] + sin(deltaAlvo) * frenteVoo[2]),
        normalPos[0], normalPos[1], normalPos[2]);
}

int main(int argc, char *argv[]){
    GLfloat posicaoLuz[4];
    float raio = 0.25f;
    float distanciaGrid = 1.5f;
    string codigo;
    
    //checando erro no argc argv
    try {
        codigo = lerPosicao(argc, argv, posicaoLuz, raio, distanciaGrid);
    } catch (const exception& erro){
        cerr << erro.what() << '\n';
        return 1;
    }
    if(!glfwInit()) return 1;
    

    
    int largura = 750, altura = 650;
    string titulo = "Super MINI FLIGHT simulator :D - " + codigo + " (F - mudar a visao, C - decolar)";
    GLFWwindow* janela = glfwCreateWindow(largura, altura, titulo.c_str(), nullptr, nullptr);
    
    if(!janela){
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(janela);
    glfwSetKeyCallback(janela, teclado);

    glfwSwapInterval(1);
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);

    // instanciando objetos e chamando funcoes :D
    Esfera planeta(raio, 36, 18);
    Esfera sol(raio * 4.0f, 72, 36);

    const double escala = max(1.0, raio / 0.25);
    Camera cameraPrincipal(0.0, 2.0 * escala, 7.0 * escala,0,0,0,0,1,0);
    
    // Instanciando camera mais proxima sobre a superficie do planeta
    const double altitudeChao = raio * 0.02;
    const double altitudeVoo = raio * 0.35;
    const double duracaoAnimacao = 0.6;
    const double raioInicial = raio + altitudeChao;
    double progressoVoo = 0.0;
    const double deltaAlvo = 0.8;
    double velocidadeCurva = 0.5, velocidadeAngular = 0.4;

    // Vetor radial unitario (posicao na esfera / vetor up local) e tangente unitario (direcao do voo)
    double normalPos[3] = {1.0, 0.0, 0.0};
    double frenteVoo[3] = {0.0, 0.0, 1.0};
    // camera do aviao :3
    Camera cameraProxima(raioInicial * normalPos[0], raioInicial * normalPos[1], raioInicial * normalPos[2],
        raioInicial * (cos(deltaAlvo) * normalPos[0] + sin(deltaAlvo) * frenteVoo[0]),
        raioInicial * (cos(deltaAlvo) * normalPos[1] + sin(deltaAlvo) * frenteVoo[1]),
        raioInicial * (cos(deltaAlvo) * normalPos[2] + sin(deltaAlvo) * frenteVoo[2]),
        normalPos[0], normalPos[1], normalPos[2]);

    const float velocidade = 2.0f;
    double tempoAnterior = glfwGetTime();

    while(!glfwWindowShouldClose(janela)){

        glfwGetFramebufferSize(janela, &largura, &altura);
        if(largura <= 0 || altura <= 0){
            glfwWaitEvents();
            tempoAnterior = glfwGetTime();
            continue;
        }

        const double agora = glfwGetTime();
        const float dt = float(agora - tempoAnterior);
        tempoAnterior = agora;

        //Fazendo a troca das cameras se voce aperta F
        Camera& cameraAtiva = cameraProximaBool ? cameraProxima : cameraPrincipal;

        if(cameraProximaBool){
            movimentarCameraProxima(cameraProxima, dt, raio,
                altitudeChao, altitudeVoo, duracaoAnimacao,
                progressoVoo, deltaAlvo,
                velocidadeCurva, velocidadeAngular,
                normalPos, frenteVoo);
        } 
        else{
            if(setaEsquerdaPressionada)
                cameraPrincipal.moverHorizontal(-velocidade * dt);

            if(setaDireitaPressionada)
                cameraPrincipal.moverHorizontal(velocidade * dt);
        }

        glViewport(0, 0, largura, altura);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        const double planoProximo = cameraProximaBool ? 0.01 * raio : 0.1 * escala;
        configurarCamera(largura, altura, cameraAtiva, planoProximo, 100.0 * escala);
        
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
