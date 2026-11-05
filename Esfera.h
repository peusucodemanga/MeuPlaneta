#pragma once
#include <vector>
#include <cmath>
#include <GLFW/glfw3.h>
using namespace std;

#define PI 3.14159265359f

class Esfera{
public:
    vector<float> vertices;
    vector<float> normais;
    vector<int> indices;

    // O construtor recebe o raio e a resolução (linhas horizontais/paralelos e linhas verticais/meridianos) 
    // (padrao com raio 1, 36 paralelos e 18 meridianos)
    Esfera(float raio = 1.0f, int paralelos = 36, int meridianos = 18){
        gerarGeometria(raio, paralelos, meridianos);
    }

    void desenhar(){
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_NORMAL_ARRAY);

        glVertexPointer(3, GL_FLOAT, 0, vertices.data());
        glNormalPointer(GL_FLOAT, 0, normais.data());

        // desenhando a esfera usando os índices gerados
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices.size()), GL_UNSIGNED_INT, indices.data());

        glDisableClientState(GL_VERTEX_ARRAY);
        glDisableClientState(GL_NORMAL_ARRAY);
    }

private:
    void gerarGeometria(float raio, int paralelos, int meridianos){
        // Limpando a memória de arrays anteriores
        vector<float>().swap(vertices);
        vector<float>().swap(normais);
        indices.clear();

        float x, y, z, xy;
        float nx, ny, nz, lengthInv = 1.0f / raio;

        float passoParalelo = 2 * PI / paralelos;
        float passoMeridiano = PI / meridianos;
        float anguloParalelo, anguloMeridiano;

        for(int i = 0; i <= meridianos; i++){
            anguloMeridiano = PI / 2 - i * passoMeridiano;
            xy = raio * cosf(anguloMeridiano);
            z = raio * sinf(anguloMeridiano);

            for(int j = 0; j <= paralelos; j++){
                anguloParalelo = j * passoParalelo;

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
};