# Malduino — Lancia Vertical Logo 

Sketch en C++ desarrollado para **Arduino Pro Micro / Malduino** (basado en ATmega32U4) que automatiza la apertura de **Microsoft Paint** en Windows 11 y dibuja en tiempo real el logotipo vertical de **Lancia** en azul  y plateado  mediante emulación HID de teclado y ratón (`Keyboard.h` y `Mouse.h`).

## Descripción del proyecto

El programa ejecuta una secuencia controlada de emulación HID para:
1. Abrir y maximizar **MS Paint** de forma limpia.
2. Registrar y seleccionar los colores exactos **`#003399`** (azul) y **`#D0D5DB`** (plateado) desde el editor de colores y la fila personalizada.
3. Trazar y rellenar el escudo vertical, el aro central, la barra con la tipografía manual de **LANCIA** y las figuras geométricas rotadas.

## Componentes clave del código

- **`releaseEverything()` y `stopProgram()`:** Liberan teclas modificadoras y botones del ratón para evitar estados atascados o aperturas accidentales de diálogos como *Guardar como*.
- **`homeMouse()` y `moveTo()`:** Calibran el origen del cursor y realizan desplazamientos lineales interpolados paso a paso.
- **`insideCanvas()`:** Valida coordenadas dentro de los límites seguros del lienzo (`CANVAS_LEFT`, `CANVAS_RIGHT`, `CANVAS_TOP`, `CANVAS_BOTTOM`).
- **`drawRotatedRect()`:** Calcula vertices rotados en 2D mediante funciones trigonométricas (`cos` y `sin`) y rellena el área mediante barridos de líneas paralelas.
- **`initializeColors()`, `selectBlue()` y `selectSilver()`:** Configuran los valores hexadecimales una sola vez y alternan entre muestras personalizadas evitando reconfiguraciones innecesarias.
- **`COLOR_TEST_ONLY`:** Permite probar la selección y el relleno de ambos colores antes de ejecutar el logotipo completo.

## Requisitos y calibración

- **Hardware:** Arduino Pro Micro / Leonardo u otra placa HID compatible con `Keyboard.h` y `Mouse.h`.
- **Software:** Arduino IDE.
- **Entorno de prueba:** Windows 11 con resolución y escala de pantalla coincidente con las coordenadas configuradas (por defecto `1920x1080` al 100 % de escala) y **aceleración del puntero desactivada**.

## Uso responsable

Este código está diseñado con fines académicos y de automatización/demostración HID en entornos controlados. Desconecta el dispositivo si necesitas interrumpir la secuencia en ejecución.
