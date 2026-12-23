# Control por radio

El [programa de la revisión 2.1](../firmware/Mark2.1_UltimateAshura/Mark2.1_UltimateAshura.ino) recibe un mando mediante Bluepad32. La clase [TB6612FNG](../firmware/Mark2.1_UltimateAshura/componentes.h) configura los canales PWM y traduce velocidades en salidas de motor.

![Del mando a los motores](images/arquitectura.svg)

*Al desconectarse el mando se borra su referencia. La rama de pérdida de enlace carece de una orden explícita de parada.*

[Ver la condición de enlace en el código](../firmware/Mark2.1_UltimateAshura/Mark2.1_UltimateAshura.ino#L59)

| Entrada | Función programada |
| --- | --- |
| Gatillo derecho o izquierdo | Avance o retroceso |
| Ambos gatillos | Frenado |
| Eje horizontal | Diferencia de velocidad o giro sobre el sitio |
| Y y A | Aumento y reducción de la velocidad base |
| RB y LB | Selección de velocidad base de 200 y 140 |

Las señales PWM se asignan a GPIO 5 y 20. El canal A usa 7 y 6 para dirección y el canal B, 9 y 10. En la placa 2.2, STBY llega al GPIO 8. El programa archivado no configura esa señal explícitamente.

Al perder el mando, el callback borra el puntero. El bucle no ordena una parada en esa rama. En el [programa de TITAN 8.5](https://github.com/marcoguereca/TITAN-MiniSumo/tree/main/firmware/Firmware_Mark8.5) aparece una llamada explícita a `motor.detener()` cuando falta el enlace. Queda pendiente medir el comportamiento físico.

El código conserva `ledcSetup` y `ledcAttachPin`. La versión exacta del entorno original y una compilación limpia quedan por documentar.

[Índice](Home.md)
