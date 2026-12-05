#include <Keyboard.h>
#include <Mouse.h>
#include <math.h>

const bool OPEN_PAINT = true;
const bool COLOR_TEST_ONLY = false;

// Centro del logotipo
const int CENTER_X = 960;
const int CENTER_Y = 540;

// Limites seguros del lienzo
const int CANVAS_LEFT   = 420;
const int CANVAS_RIGHT  = 1500;
const int CANVAS_TOP    = 280;
const int CANVAS_BOTTOM = 880;

// COLORES EXACTOS

const char BLUE_HEX[]   = "003399";
const char SILVER_HEX[] = "D0D5DB";

// Fila personalizada: azul primero, plateado segundo.
const int CUSTOM_BLUE_X = 792;
const int CUSTOM_SILVER_X = 816;
const int CUSTOM_COLOR_Y = 132;

// -1: desconocido, 0: azul, 1: plateado.
int activeColor = -1;

// HERRAMIENTAS DE PAINT

// Lapiz
const int PENCIL_X = 262;
const int PENCIL_Y = 87;

// Bote de pintura
const int FILL_X = 302;
const int FILL_Y = 87;

// Editor de colores
const int EDIT_COLOR_X = 1048;
const int EDIT_COLOR_Y = 108;

// Campo hexadecimal
const int HEX_X = 1078;
const int HEX_Y = 301;

// Boton OK
const int OK_X = 805;
const int OK_Y = 823;

const int MOVE_STEP = 8;
const int MOVE_DELAY = 6;

const int COLOR_OPEN_DELAY = 1500;
const int COLOR_CLOSE_DELAY = 1000;

const int LETTER_THICKNESS = 4;

int curX = 0;
int curY = 0;

void releaseEverything() {

  Keyboard.releaseAll();

  Mouse.release(MOUSE_LEFT);
  Mouse.release(MOUSE_RIGHT);
  Mouse.release(MOUSE_MIDDLE);

  delay(30);
}

// DETENCION DEL PROGRAMA

void stopProgram() {

  releaseEverything();

  Mouse.end();
  Keyboard.end();

  while (true) {
    delay(1000);
  }
}

// CALIBRAR CURSOR

void homeMouse() {

  releaseEverything();

  for (int i = 0; i < 40; i++) {

    Mouse.move(-100, -100, 0);

    delay(6);
  }

  curX = 0;
  curY = 0;

  delay(150);
}

// VALIDACION DEL LIENZO

bool insideCanvas(int x, int y) {

  return x >= CANVAS_LEFT &&
         x <= CANVAS_RIGHT &&
         y >= CANVAS_TOP &&
         y <= CANVAS_BOTTOM;
}

// MOVIMIENTO LINEAL INTERPOLADO

void moveTo(int targetX, int targetY) {

  int startX = curX;
  int startY = curY;

  int dx = targetX - startX;
  int dy = targetY - startY;

  int distance = max(abs(dx), abs(dy));

  if (distance == 0) return;

  int steps = (distance + MOVE_STEP - 1)
              / MOVE_STEP;

  for (int i = 1; i <= steps; i++) {

    float t = (float)i / steps;

    int nextX = round(startX + dx*t);
    int nextY = round(startY + dy*t);

    Mouse.move(
      nextX-curX,
      nextY-curY,
      0
    );

    curX = nextX;
    curY = nextY;

    delay(MOVE_DELAY);
  }
}

// CLIC SEGURO

void clickAt(int x, int y) {

  releaseEverything();

  moveTo(x, y);

  delay(100);

  Mouse.press(MOUSE_LEFT);

  delay(80);

  Mouse.release(MOUSE_LEFT);

  delay(200);
}

// FUNCIONES DE TECLADO

void pressKey(uint8_t key) {

  Keyboard.press(key);

  delay(100);

  Keyboard.releaseAll();

  delay(150);
}

void shortcut(uint8_t modifier, uint8_t key) {

  Keyboard.press(modifier);
  Keyboard.press(key);

  delay(150);

  Keyboard.releaseAll();

  delay(250);
}

// ABRIR Y MAXIMIZAR PAINT

void openPaint() {

  releaseEverything();

  if (OPEN_PAINT) {

    // Windows + R
    shortcut(KEY_LEFT_GUI, 'r');

    delay(1000);

    Keyboard.print("mspaint");

    delay(150);

    pressKey(KEY_RETURN);

    delay(5000);
  }

  // Maximizar sin restaurar una ventana maximizada
  shortcut(KEY_LEFT_GUI, KEY_UP_ARROW);

  delay(2000);

  // Cancelar cualquier seleccion activa
  pressKey(KEY_ESC);

  delay(300);

  // Calibrar una sola vez
  homeMouse();
}

// SELECCION DE HERRAMIENTAS

void selectPencil() {

  clickAt(PENCIL_X, PENCIL_Y);

  delay(200);
}

void selectFill() {

  clickAt(FILL_X, FILL_Y);

  delay(200);
}

// =====================================================
// ESCRIBIR UN CODIGO HEXADECIMAL
// =====================================================

void typeHEX(const char* hex) {

  for (int i = 0; hex[i] != '\0'; i++) {

    Keyboard.write(hex[i]);

    delay(100);
  }
}

// CONFIGURAR COLOR EXACTO

void setColorHEX(const char* hex) {

  releaseEverything();

  // 1. Abrir editor de colores
  clickAt(EDIT_COLOR_X, EDIT_COLOR_Y);

  delay(COLOR_OPEN_DELAY);

  // 2. Seleccionar campo hexadecimal
  clickAt(HEX_X, HEX_Y);

  delay(300);

  // 3. Seleccionar el contenido anterior
  shortcut(KEY_LEFT_CTRL, 'a');

  delay(150);

  // 4. Borrar codigo anterior
  pressKey(KEY_BACKSPACE);

  delay(150);

  // 5. Escribir codigo completo
  typeHEX(hex);

  delay(500);

  // 6. Confirmar seleccion
  clickAt(OK_X, OK_Y);

  delay(COLOR_CLOSE_DELAY);

  releaseEverything();
}

// SELECCIONAR COLORES

// Registrar ambos colores una sola vez, en este orden.
void initializeColors() {
  setColorHEX(BLUE_HEX);
  setColorHEX(SILVER_HEX);
  // Forzar la primera seleccion desde la paleta.
  activeColor = -1;
}

void selectBlue() {
  if (activeColor == 0) return;
  clickAt(CUSTOM_BLUE_X, CUSTOM_COLOR_Y);
  activeColor = 0;
}

void selectSilver() {
  if (activeColor == 1) return;
  clickAt(CUSTOM_SILVER_X, CUSTOM_COLOR_Y);
  activeColor = 1;
}

// DIBUJAR LINEA

void drawLine(int x1, int y1, int x2, int y2) {

  if (!insideCanvas(x1, y1)) return;
  if (!insideCanvas(x2, y2)) return;

  Mouse.release(MOUSE_LEFT);

  moveTo(x1, y1);

  delay(25);

  Mouse.press(MOUSE_LEFT);

  delay(25);

  moveTo(x2, y2);

  delay(25);

  Mouse.release(MOUSE_LEFT);

  delay(35);
}

// DIBUJAR POLIGONO CERRADO

void drawPolygon(int pts[][2], int count) {

  if (count < 3) return;

  for (int i = 0; i < count; i++) {

    if (!insideCanvas(
      pts[i][0],
      pts[i][1]
    )) return;
  }

  Mouse.release(MOUSE_LEFT);

  moveTo(pts[0][0], pts[0][1]);

  delay(50);

  Mouse.press(MOUSE_LEFT);

  delay(30);

  for (int i = 1; i < count; i++) {

    moveTo(
      pts[i][0],
      pts[i][1]
    );
  }

  // Cerrar poligono
  moveTo(pts[0][0], pts[0][1]);

  delay(50);

  Mouse.release(MOUSE_LEFT);

  delay(100);
}

// RELLENAR CON EL COLOR ACTUAL

void fillAtPoint(int x, int y) {

  if (!insideCanvas(x, y)) return;

  releaseEverything();

  selectFill();

  clickAt(x, y);

  delay(700);

  selectPencil();
}

// DIBUJAR CIRCULO

void drawCircle(int cx, int cy, int radius) {

  const int segments = 144;

  if (!insideCanvas(
    cx-radius,
    cy-radius
  )) return;

  if (!insideCanvas(
    cx+radius,
    cy+radius
  )) return;

  Mouse.release(MOUSE_LEFT);

  moveTo(cx+radius, cy);

  delay(50);

  Mouse.press(MOUSE_LEFT);

  delay(30);

  for (int i = 1; i <= segments; i++) {

    float angle = 2.0*PI*i/segments;

    int x = round(cx+radius*cos(angle));
    int y = round(cy+radius*sin(angle));

    moveTo(x, y);
  }

  moveTo(cx+radius, cy);

  delay(50);

  Mouse.release(MOUSE_LEFT);

  delay(100);
}

// ESCUDO VERTICAL

void drawShield(float scale) {

  const int count = 21;

  int base[count][2] = {

    {   0, -210 },
    {  48, -205 },
    {  92, -192 },
    { 132, -172 },
    { 170, -142 },

    { 169,  -80 },
    { 158,  -15 },
    { 136,   55 },
    { 102,  115 },
    {  55,  170 },

    {   0,  215 },

    { -55,  170 },
    {-102,  115 },
    {-136,   55 },
    {-158,  -15 },
    {-169,  -80 },

    {-170, -142 },
    {-132, -172 },
    { -92, -192 },
    { -48, -205 },

    {   0, -210 }
  };

  int pts[count][2];

  for (int i = 0; i < count; i++) {

    pts[i][0] = CENTER_X +
                round(base[i][0]*scale);

    pts[i][1] = CENTER_Y +
                round(base[i][1]*scale);
  }

  drawPolygon(pts, count);
}

// RECTANGULO ROTADO MATEMATICAMENTE

void drawRotatedRect(
  int cx,
  int cy,
  float width,
  float height,
  float angleDeg
) {

  float rad = angleDeg*PI/180.0;

  float c = cos(rad);
  float s = sin(rad);

  float hw = width/2.0;
  float hh = height/2.0;

  float lx[4] = {-hw, hw, hw, -hw};
  float ly[4] = {-hh, -hh, hh, hh};

  int pts[4][2];

  for (int i = 0; i < 4; i++) {

    pts[i][0] = round(
      cx+lx[i]*c-ly[i]*s
    );

    pts[i][1] = round(
      cy+lx[i]*s+ly[i]*c
    );
  }

  drawPolygon(pts, 4);

  // Relleno por trazos paralelos
  for (int i = 0; i <= ceil(height); i++) {

    float offset = min((float)i,height)-hh;

    int x1 = round(cx-hw*c-offset*s);
    int y1 = round(cy-hw*s+offset*c);

    int x2 = round(cx+hw*c-offset*s);
    int y2 = round(cy+hw*s+offset*c);

    drawLine(x1,y1,x2,y2);
  }
}

// PUNTAS TRIANGULARES SOLIDAS

void drawSpike(
  int cx,
  int baseY,
  int tipY,
  int halfWidth
) {

  int height = abs(tipY-baseY);

  if (height == 0) return;

  int direction = tipY > baseY ? 1 : -1;

  for (int i = 0; i <= height; i++) {

    float factor = 1.0-(float)i/height;

    int half = round(halfWidth*factor);

    int y = baseY+i*direction;

    if (half > 0) {

      if (i % 2 == 0) {

        drawLine(
          cx-half,y,
          cx+half,y
        );

      } else {

        drawLine(
          cx+half,y,
          cx-half,y
        );
      }

    } else {

      if (insideCanvas(cx,y)) {

        clickAt(cx,y);
      }
    }
  }
}

// TRAZOS GRUESOS

void stroke(
  int x1,
  int y1,
  int x2,
  int y2,
  int thickness
) {

  float dx = x2-x1;
  float dy = y2-y1;

  float length = sqrt(dx*dx+dy*dy);

  if (length == 0) return;

  float nx = -dy/length;
  float ny = dx/length;

  for (int i = 0; i < thickness; i++) {

    float offset = i-(thickness-1)/2.0;

    int ox = round(nx*offset);
    int oy = round(ny*offset);

    drawLine(
      x1+ox,
      y1+oy,
      x2+ox,
      y2+oy
    );
  }
}

// LETRA L

void drawLetterL(int x,int y,int w,int h) {

  stroke(
    x,y,
    x,y+h,
    LETTER_THICKNESS
  );

  stroke(
    x,y+h,
    x+w,y+h,
    LETTER_THICKNESS
  );
}

// LETRA A

void drawLetterA(int x,int y,int w,int h) {

  int mid = x+w/2;

  stroke(
    x,y+h,
    mid,y,
    LETTER_THICKNESS
  );

  stroke(
    mid,y,
    x+w,y+h,
    LETTER_THICKNESS
  );

  stroke(
    x+w/4,y+h*0.58,
    x+w*0.75,y+h*0.58,
    LETTER_THICKNESS
  );
}

// LETRA N

void drawLetterN(int x,int y,int w,int h) {

  stroke(
    x,y+h,
    x,y,
    LETTER_THICKNESS
  );

  stroke(
    x,y,
    x+w,y+h,
    LETTER_THICKNESS
  );

  stroke(
    x+w,y+h,
    x+w,y,
    LETTER_THICKNESS
  );
}

// LETRA C

void drawLetterC(int x,int y,int w,int h) {

  const int segments = 24;

  float cx = x+w/2.0;
  float cy = y+h/2.0;

  float rx = w/2.0;
  float ry = h/2.0;

  int oldX = 0;
  int oldY = 0;

  for (int i = 0; i <= segments; i++) {

    float a = (45.0+270.0*i/segments)
              *PI/180.0;

    int px = round(cx+rx*cos(a));
    int py = round(cy+ry*sin(a));

    if (i > 0) {

      stroke(
        oldX,oldY,
        px,py,
        LETTER_THICKNESS
      );
    }

    oldX = px;
    oldY = py;
  }
}

// LETRA I

void drawLetterI(int x,int y,int w,int h) {

  stroke(
    x,y,
    x+w,y,
    LETTER_THICKNESS
  );

  stroke(
    x+w/2,y,
    x+w/2,y+h,
    LETTER_THICKNESS
  );

  stroke(
    x,y+h,
    x+w,y+h,
    LETTER_THICKNESS
  );
}

// TEXTO LANCIA DIBUJADO MANUALMENTE

void drawLanciaHandmade() {

  selectSilver();
  selectPencil();

  const int h = 54;
  const int gap = 6;

  const int wL = 19;
  const int wA = 24;
  const int wN = 23;
  const int wC = 23;
  const int wI = 10;

  int totalWidth =
    wL+wA+wN+wC+wI+wA+5*gap;

  int x = CENTER_X-totalWidth/2;
  int y = CENTER_Y-15-h/2;

  drawLetterL(x,y,wL,h);

  x += wL+gap;

  drawLetterA(x,y,wA,h);

  x += wA+gap;

  drawLetterN(x,y,wN,h);

  x += wN+gap;

  drawLetterC(x,y,wC,h);

  x += wC+gap;

  drawLetterI(x,y,wI,h);

  x += wI+gap;

  drawLetterA(x,y,wA,h);
}

// PRUEBA DE COLORES

void testColors() {

  // Primer cuadro plateado
  selectSilver();
  selectPencil();

  int silverBox[4][2] = {
    {800,400},
    {880,400},
    {880,480},
    {800,480}
  };

  drawPolygon(silverBox,4);

  fillAtPoint(840, 440);

  // Segundo cuadro azul
  selectBlue();
  selectPencil();

  int blueBox[4][2] = {
    {1000,400},
    {1080,400},
    {1080,480},
    {1000,480}
  };

  drawPolygon(blueBox,4);

  fillAtPoint(1040, 440);

  releaseEverything();

  moveTo(1650,900);
}

// LOGOTIPO COMPLETO

void drawLanciaLogo() {

  int ringX = CENTER_X;
  int ringY = CENTER_Y-15;

  // 1. ESCUDO EXTERIOR PLATEADO

  selectSilver();
  selectPencil();

  drawShield(1.0);

  fillAtPoint(CENTER_X, CENTER_Y);

  // 2. ESCUDO INTERIOR AZUL

  selectBlue();
  selectPencil();

  drawShield(0.90);

  fillAtPoint(CENTER_X, CENTER_Y);

  
  // 3. CIRCULO EXTERIOR PLATEADO

  selectSilver();
  selectPencil();

  drawCircle(
    ringX,
    ringY,
    124
  );

  fillAtPoint(ringX, ringY);

  // 4. CIRCULO INTERIOR AZUL
  

  selectBlue();
  selectPencil();

  drawCircle(
    ringX,
    ringY,
    110
  );

  fillAtPoint(ringX, ringY);

  // 5. PUNTA SUPERIOR PLATEADA
  

  selectSilver();
  selectPencil();

  drawSpike(
    ringX,
    ringY-115,
    ringY-62,
    10
  );

  // 6. PUNTA INFERIOR PLATEADA
 

  // El color y el lapiz siguen activos.
  drawSpike(
    ringX,
    ringY+115,
    ringY+62,
    10
  );

 
  // 7. TEXTO LANCIA PLATEADO
 

  drawLanciaHandmade();

  // ---------------------------------------------------
  // 8. FINALIZAR
  // ---------------------------------------------------

  releaseEverything();

  moveTo(1650,900);
}

// =====================================================
// SETUP
// =====================================================

void setup() {

  delay(5000);

  Keyboard.begin();
  Mouse.begin();

  releaseEverything();

  openPaint();
  initializeColors();

  if (COLOR_TEST_ONLY) {

    testColors();

  } else {

    drawLanciaLogo();
  }

  releaseEverything();

  Mouse.end();
  Keyboard.end();
}

// =====================================================
// LOOP
// =====================================================

void loop() {

  // Ejecutar solamente una vez.
}
