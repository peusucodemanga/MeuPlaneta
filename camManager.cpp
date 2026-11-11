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