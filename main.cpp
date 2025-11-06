#include <vart/scene.h>
#include <vart/light.h>
#include <vart/box.h>
#include <vart/meshobject.h>
#include <vart/contrib/viewerglutogl.h>
#include <vart/contrib/mousecontrol.h>
#include "Soldier.cpp"

#include <cmath>
#include <iostream>

using namespace std;
const double PI = M_PI;

const unsigned int MAX_KEYS = 10; // max number of keys to keep control
enum Key { UP, DOWN, RIGHT, LEFT };
bool keyPressed[MAX_KEYS];

// Define the keyboard handler
class KeyboardHandler : public VART::ViewerGlutOGL::KbHandler
{
    public:
        KeyboardHandler() {
            for (unsigned int i = 0; i < MAX_KEYS; ++i)
                keyPressed[i] = false;
        }
        virtual void OnKeyDown(int key) {
            switch (key) {
                case VART::KEY_LEFT:
                    keyPressed[LEFT] = true;
                    break;
                case VART::KEY_RIGHT:
                    keyPressed[RIGHT] = true;
                    break;
                case VART::KEY_UP:
                    keyPressed[UP] = true;
                    break;
                case VART::KEY_DOWN:
                    keyPressed[DOWN] = true;
                    break;
            }
        }
        virtual void OnKeyUp(int key) {
            switch (key) {
                case VART::KEY_LEFT:
                    keyPressed[LEFT] = false;
                    break;
                case VART::KEY_RIGHT:
                    keyPressed[RIGHT] = false;
                    break;
                case VART::KEY_UP:
                    keyPressed[UP] = false;
                    break;
                case VART::KEY_DOWN:
                    keyPressed[DOWN] = false;
                    break;
            }
        }
    private:
};

class MyIHClass : public VART::ViewerGlutOGL::IdleHandler
{
    public:
        MyIHClass() : playerRotation(NULL), playerTranslation(NULL), radians(0), speed(0.02) {
        }
        virtual ~MyIHClass() {}
        virtual void OnIdle() {
            bool someKeyIsPressed = false;
            if (keyPressed[UP]) {
                soldado->MoveFoward();
                someKeyIsPressed = true;
            }
            if (keyPressed[DOWN]) {
                soldado->MoveBackward();
                someKeyIsPressed = true;
            }
            if (keyPressed[LEFT]) {
                soldado->RotateLeft();
                someKeyIsPressed = true;
            }
            if (keyPressed[RIGHT]) {
                soldado->RotateRight();
                someKeyIsPressed = true;
            }
            if (someKeyIsPressed)
                viewerPtr->PostRedisplay();
            playerRotation->MakeYRotation(soldado->getRotation());
            playerTranslation->MakeTranslation(soldado->getPosition());
        }
        VART::Transform* playerRotation;
        VART::Transform* playerTranslation;
        Soldier* soldado;
    protected:
    private:
        VART::Point4D playerPosition;
        double radians;
        double speed;
};


// The application itself:
int main(int argc, char* argv[])
{
    VART::ViewerGlutOGL::Init(&argc, argv); // Initialize GLUT
    static VART::Scene scene; // create a scene
    static VART::ViewerGlutOGL viewer; // create a viewer (application window)
    // create a camera (scene observer)
    VART::Camera camera(VART::Point4D(-5,3,5),VART::Point4D::ORIGIN(),VART::Point4D::Y());

    // Soldado
    list<VART::MeshObject*> objects;
    VART::MeshObject::ReadFromOBJ("marine/marine.obj", &objects);  
    VART::Transform initialScale, initialRotation, playerRotation, playerTranslation;

    Soldier soldado1(0);

    // Grafo de cena    
    initialScale.AddChild(*objects.front());
    initialScale.AddChild(*objects.back());
    initialRotation.AddChild(initialScale);
    playerRotation.AddChild(initialRotation);
    playerTranslation.AddChild(playerRotation);

    initialScale.MakeScale(1.9/2.51,1.9/2.5,1.9/2.51);
    initialRotation.MakeXRotation(-PI/2);
    playerRotation.MakeIdentity();
    playerTranslation.MakeIdentity();
    
    // Chão
    VART::Box ground;
    ground.MakeBox(-3,3,-.2,0,-3,3);

    // Construindo cena
    scene.AddObject(&ground);
    scene.AddObject(&playerTranslation);

    // Add lights and cameras to the scene
    scene.AddLight(VART::Light::BRIGHT_AMBIENT());
    scene.AddCamera(&camera);

    // Set up the viewer
    viewer.SetTitle("V-ART Soldado TCP");
    viewer.SetScene(scene); // attach the scene
    KeyboardHandler kbh; // create a keyboard handler
    viewer.SetKbHandler(&kbh); // attach the keyboard handler
    MyIHClass idh;
    idh.playerRotation = &playerRotation;
    idh.playerTranslation = &playerTranslation;
    idh.soldado = &soldado1;
    viewer.SetIdleHandler(&idh);

    // Run application
    scene.DrawLightsOGL(); // Set OpenGL's lights' state
    VART::ViewerGlutOGL::MainLoop(); // Enter main loop (event loop) and never return
    return 0;
}
