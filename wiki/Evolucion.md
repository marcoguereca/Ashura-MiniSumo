# Del conector de Ashura a la entrada de TITAN

En ambas revisiones de Ashura, una pista de tierra alcanza el pad 1 de `Batery1`, asignado a 11.1 V. Las pistas de alimentación alcanzan el pad 2, asignado a GND. Al conectar la batería, esa geometría podría cerrar un camino de baja resistencia entre sus terminales.

![Detalle de Batery1 con los pads 1 y 2 señalados](images/battery-detail.svg)

*Ampliación del trazado de KiCad 2.2. Los círculos señalan los pads afectados y la numeración corresponde al archivo de placa.*

| Diseño | Resultado de KiCad 10.0.7 | Cambio observado |
| --- | --- | --- |
| [Ashura 2.1](../hardware/rev-2.1/checks.csv) | 5 contactos entre redes, 5 puentes de máscara y 7 conexiones pendientes | El problema se concentra en la entrada de batería. |
| [Ashura 2.2](../hardware/rev-2.2/checks.csv) | Se repiten los tres conteos | El cambio de revisión conserva el problema. |
| [Black Spartan, PCB2](https://github.com/marcoguereca/Black-Spartan-MiniSumo/tree/main/hardware/pcb2) | Sin contactos entre redes, 5 conexiones pendientes y 3 solapes de áreas de montaje | El diseño incorpora fusibles y un componente de protección SMBJ7.5A. |
| [TITAN, Mark8.4_TITAN](https://github.com/marcoguereca/TITAN-MiniSumo/tree/main/hardware/reference-8.4) | Sin contactos entre redes y una conexión de zona GND pendiente | Entrada XT30, fusible 2920L300 de 3 A, dos puntos de prueba y capacitor de 1000 µF. |

La corrección que se observa en los diseños posteriores es específica del trazado de batería. Los cinco avisos señalan encuentros geométricos de las mismas dos redes. No equivalen a cinco fallas independientes del robot real. El fusible agrega protección, pero por sí solo no corrige una pista mal conectada.

## Placa y esquemático · Ashura 2.2

| Cara superior | Cara inferior |
| --- | --- |
| ![Cara superior](images/rev22-top.png) | ![Cara inferior](images/rev22-bottom.png) |

*Vistas de KiCad. Las huellas sin modelo 3D aparecen vacías.*

Compara la asignación de los dos pads de Batery1 en el esquema con la llegada de las pistas en B.Cu. La geometría conserva el problema de 2.1.

![Esquema eléctrico de Ashura 2.2](images/rev22-schematic.png)

[Esquema completo en PDF](images/rev22-schematic.pdf) · [Trazado de cobre en SVG](images/rev22-copper.svg)

![Capas de cobre de Ashura 2.2](images/rev22-copper.svg)

*Vista desde arriba. Rojo para F.Cu, azul para B.Cu y violeta para los pads compartidos. Las capas se superponen.*

<details>
<summary>Comparar con la placa y el esquema de Ashura 2.1</summary>

## Placa y esquemático · Ashura 2.1

| Cara superior | Cara inferior |
| --- | --- |
| ![Cara superior](images/rev21-top.png) | ![Cara inferior](images/rev21-bottom.png) |

*Vistas de KiCad. Las huellas sin modelo 3D aparecen vacías.*

Las dos revisiones muestran los mismos cinco contactos entre las redes de batería y tierra. Se incluyen como registro histórico.

![Esquema eléctrico de Ashura 2.1](images/rev21-schematic.png)

[Esquema completo en PDF](images/rev21-schematic.pdf) · [Trazado de cobre en SVG](images/rev21-copper.svg)

![Capas de cobre de Ashura 2.1](images/rev21-copper.svg)

*Vista desde arriba. Rojo para F.Cu, azul para B.Cu y violeta para los pads compartidos. Las capas se superponen.*

</details>

## Cómo reproducir la revisión

Abre el proyecto de cada revisión en KiCad, recalcula las zonas y ejecuta el DRC con la comparación del esquema activada. Filtra por `shorting_items` y localiza `Batery1` en B.Cu. En el esquema, ejecuta el ERC por separado. Ambas revisiones tienen 11 errores ERC. Examina las entradas de alimentación y los pines sin conectar antes de interpretar esos avisos.

Los CSV conservan los errores, las conexiones pendientes y las diferencias de correspondencia. Los resultados describen los archivos de diseño. No se ensayó una placa física durante esta revisión.

[Índice](Home.md)
