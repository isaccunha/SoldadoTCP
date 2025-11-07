#include "Soldier.cpp"
#include <vart/transform.h>
#include <vector>

using namespace std;

class World{
public:
    World(){
        createSoldier(0);   
        createSoldier(1);
        raiz.MakeIdentity();
    }

    Soldier* createSoldier(int id){
        Soldier soldado(id);
        soldados.push_back(soldado);
        return &soldados.back();
    }
    
    void draw(){
        for(auto& soldado: soldados){
            soldado.playerRotation.MakeYRotation(soldado.getRotation());
            soldado.playerTranslation.MakeTranslation(soldado.getPosition());
        }
    }

    VART::Transform* getRaiz(){
        for(auto& soldado: soldados){
            raiz.AddChild(*soldado.getTransform());
        }
        return &raiz;
    }

    Soldier* getSoldier(int id){
        return &soldados[id];
    }

    vector<Soldier> getSoldiers(){
        return soldados;
    }
    
private:
    vector<Soldier> soldados;
    VART::Transform raiz;
};