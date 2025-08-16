#include <GL/glut.h>
#include <cmath>

float car1Position = 0.0f;      // 1st car position
float car2Position = 500.0f;    // 2nd car position
float windmillAngle = 0.0f;     // Windmill rotation
bool isCarPaused = false;       // Toggle car pause
bool isWindmillPaused = false;  // Toggle windmill pause
bool isDaytime = true;          // Day or night toggle
bool isLampOn = false;          // Lamp post on/off toggle

// Initialize the scene
void init() {
    glClearColor(0.5f, 0.8f, 1.0f, 1.0f); // Sky color
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, 1000.0, 0.0, 700.0, -1.0, 1.0);
}

// Draw the sun
void drawSun() {
    if (isDaytime) {
        glColor3f(1.0f, 1.0f, 0.0f); // Yellow
        float x = 900.0f, y = 600.0f, radius = 50.0f;
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for (int i = 0; i <= 360; i++) {
            float theta = i * 3.14159f / 180.0f;
            glVertex2f(x + radius * cos(theta), y + radius * sin(theta));
        }
        glEnd();
    }
}

// Draw the hills
void drawHills() {
    glColor3f(0.2f, 0.8f, 0.2f); // Green
    glBegin(GL_TRIANGLES);
    glVertex2f(100, 200);
    glVertex2f(400, 500);
    glVertex2f(700, 200);

    glVertex2f(600, 200);
    glVertex2f(900, 500);
    glVertex2f(1200, 200);
    glEnd();
}

// Draw the grass
void drawGrass() {
    glColor3f(0.0f, 0.6f, 0.0f); // Deep green
    glBegin(GL_POLYGON);
    glVertex2f(0, 0);
    glVertex2f(1000, 0);
    glVertex2f(1000, 200);
    glVertex2f(0, 200);
    glEnd();
}

// Draw the road
void drawRoad() {
    glColor3f(0.2f, 0.2f, 0.2f); // Grey
    glBegin(GL_POLYGON);
    glVertex2f(0, 50);
    glVertex2f(1000, 50);
    glVertex2f(1000, 150);
    glVertex2f(0, 150);
    glEnd();

    // Central line
    glColor3f(1.0f, 1.0f, 1.0f); // White
    glLineWidth(5);
    glBegin(GL_LINES);
    for (float x = 0; x < 1000; x += 40) {
        glVertex2f(x, 100);
        glVertex2f(x + 20, 100);
    }
    glEnd();
}

// Draw a house
void drawHouse(float x, float y, bool isFirstHouse) {
    // Base
    glColor3f(isFirstHouse ? 0.7f : 0.3f, isFirstHouse ? 0.4f : 0.5f, isFirstHouse ? 0.1f : 0.7f);
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + 100, y);
    glVertex2f(x + 100, y + 100);
    glVertex2f(x, y + 100);
    glEnd();

    // Roof
    glColor3f(0.5f, 0.2f, 0.1f); // Dark brown
    glBegin(GL_TRIANGLES);
    glVertex2f(x, y + 100);
    glVertex2f(x + 50, y + 150);
    glVertex2f(x + 100, y + 100);
    glEnd();

    // Windows
    glColor3f(0.0f, 0.0f, 0.0f); // Black windows
    glBegin(GL_POLYGON);
    glVertex2f(x + 20, y + 40);
    glVertex2f(x + 40, y + 40);
    glVertex2f(x + 40, y + 60);
    glVertex2f(x + 20, y + 60);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(x + 60, y + 40);
    glVertex2f(x + 80, y + 40);
    glVertex2f(x + 80, y + 60);
    glVertex2f(x + 60, y + 60);
    glEnd();

    // Door
    glColor3f(0.6f, 0.3f, 0.1f); // Brown
    glBegin(GL_POLYGON);
    glVertex2f(x + 40, y);
    glVertex2f(x + 60, y);
    glVertex2f(x + 60, y + 40);
    glVertex2f(x + 40, y + 40);
    glEnd();
}

// Draw a tree
void drawTree(float x, float y) {
    // Trunk
    glColor3f(0.4f, 0.2f, 0.0f); // Brown
    glBegin(GL_POLYGON);
    glVertex2f(x - 5, y);
    glVertex2f(x + 5, y);
    glVertex2f(x + 5, y + 50);
    glVertex2f(x - 5, y + 50);
    glEnd();

    // Leaves
    glColor3f(0.0f, 0.5f, 0.0f); // Green
    glBegin(GL_TRIANGLES);
    glVertex2f(x - 25, y + 50);
    glVertex2f(x, y + 100);
    glVertex2f(x + 25, y + 50);
    glEnd();
}

// Draw the windmill
void drawWindmill(float x, float y) {
    // Stand
    glColor3f(0.4f, 0.2f, 0.0f); // Brown
    glBegin(GL_POLYGON);
    glVertex2f(x - 5, y);
    glVertex2f(x + 5, y);
    glVertex2f(x + 5, y + 150);
    glVertex2f(x - 5, y + 150);
    glEnd();

    // Blades
    glPushMatrix();
    glTranslatef(x, y + 150, 0);
    glRotatef(windmillAngle, 0, 0, 1);
    glColor3f(0.8f, 0.8f, 0.8f); // Grey
    for (int i = 0; i < 4; i++) {
        glBegin(GL_TRIANGLES);
        glVertex2f(0, 0);
        glVertex2f(40, 10);
        glVertex2f(40, -10);
        glEnd();
        glRotatef(90, 0, 0, 1);
    }
    glPopMatrix();
}

// Draw a car
void drawCar(float x, float y, bool isRedCar) {
    glColor3f(isRedCar ? 1.0f : 0.0f, 0.0f, isRedCar ? 0.0f : 1.0f); // Car body

    // Body
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    glVertex2f(x + 100, y);
    glVertex2f(x + 100, y + 30);
    glVertex2f(x, y + 30);
    glEnd();

    // Roof
    glColor3f(0.0f, 0.0f, 0.0f); // Black
    glBegin(GL_POLYGON);
    glVertex2f(x + 20, y + 30);
    glVertex2f(x + 80, y + 30);
    glVertex2f(x + 70, y + 50);
    glVertex2f(x + 30, y + 50);
    glEnd();

    // Windows
    glColor3f(0.0f, 0.5f, 1.0f); // Blue
    glBegin(GL_POLYGON);
    glVertex2f(x + 25, y + 30);
    glVertex2f(x + 45, y + 30);
    glVertex2f(x + 45, y + 45);
    glVertex2f(x + 25, y + 45);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(x + 55, y + 30);
    glVertex2f(x + 75, y + 30);
    glVertex2f(x + 75, y + 45);
    glVertex2f(x + 55, y + 45);
    glEnd();

    // Wheels
    glColor3f(0.0f, 0.0f, 0.0f); // Black
    float radius = 10.0f;

    // Front wheel
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x + 25, y - 5);
    for (int i = 0; i <= 360; i++) {
        float theta = i * 3.14159f / 180.0f;
        glVertex2f(x + 25 + radius * cos(theta), y - 5 + radius * sin(theta));
    }
    glEnd();

    // Rear wheel
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x + 75, y - 5);
    for (int i = 0; i <= 360; i++) {
        float theta = i * 3.14159f / 180.0f;
        glVertex2f(x + 75 + radius * cos(theta), y - 5 + radius * sin(theta));
    }
    glEnd();
}

// Draw the lamp post
void drawLampPost() {
    // Post
    glColor3f(0.4f, 0.2f, 0.0f); // Brown
    glBegin(GL_POLYGON);
    glVertex2f(50, 150);
    glVertex2f(60, 150);
    glVertex2f(60, 300);
    glVertex2f(50, 300);
    glEnd();

    // Lamp
    if (isLampOn) {
        glColor3f(1.0f, 1.0f, 0.0f); // Yellow (on)
    } else {
        glColor3f(0.5f, 0.5f, 0.5f); // Grey (off)
    }
    glBegin(GL_TRIANGLE_FAN);
    float lampX = 55.0f, lampY = 310.0f, radius = 15.0f;
    glVertex2f(lampX, lampY);
    for (int i = 0; i <= 360; i++) {
        float theta = i * 3.14159f / 180.0f;
        glVertex2f(lampX + radius * cos(theta), lampY + radius * sin(theta));
    }
    glEnd();
}

// Timer function
void timer(int value) {
    if (!isCarPaused) {
        car1Position += 3.0f;
        car2Position += 3.0f;
        if (car1Position > 1000.0f) car1Position = -100.0f;
        if (car2Position > 1000.0f) car2Position = -100.0f;
    }

    if (!isWindmillPaused) {
        windmillAngle += 2.0f;
        if (windmillAngle >= 360.0f) windmillAngle -= 360.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(30, timer, 0);
}

// Keyboard input
void handleKeypress(unsigned char key, int x, int y) {
    if (key == 'p' || key == 'P') {
        isCarPaused = !isCarPaused;
    }
    if (key == 'w' || key == 'W') {
        isWindmillPaused = !isWindmillPaused;
    }
    if (key == 'd' || key == 'D') {
        isDaytime = !isDaytime;
        if (isDaytime) {
            glClearColor(0.5f, 0.8f, 1.0f, 1.0f); // Day sky
        } else {
            glClearColor(0.0f, 0.0f, 0.2f, 1.0f); // Night sky
        }
    }
}

// Mouse input
void handleMouse(int button, int state, int x, int y) {
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        isLampOn = !isLampOn;
    }
}

// Display callback
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawGrass();
    drawRoad();
    drawHills();
    drawSun();

    drawHouse(200, 200, true);   // First house
    drawHouse(500, 200, false); // Second house

    drawTree(150, 200);
    drawTree(600, 200);

    drawWindmill(850, 300);
    drawLampPost();
    drawCar(car1Position, 100, false); // Blue car
    drawCar(car2Position, 160, true);  // Red car

    glFlush();
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1000, 700);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Village Scene with Two Cars, Houses, Windmill, Day and Night Toggle");


    init();
    glutDisplayFunc(display);
    glutTimerFunc(25, timer, 0);
    glutKeyboardFunc(handleKeypress); // keys


    glutMainLoop();
    return 0;
}


