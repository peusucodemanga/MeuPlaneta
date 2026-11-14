#include <GL/glu.h>

class Camera {
public:
    Camera(double x, double y, double z, double ax = 0.0, double ay = 0.0, double az = 0.0,
        double ux = 0.0, double uy = 1.0, double uz = 0.0) : x(x), y(y), z(z), alvoX(ax), alvoY(ay), alvoZ(az), 
        upX(ux), upY(uy), upZ(uz) {}

    void moverHorizontal(double deslocamento){
        x += deslocamento;
        alvoX += deslocamento;
    }

    void aplicarVisao() const{
        gluLookAt(x, y, z, alvoX, alvoY, alvoZ, upX, upY, upZ);
    }

    void setPosicao(double px, double py, double pz){
        x = px, y = py, z = pz;
    }

    void setAlvo(double ax, double ay, double az){
        alvoX = ax, alvoY = ay, alvoZ = az;
    }

    void setUp(double ux, double uy, double uz){
        upX = ux, upY = uy, upZ = uz;
    }

    void updateCamera(double px, double py, double pz, double ax, double ay, double az, double ux, double uy, double uz){
        setPosicao(px,py,pz);
        setAlvo(ax,ay,az);
        setUp(ux,uy,uz);
    }

private:
    double x, y, z;
    double alvoX, alvoY, alvoZ;
    double upX, upY, upZ;
};
