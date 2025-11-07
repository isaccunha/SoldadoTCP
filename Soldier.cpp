#include <vart/point4d.h>
#include <vart/transform.h>
#include <vart/meshobject.h>
#include <list>
#include <cmath>

using namespace std;

const double PI = M_PI;

class Soldier{
public:

    Soldier(int id, VART::Point4D position = VART::Point4D(0,0,0)){
        this->id = id;
        this->position = position;
        this->radians = 0;
        this->speed = 0.02;
        VART::MeshObject::ReadFromOBJ("marine/marine.obj", &soldierModel);  
        initialScale.MakeScale(1.9/2.51,1.9/2.5,1.9/2.51);
        initialRotation.MakeXRotation(-PI/2);
        playerRotation.MakeIdentity();
        playerTranslation.MakeIdentity();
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

    VART::Transform* getTransform(){
        initialScale.AddChild(*soldierModel.front());
        initialScale.AddChild(*soldierModel.back());
        initialRotation.AddChild(initialScale);
        playerRotation.AddChild(initialRotation);
        playerTranslation.AddChild(playerRotation);
        return &playerTranslation;
    }

    VART::Transform initialScale, initialRotation, playerRotation, playerTranslation;

private:
    int id;
    VART::Point4D position;
    double radians;
    double speed;
    list<VART::MeshObject*> soldierModel;
};