/* Marco Antonio Guereca Soto
Robot Sumo Mark 2 "Ashura"

Este código es para el robot Sumo de radio control del Equipo de Robotica de 
la Anahuac Queretaro, adaptado para utilizar BluePad32 para la comunicación con el mando */

//Librerías
#include "componentes.h"  // Archivo con la clase TB6612FNG

#include <Bluepad32.h>

// Pines del TB6612FNG //Esp32c3 supermini//Xiao Esp32C3
#define PWMA 5//5 //2
#define AIN1 7//6 //3
#define AIN2 6//7//4
#define PWMB 20//20 //21
#define BIN1 9//10 //7
#define BIN2 10//9  //6


// Inicializar puente H
TB6612FNG motor(PWMA, AIN1, AIN2, PWMB, BIN1, BIN2);

// Variable para el control
GamepadPtr myGamepad = nullptr;
int velocidadBase = 140;  // Velocidad inicial
int velocidadMax = 160;   // Máxima velocidad permitida
int velocidadMin = 50;    // Mínima velocidad permitida
int velocidadX=200;
// Macros para los botones
#define BOTON_A (1 << 0)  // Disminuir velocidad
#define BOTON_Y (1 << 3)  // Aumentar velocidad
#define TRIGGER_L_DIGITAL (1 << 10)  // Retroceder (L2)
#define TRIGGER_R_DIGITAL (1 << 11)  // Avanzar (R2)
#define RB (1 << 5)  // Disminuir velocidad
#define LB (1 << 4)  // Aumentar velocidad

// Callback cuando un control se conecta
void onGamepadConnected(GamepadPtr gp) {
    Serial.println("Control conectado.");
    myGamepad = gp;
}

// Callback cuando un control se desconecta
void onGamepadDisconnected(GamepadPtr gp) {
    Serial.println("Control desconectado.");
    myGamepad = nullptr;
}

void setup() {
    Serial.begin(9600);
    Serial.println("Iniciando Bluepad32...");
    
    // Inicializar Bluepad32
    BP32.setup(&onGamepadConnected, &onGamepadDisconnected);
    BP32.forgetBluetoothKeys();
}

void loop() {
    BP32.update();  // Leer el estado del control

    if (myGamepad && myGamepad->isConnected()) {
        int ejeX = myGamepad->axisX();  // Joystick izquierdo (eje X) para giro
        uint16_t botones = myGamepad->buttons(); // Leer botones presionados
        
        // Leer valores de los gatillos (pueden ser analógicos en algunos controles)
        int triggerL = myGamepad->brake();    // L2 (valor analógico si está disponible)
        int triggerR = myGamepad->throttle(); // R2 (valor analógico si está disponible)
        
        bool triggerLPressed = botones & TRIGGER_L_DIGITAL || triggerL > 50;
        bool triggerRPressed = botones & TRIGGER_R_DIGITAL || triggerR > 50;

        // Ajustar velocidad con el botón "Y" (aumentar)
        if (botones & RB) {
            velocidadBase =200;
        } 
        if (botones & LB) {
            velocidadBase =140;
        }

        // Ajustar velocidad con el botón "Y" (aumentar)
        if (botones & BOTON_Y) {
            velocidadBase += 20;
            if (velocidadBase > velocidadMax) velocidadBase = velocidadMax;
            Serial.print("Velocidad aumentada: ");
            Serial.println(velocidadBase);
            delay(200);
        }

        // Disminuir velocidad con el botón "A"
        if (botones & BOTON_A) {
            velocidadBase -= 20;
            if (velocidadBase < velocidadMin) velocidadBase = velocidadMin;
            Serial.print("Velocidad disminuida: ");
            Serial.println(velocidadBase);
            delay(200);
        }

        // Freno cuando ambos gatillos están presionados
        if (triggerLPressed && triggerRPressed) {
            Serial.println("Frenado Activo");
            motor.frenado(500);  // Freno durante 500ms
        }
         // Movimiento hacia adelante con RT
        else if (triggerRPressed) {
            int velocidadIzquierda = velocidadBase;
            int velocidadDerecha = velocidadBase;
            
            // Usar valor analógico del gatillo si está disponible
            if (triggerR > 0 && triggerR <= 255) {
                velocidadIzquierda = map(triggerR, 0, 255, velocidadMin, velocidadBase);
                velocidadDerecha = map(triggerR, 0, 255, velocidadMin, velocidadBase);
            }
            
            // Aplicar giro basado en joystick mientras avanza
            if (ejeX < -50) {  // Giro a la izquierda
                velocidadIzquierda = map(ejeX, -50, -512, velocidadIzquierda, velocidadMin);
            } else if (ejeX > 50) {  // Giro a la derecha
                velocidadDerecha = map(ejeX, 50, 512, velocidadDerecha, velocidadMin);
            }
            
            Serial.println("Avanzando con giro");
            motor.avanzar(velocidadIzquierda, velocidadDerecha);
        }
        // Movimiento hacia atrás con LT
        else if (triggerLPressed) {
            int velocidadIzquierda = velocidadBase;
            int velocidadDerecha = velocidadBase;
            
            // Usar valor analógico del gatillo si está disponible
            if (triggerL > 0 && triggerL <= 255) {
                velocidadIzquierda = map(triggerL, 0, 255, velocidadMin, velocidadBase);
                velocidadDerecha = map(triggerL, 0, 255, velocidadMin, velocidadBase);
            }
            
            // Aplicar giro basado en joystick mientras retrocede
            if (ejeX < -50) {  // Giro a la izquierda
                velocidadIzquierda = map(ejeX, -50, -512, velocidadIzquierda, velocidadMin);
            } else if (ejeX > 50) {  // Giro a la derecha
                velocidadDerecha = map(ejeX, 50, 512, velocidadDerecha, velocidadMin);
            }
            
            Serial.println("Retrocediendo con giro");
            motor.retroceder(velocidadIzquierda, velocidadDerecha);
        }
        // Solo giro con joystick (sin avanzar/retroceder)
        else if (abs(ejeX) > 50) {
            int velocidadGiro = map(abs(ejeX), 50, 512, velocidadMin, velocidadBase);
            
            if (ejeX < -50) {  // Giro a la izquierda
                Serial.println("Girando Izquierda");
                motor.derecha(velocidadGiro, velocidadGiro);
            } else if (ejeX > 50) {  // Giro a la derecha
                Serial.println("Girando Derecha");
                motor.izquierda(velocidadGiro, velocidadGiro);
            }
        }
        // Si no hay entrada, detener motores
        else {
            motor.detener();
        }
    }

    delay(10);  // Pequeña pausa para estabilidad
}