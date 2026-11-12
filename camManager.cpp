#include <GL/glu.h>

class Camera {
public:
    Camera(double x, double y, double z, double ax = 0.0, double ay = 0.0, double az = 0.0)
    : x(x), y(y), z(z), alvoX(ax), alvoY(ay), alvoZ(az) {}

    void moverHorizontal(double deslocamento){
        x += deslocamento;
        alvoX += deslocamento;
    }

    void aplicarVisao() const{
        gluLookAt(x, y, z, alvoX, alvoY, alvoZ, 0.0, 1.0, 0.0);
    }

    void setPosicao(double px, double py, double pz){
        x = px, y = py, z = pz;
    }

    void setAlvo(double ax, double ay, double az){
        alvoX = ax, alvoY = ay, alvoZ = az;
    }

private:
    double x, y, z;
    double alvoX, alvoY, alvoZ;
};
