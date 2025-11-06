#include "Soldado.cpp"
#include <vector>

class World{
    World(){
        createSoldier(0);   
    }

    Soldado createSoldier(int id){
        Soldado soldado = new Soldado(id);
        soldados.push_back(soldado);
        return soldado;
    }
    
    void draw(){
        VART::Transform raiz;
        for(auto& soldado: soldados){
            VART::Transform initialScale, initialRotation, playerRotation, playerTranslation;
            initialScale.AddChild(modelo);
            initialRotation.AddChild(initialScale);
            playerRotation.AddChild(initialRotation);
            playerTranslation.AddChild(playerRotation);
            raiz.AddChild(playerTranslation);
            initialScale.MakeScale(1.9/2.51,1.9/2.5,1.9/2.51);
            initialRotation.MakeXRotation(-PI/2);
            playerRotation.MakeYRotation(soldado.getRotation());
            playerTranslation.MakeTranslation(soldado.getPosition());
        }
    }


    vector<Soldado> getSoldados(){
        return soldados;
    }
    
private:
    vector<Soldado> soldados;
}