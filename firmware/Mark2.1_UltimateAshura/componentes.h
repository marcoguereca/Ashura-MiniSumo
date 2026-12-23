#include <Arduino.h>

class TB6612FNG {
private:
    // Pines de control
    int PWMA;
    int PWMB;
    int AIN1;
    int AIN2;
    int BIN1;
    int BIN2;

        
    // Valores para configuración PWM
    int freq;         // Frecuencia PWM
    int resolution;   // Resolución PWM
    int channelA;     // Canal para motor A
    int channelB;     // Canal para motor B
    
    // Método de inicialización común a ambos constructores
    void inicializar() {
        // Configurar los canales PWM
        ledcSetup(channelA, freq, resolution);
        ledcSetup(channelB, freq, resolution);
        
        // Adjuntar los canales a los pines GPIO
        ledcAttachPin(PWMA, channelA);
        ledcAttachPin(PWMB, channelB);

        // Configurar pines como salida
        pinMode(AIN1, OUTPUT);
        pinMode(AIN2, OUTPUT);
        pinMode(BIN1, OUTPUT);
        pinMode(BIN2, OUTPUT);
        detener(0); // Detener los motores al inicio
    }

public:
    // Constructor con valores predeterminados
    TB6612FNG(int pwma, int ain1, int ain2, int pwmb, int bin1, int bin2) {
        PWMA = pwma;
        PWMB = pwmb;
        AIN1 = ain1;
        AIN2 = ain2;
        BIN1 = bin1;
        BIN2 = bin2;
        
        // Valores predeterminados para PWM
        freq = 2000;         // 2 KHz por defecto
        resolution = 8;      // 8-bit (0-255)
        channelA = 0;        // Canal 0 para motor A
        channelB = 1;        // Canal 1 para motor B
        
        inicializar();
    }
    
    // Constructor con configuración personalizada de PWM
    TB6612FNG(int pwma, int ain1, int ain2, int pwmb, int bin1, int bin2, int pwmFreq, int pwmRes, int chA, int chB) {
        PWMA = pwma;
        PWMB = pwmb;
        AIN1 = ain1;
        AIN2 = ain2;
        BIN1 = bin1;
        BIN2 = bin2;
   
        
        // Valores personalizados para PWM
        freq = pwmFreq;
        resolution = pwmRes;
        channelA = chA;
        channelB = chB;
        
        inicializar();
    }

    // Método para avanzar con velocidad ajustable
    void avanzar(byte velocidadA, byte velocidadB, int t = 0) {
        ledcWrite(channelA, velocidadA);
        ledcWrite(channelB, velocidadB);

        digitalWrite(AIN1, LOW);
        digitalWrite(AIN2, HIGH);
        digitalWrite(BIN1, LOW);
        digitalWrite(BIN2, HIGH);

        if (t > 0) delay(t);
    }

    // Método para retroceder con velocidad ajustable
    void retroceder(byte velocidadA, byte velocidadB, int t = 0) {
        ledcWrite(channelA, velocidadA);
        ledcWrite(channelB, velocidadB);

        digitalWrite(AIN1, HIGH);
        digitalWrite(AIN2, LOW);
        digitalWrite(BIN1, HIGH);
        digitalWrite(BIN2, LOW);

        if (t > 0) delay(t);
    }

    // Método para girar a la derecha con velocidad ajustable
    void derecha(byte velocidadA, byte velocidadB, int t = 0) {
        ledcWrite(channelA, velocidadA);
        ledcWrite(channelB, velocidadB);

        digitalWrite(AIN1, LOW);
        digitalWrite(AIN2, HIGH);
        digitalWrite(BIN1, HIGH);
        digitalWrite(BIN2, LOW);

        if (t > 0) delay(t);
    }

    // Método para girar a la izquierda con velocidad ajustable
    void izquierda(byte velocidadA, byte velocidadB, int t = 0) {
        ledcWrite(channelA, velocidadA);
        ledcWrite(channelB, velocidadB);

        digitalWrite(AIN1, HIGH);
        digitalWrite(AIN2, LOW);
        digitalWrite(BIN1, LOW);
        digitalWrite(BIN2, HIGH);

        if (t > 0) delay(t);
    }

    // Método para detener los motores
    void detener(int t = 0) {
        ledcWrite(channelA, 0);
        ledcWrite(channelB, 0);

        digitalWrite(AIN1, LOW);
        digitalWrite(AIN2, LOW);
        digitalWrite(BIN1, LOW);
        digitalWrite(BIN2, LOW);

        if (t > 0) delay(t);
    }

    // Método para detenerse con energía (frenado activo)
    void frenado(int t = 0) {
        ledcWrite(channelA, 100);
        ledcWrite(channelB, 100);

        digitalWrite(AIN1, HIGH);
        digitalWrite(AIN2, HIGH);
        digitalWrite(BIN1, HIGH);
        digitalWrite(BIN2, HIGH);

        if (t > 0) delay(t);
    }
};