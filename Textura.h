#pragma once
#include <bits/stdc++.h>
#define GLFW_INCLUDE_GLU
#include <GLFW/glfw3.h>

using namespace std;

typedef struct{
    int largura = 0;
    int altura = 0;
    vector<unsigned char> pixels;
}Imagem;

// le o proximo valor do cabecalho pulando as # 
bool lerProximo(ifstream& arq, string& str){
    while(arq >> str){
        if(str[0] == '#'){
            string s2;
            getline(arq, s2);
            continue;
        }
        return true;
    }
    return false;
}

// le imagem colorida PPM (tanto P6 binario quanto P3 texto)
Imagem carregarPPM(const string& caminho){
    ifstream arq(caminho, ios::binary);
    if(!arq) throw runtime_error("Erro ao abrir a textura: " + caminho);

    string tipo, larg, alt, mx;
    lerProximo(arq, tipo);
    if(tipo != "P6" && tipo != "P3") throw runtime_error("Erro! A textura precisa estar em formato PPM!");

    lerProximo(arq, larg);
    lerProximo(arq, alt);
    lerProximo(arq, mx);

    Imagem img;
    img.largura = stoi(larg);
    img.altura = stoi(alt);
    int maxVal = stoi(mx);

    int qBytes = img.largura * img.altura * 3;
    img.pixels.resize(qBytes);

    if(tipo == "P6"){
        arq.get();
        arq.read((char*)img.pixels.data(), qBytes);
    } else {
        for(int i = 0; i < qBytes; i++){
            int cor = 0;
            arq >> cor;
            img.pixels[i] = (unsigned char)((cor * 255) / maxVal);
        }
    }

    return img;
}

// le o heightmap em escala de cinzaS
Imagem carregarHeightmap(const string& caminho){
    ifstream arq(caminho, ios::binary);
    if(!arq) throw runtime_error("Erro ao abrir o heightmap: " + caminho);

    string tipo, largStr, altStr, mxStr;
    lerProximo(arq, tipo);
    lerProximo(arq, largStr);
    lerProximo(arq, altStr);
    lerProximo(arq, mxStr);

    Imagem hm;
    hm.largura = stoi(largStr);
    hm.altura = stoi(altStr);
    int mxVal = stoi(mxStr);

    int totalPixels = hm.largura * hm.altura;
    hm.pixels.resize(totalPixels);

    if(tipo == "P5"){
        arq.get();
        arq.read((char*)hm.pixels.data(), totalPixels);
    } else if(tipo == "P2"){
        for(int i = 0; i < totalPixels; i++){
            int v = 0;
            arq >> v;
            hm.pixels[i] = (unsigned char)((v * 255) / mxVal);
        }
    } else if(tipo == "P6" || tipo == "P3"){
        // se o heightmap estiver salvo em PPM colorido, converte pra cinza aqui mesmo
        arq.close();
        Imagem rgb = carregarPPM(caminho);
        for(int i = 0; i < totalPixels; i++){
            float r = rgb.pixels[i * 3 + 0];
            float g = rgb.pixels[i * 3 + 1];
            float b = rgb.pixels[i * 3 + 2];
            hm.pixels[i] = (unsigned char)(0.299f * r + 0.587f * g + 0.114f * b);
        }
    } else {
        throw runtime_error("Formato de heightmap nao suportado (use PGM ou PPM): " + caminho);
    }

    return hm;
}

// cria a textura no OpenGL e sobe os pixels do PPM pra GPU
GLuint criarTexturaOpenGL(const string& caminho){
    Imagem img = carregarPPM(caminho);

    GLuint id = 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    // evita que a textura fique torta se a largura nao for multipla de 4
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // repete na horizontal pra fechar o planeta e trava nos polos
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    // deixa a imagem mais suave de perto e de longe
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, img.largura, img.altura,
                 0, GL_RGB, GL_UNSIGNED_BYTE, img.pixels.data());

    return id;
}