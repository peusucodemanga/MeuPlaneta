#pragma once
#include <bits/stdc++.h>
#include <cmath>
#include <GLFW/glfw3.h>
#include "Textura.h"
using namespace std;

#define PI 3.14159265359f

class Esfera{
public:
    vector<float> vertices;
    vector<float> normais;
    vector<float> texCoords;
    vector<int> indices;

    // O construtor recebe o raio e a resolução (linhas horizontais/paralelos e linhas verticais/meridianos)
    // (padrao com raio 1, 36 paralelos e 18 meridianos e parametros opcionais para o heightmap e altura maxima do relevo
    Esfera(float raio = 1.0f, int paralelos = 36, int meridianos = 18,
           const string& caminhoHeightmap = "", float escalaRelevo = 0.0f) : escalaRelevo(escalaRelevo){
        if(!caminhoHeightmap.empty()){
            heightmap = carregarHeightmap(caminhoHeightmap);
        }
        gerarGeometria(raio, paralelos, meridianos);
        if(!heightmap.pixels.empty()){
            recalcularNormais(paralelos, meridianos);
        }
    }

    float amostrarAltura(float u, float v) const {
        if(heightmap.pixels.empty()) return 0.0f;

        u = u - floorf(u);
        v = max(0.0f, min(1.0f, v));

        float fx = u * heightmap.largura;
        float fy = v * (heightmap.altura - 1);

        int x0 = (int)floorf(fx) % heightmap.largura;
        int x1 = (x0 + 1) % heightmap.largura;
        int y0 = max(0, min(heightmap.altura - 1, (int)floorf(fy)));
        int y1 = min(heightmap.altura - 1, y0 + 1);

        float dx = fx - floorf(fx);
        float dy = fy - floorf(fy);

        float h00 = heightmap.pixels[y0 * heightmap.largura + x0] / 255.0f;
        float h10 = heightmap.pixels[y0 * heightmap.largura + x1] / 255.0f;
        float h01 = heightmap.pixels[y1 * heightmap.largura + x0] / 255.0f;
        float h11 = heightmap.pixels[y1 * heightmap.largura + x1] / 255.0f;

        float topo = h00 * (1.0f - dx) + h10 * dx;
        float base = h01 * (1.0f - dx) + h11 * dx;
        return (topo * (1.0f - dy) + base * dy) * escalaRelevo;
    }

    // funcao que descobre a altura do solo exatamente abaixo do aviao (vai usar no piloto automatico
    float alturaNoPonto(double nx, double ny, double nz) const {
        if(heightmap.pixels.empty()) return 0.0f;

        double nzLim = max(-1.0, min(1.0, nz));
        float v = (float)(acos(nzLim) / PI);

        double phi = atan2(ny, nx);
        if(phi < 0.0) phi += 2.0 * PI;
        float u = (float)(phi / (2.0 * PI));

        return amostrarAltura(u, v);
    }

    void desenhar(GLuint texturaId = 0) const {
        if(texturaId != 0){
            glEnable(GL_TEXTURE_2D);
            glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
            glBindTexture(GL_TEXTURE_2D, texturaId);
            glEnableClientState(GL_TEXTURE_COORD_ARRAY);
            glTexCoordPointer(2, GL_FLOAT, 0, texCoords.data());
        }

        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_NORMAL_ARRAY);

        glVertexPointer(3, GL_FLOAT, 0, vertices.data());
        glNormalPointer(GL_FLOAT, 0, normais.data());

        // desenhando a esfera usando os índices gerados
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, indices.data());

        glDisableClientState(GL_VERTEX_ARRAY);
        glDisableClientState(GL_NORMAL_ARRAY);

        if(texturaId != 0){
            glDisableClientState(GL_TEXTURE_COORD_ARRAY);
            glDisable(GL_TEXTURE_2D);
        }
    }

private:
    Imagem heightmap;
    float escalaRelevo = 0.0f;

    void gerarGeometria(float raio, int paralelos, int meridianos){
        // Limpando a memória de arrays anteriores
        vector<float>().swap(vertices);
        vector<float>().swap(normais);
        vector<float>().swap(texCoords);
        indices.clear();

        float x, y, z, xy;
        float nx, ny, nz, lengthInv;

        float passoParalelo = 2 * PI / paralelos;
        float passoMeridiano = PI / meridianos;
        float anguloParalelo, anguloMeridiano;

        for(int i = 0; i <= meridianos; i++){
            anguloMeridiano = PI / 2 - i * passoMeridiano;
            float v = (float)i / meridianos;

            for(int j = 0; j <= paralelos; j++){
                anguloParalelo = j * passoParalelo;
                float u = (float)j / paralelos;
                float rFinal = raio + amostrarAltura(u, v);
                lengthInv = 1.0f / rFinal;

                xy = rFinal * cosf(anguloMeridiano);
                z = rFinal * sinf(anguloMeridiano);
                x = xy * cosf(anguloParalelo);
                y = xy * sinf(anguloParalelo);

                vertices.push_back(x);
                vertices.push_back(y);
                vertices.push_back(z);

                nx = x * lengthInv;
                ny = y * lengthInv;
                nz = z * lengthInv;
                normais.push_back(nx);
                normais.push_back(ny);
                normais.push_back(nz);

                texCoords.push_back(u);
                texCoords.push_back(v);
            }
        }

        int k1, k2;
        for(int i = 0; i < meridianos; i++){
            k1 = i * (paralelos + 1);
            k2 = k1 + paralelos + 1;

            for(int j = 0; j < paralelos; j++, k1++, k2++){
                if(i != 0){
                    indices.push_back(k1);
                    indices.push_back(k2);
                    indices.push_back(k1 + 1);
                }
                if(i != (meridianos-1)){
                    indices.push_back(k1 + 1);
                    indices.push_back(k2);
                    indices.push_back(k2 + 1);
                }
            }
        }
    }

    // recalcular as normais pra luz reagir as montanhas 0_0
    void recalcularNormais(int paralelos, int meridianos){
        fill(normais.begin(), normais.end(), 0.0f);

        for(size_t i = 0; i < indices.size(); i += 3){
            int i0 = indices[i];
            int i1 = indices[i + 1];
            int i2 = indices[i + 2];

            float e1x = vertices[i1 * 3 + 0] - vertices[i0 * 3 + 0];
            float e1y = vertices[i1 * 3 + 1] - vertices[i0 * 3 + 1];
            float e1z = vertices[i1 * 3 + 2] - vertices[i0 * 3 + 2];

            float e2x = vertices[i2 * 3 + 0] - vertices[i0 * 3 + 0];
            float e2y = vertices[i2 * 3 + 1] - vertices[i0 * 3 + 1];
            float e2z = vertices[i2 * 3 + 2] - vertices[i0 * 3 + 2];

            // produto vetorial e1 x e2
            float nx = e1y * e2z - e1z * e2y;
            float ny = e1z * e2x - e1x * e2z;
            float nz = e1x * e2y - e1y * e2x;

            normais[i0 * 3 + 0] += nx; normais[i0 * 3 + 1] += ny; normais[i0 * 3 + 2] += nz;
            normais[i1 * 3 + 0] += nx; normais[i1 * 3 + 1] += ny; normais[i1 * 3 + 2] += nz;
            normais[i2 * 3 + 0] += nx; normais[i2 * 3 + 1] += ny; normais[i2 * 3 + 2] += nz;
        }

        // costura a emenda entre o inicio e o fim do paralelo pra nao ficar linha escura
        int stride = paralelos + 1;
        for(int i = 0; i <= meridianos; i++){
            int a = i * stride;
            int b = i * stride + paralelos;
            for(int c = 0; c < 3; c++){
                float soma = normais[a * 3 + c] + normais[b * 3 + c];
                normais[a * 3 + c] = normais[b * 3 + c] = soma;
            }
        }

        // normalizar cada vetor normal 
        for(size_t i = 0; i < normais.size(); i += 3){
            float len = sqrtf(normais[i] * normais[i] + normais[i + 1] * normais[i + 1] + normais[i + 2] * normais[i + 2]);
            if(len > 1e-6f){
                normais[i]     /= len;
                normais[i + 1] /= len;
                normais[i + 2] /= len;
            }
        }
    }
};