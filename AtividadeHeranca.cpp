#include <iostream>
#include <string>

using namespace std;

class AtivoCampo {  
private:  /* Nesse caso, os atributos tag e bloqueado da classe AtivoCampo são privados, pois eles não precisam ser acessados 
diretamente pela main ou outras classes. Assim, evita-se que os atributos sejam modificados de forma indesejada, garatindo o bom funcionamento do código */
   
    string tag; 
    bool bloqueado;

protected: /* O atributo area é protegido, pois esse será utilizado em uma classe filha da classe AtivoCampo */
    string area;


    void redefinirArea(string novaArea) {
        area = novaArea;
    }

public: /* Os métodos dessa classe são públicos, pois eles precisam ser acessados pela main ou por outras classes para 
            realizarem diversas operações*/
   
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

/* Igualmente a classe AtivoCampo, a classe sensorNivel possui atributos privados, pois eles não precisam ser acessado externamente e 
os métodos são públicos, visto que eles precisam ser utilizados em outras classes ou na main */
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
// Semelhante aos dois últimos comentários, nessa classe também ocorre a mesma situação, onde os atributos são privados e os métodos públicos. //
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


