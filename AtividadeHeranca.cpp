#include <iostream>
#include <string>

using namespace std;

class AtivoCampo {
private:
    string tag;
    bool bloqueado;

protected:
    string area;


    void redefinirArea(string novaArea) {
        area = novaArea;
    }

public:
    AtivoCampo(string novaTag, string novaArea)
        : tag(novaTag), bloqueado(false), area(novaArea) {}


    string getTag() const {
        return tag;
    }


    bool estaBloqueado() const {
        return bloqueado;
    }


    void bloquear() {
        bloqueado = true;
    }


    void liberar() {
        bloqueado = false;
    }
};


class SensorNivel : public AtivoCampo {
private:
    double nivelAtual;
    double limiteAlto;

public:
    explicit SensorNivel(string novaTag, string novaArea)
        : AtivoCampo(novaTag, novaArea), nivelAtual(0.0), limiteAlto(100.0) {}
     
     SensorNivel(string novaTag, string novaArea, double novoNivelAtual, double novoLimiteAlto)
        : AtivoCampo(novaTag, novaArea), nivelAtual(novoNivelAtual), limiteAlto(novoLimiteAlto) {}
   
    void atualizarNivel(double novoNivelAtual){
       
        
        if(estaBloqueado()){
            return;
        }
        
        if(novoNivelAtual < 0){
            nivelAtual = 0;
            return;
        }

        if(novoNivelAtual > limiteAlto){
            nivelAtual = limiteAlto;
            return;
        }
       
    
        nivelAtual = novoNivelAtual;
    
    }

    void exibirResumo() const {
        cout << "[SensorNivel] " << getTag()
             << " | area: " << area
             << " | nivel atual: " << nivelAtual
             << " | limite alto: " << limiteAlto
             << "\n";
    }
   
    friend void inspecaoTecnica(const SensorNivel& sensor){
        cout << "[InspecaoTecnica] " << sensor.getTag()
             << " | nivel atual: " << sensor.nivelAtual
             << " | limite alto: " << sensor.limiteAlto;
    }
};

class BombaDosadora : public AtivoCampo {
private:
    double vazaoPercentual;


public:
    explicit BombaDosadora(string novaTag, string novaArea)
        : AtivoCampo(novaTag, novaArea), vazaoPercentual(0.0) {}
     
     BombaDosadora(string novaTag, string novaArea, double novaVazaoPercentual)
        : AtivoCampo(novaTag, novaArea), vazaoPercentual(novaVazaoPercentual) {}

    void ajustarVazao(double novaVazaoPercentual){
       
        if(estaBloqueado()){
            return;
        }

        if(novaVazaoPercentual < 0){
            vazaoPercentual = 0;
            return;
        }
        
        if(novaVazaoPercentual > 100){
            vazaoPercentual = 100;
            return;
        }
        
        vazaoPercentual = novaVazaoPercentual;
    }

        void exibirResumo() const {
            cout << "[BombaDosadora] " << getTag()
                << " | area: " << area
                << " | vazao percentual: " << vazaoPercentual;
        }

        void moverParaArea(string novaArea){
            if(estaBloqueado()){
                return;
            }
            redefinirArea(novaArea);
        }
};

int main() {
   
   SensorNivel sensor1("SN-001", "Tanque A");
   BombaDosadora bomba1("BD-001", "Linha de Dosagem");
     
        sensor1.atualizarNivel(50);
        bomba1.ajustarVazao(75);
        
        sensor1.exibirResumo();
        bomba1.exibirResumo();
        
       inspecaoTecnica(sensor1);
   
    return 0;
}


