# Ashura · Mark 2

Ashura es el primer diseño publicado de esta serie. El número Mark indica el orden de los robots. Los decimales 2.1 y 2.2 identifican revisiones de la electrónica de Ashura.

![Chasis de Ashura con cubierta y ruedas](images/cad.jpg)

*Render del STEP de Mark 2. La cubierta superior se distingue en rojo.*

> [!WARNING]
> Las placas 2.1 y 2.2 tienen un contacto entre alimentación y tierra. No fabricar ni energizar. [Ver el detalle del conector](Evolucion.md).

1. [Vistas de la PCB, esquemas y falla del conector](Evolucion.md)
2. [Mando, motores y límites del programa](Control.md)
3. [Archivos mecánicos](../mechanical)

## Cómo explorar el modelo

Descomprime [Ashura-STEP.zip](../mechanical/Ashura-STEP.zip) y abre `Mark2_Assembled.STEP` en un visor STEP. El archivo incluye nueve instancias de componentes. Oculta la cubierta para inspeccionar la posición de la batería y los soportes de motor. El nombre de la base corresponde a la revisión 1.1 de la pieza. Esa numeración se maneja aparte de la placa.

![Cubiertas, batería, motores y ruedas de Ashura separados](images/exploded.jpg)

*Despiece de las nueve instancias del STEP. Los desplazamientos y colores permiten distinguir las piezas y no fijan las distancias de montaje.*

Los [STL](../mechanical/stl) son una selección para inspección. El [DXF](../mechanical/Mark2_armor.DXF) contiene el perfil de la armadura. Comprueba la escala y el material antes de preparar un corte.

[Volver al proyecto](../README.md)
