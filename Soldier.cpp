#include <vart/point4d.h>
#include <cmath>

class Soldier{
public:

    Soldier(int id, VART::Point4D position = VART::Point4D(0,0,0)){
        this->id = id;
        this->position = position;
        this->radians = 0;
        this->speed = 0.02;
    }
    
    void MoveFoward(){
        position = position + VART::Point4D(sin(radians)*speed,0,cos(radians)*speed);
    }

    void MoveBackward(){
        position = position + VART::Point4D(-sin(radians)*speed,0,-cos(radians)*speed);
    }
    
    void RotateLeft(){
        radians+=speed;
    }

    void RotateRight(){
        radians-=speed;
    }

    int getId(){
        return id;
    }

    VART::Point4D getPosition(){
        return position;
    }

    double getRotation(){
        return radians;
    }

private:
    int id;
    VART::Point4D position;
    double radians;
    double speed;
};