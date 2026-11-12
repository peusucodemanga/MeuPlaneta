#include <GL/glu.h>

class Camera {
public:
    Camera(double x, double y, double z) : x(x), y(y), z(z) {}

    void moverHorizontal(double deslocamento){
        x += deslocamento;
        alvoX += deslocamento;
    }

    void aplicarVisao() const{
        gluLookAt(x, y, z, alvoX, 0.0, 0.0, 0.0, 1.0, 0.0);
    }

private:
    double x, y, z;
    double alvoX = 0.0;
};
