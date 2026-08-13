#include <GL/glut.h>
#include <cmath>
#include <iostream>

// Define a constant for PI
const float PI = 3.1415926535f;

// Set the dimensions of the window
const int WINDOW_WIDTH = 1200;
const int WINDOW_HEIGHT = 1000;

// Variables to manage time and wave animation
float animationTime = 0.0f;
const float TIME_STEP = 0.015f; // Adjust this to speed up/slow down overall animation

void drawSineWave() {
    // Clear the screen with the background color
    glClear(GL_COLOR_BUFFER_BIT);

    // Reset the coordinate matrix
    glLoadIdentity();


    // Set the drawing color to (YUV)
		float color_Y =	( 36.0f * std::cos(animationTime * 0.557f + 0.045f)) + 219.0f; 
		float color_U =	(127.0f * std::cos(animationTime * 0.666f + 0.893f)) + 128.0f; 
		float color_V =	(127.0f * std::cos(animationTime * 0.493f + 0.276f)) + 128.0f; 

    // Set the drawing color from (YUV) to (RGB)
    glColor3f(
				(color_Y + (1.140f * (color_V-128.0f))) / 256.0f, 
				(color_Y - (0.395f * (color_U-128.0f)) - (0.581f * (color_V-128.0f))) / 256.0f, 
				(color_Y + (2.032f * (color_U-128.0f))) / 256.0f 
			);
//    std::cout << "color_Y" << color_Y << "\n";

    // Calculate a dynamic frequency factor that oscillates over time.
    // std::sin(animationTime) goes from -1 to 1.
    // Adding 2.5 ensures the value stays positive (1.5 to 3.5 total cycles).
    float numCycles_0 = 17.5f + 22.0f * std::sin(animationTime * 4.1f);
    float numCycles_1 = 18.5f + 21.0f * std::sin(animationTime * 6.1f);
    float numCycles_2 = 26.5f + 11.0f * std::sin(animationTime * 5.2f);
    float numCycles_3 = 32.5f + 13.0f * std::sin(animationTime * 3.3f);
    float numCycles_4 = 40.5f + 25.0f * std::sin(animationTime * 4.7f);
    float numCycles_5 = 58.5f + 32.0f * std::sin(animationTime * 5.8f);
    float numCycles_6 = 69.5f + 16.0f * std::sin(animationTime * 6.9f);
    float numCycles_7 = 43.5f + 15.0f * std::sin(animationTime * 8.7f);
    float numCycles_8 = 55.5f + 22.0f * std::sin(animationTime * 2.8f);
    float numCycles_9 = 63.5f + 19.0f * std::sin(animationTime * 7.9f);

    float y_array[WINDOW_WIDTH + WINDOW_WIDTH];
    float noise_array[WINDOW_WIDTH + WINDOW_WIDTH];

    // Loop through the screen width (X-axis)
    for (int x = 0; x < (WINDOW_WIDTH + (WINDOW_WIDTH)); ++x) {
        // Map pixel X coordinate to radians based on the dynamic cycle count
        float currentAngle = (float)x / WINDOW_WIDTH * (5.0f * 2.0f * PI);
        float noiseAngle_0 = (float)x / WINDOW_WIDTH * (numCycles_0 * 2.0f * PI);
        float noiseAngle_1 = (float)x / WINDOW_WIDTH * (numCycles_1 * 2.0f * PI);
        float noiseAngle_2 = (float)x / WINDOW_WIDTH * (numCycles_2 * 2.0f * PI);
        float noiseAngle_3 = (float)x / WINDOW_WIDTH * (numCycles_3 * 2.0f * PI);
        float noiseAngle_4 = (float)x / WINDOW_WIDTH * (numCycles_4 * 2.0f * PI);
        float noiseAngle_5 = (float)x / WINDOW_WIDTH * (numCycles_5 * 2.0f * PI);
        float noiseAngle_6 = (float)x / WINDOW_WIDTH * (numCycles_6 * 2.0f * PI);
        float noiseAngle_7 = (float)x / WINDOW_WIDTH * (numCycles_7 * 2.0f * PI);
        float noiseAngle_8 = (float)x / WINDOW_WIDTH * (numCycles_8 * 2.0f * PI);
        float noiseAngle_9 = (float)x / WINDOW_WIDTH * (numCycles_9 * 2.0f * PI);

        // Calculate dynamic Y position
        float noise_amplitude_0 = 2.0f * std::sin(animationTime * 3.2f);
        float noise_amplitude_1 = 2.0f * std::sin(animationTime * 1.2f);
        float noise_amplitude_2 = 2.0f * std::sin(animationTime * 2.1f);
        float noise_amplitude_3 = 2.0f * std::sin(animationTime * 3.0f);
        float noise_amplitude_4 = 2.0f * std::sin(animationTime * 4.7f);
        float noise_amplitude_5 = 2.0f * std::sin(animationTime * 5.1f);
        float noise_amplitude_6 = 2.0f * std::sin(animationTime * 6.5f);
        float noise_amplitude_7 = 2.0f * std::sin(animationTime * 8.3f);
        float noise_amplitude_8 = 2.0f * std::sin(animationTime * 7.8f);
        float noise_amplitude_9 = 2.0f * std::sin(animationTime * 4.5f);
              y_array[x]     = (WINDOW_HEIGHT / 8) * std::sin(currentAngle);
              noise_array[x] = noise_amplitude_0 * std::sin(noiseAngle_0) +
                               noise_amplitude_1 * std::sin(noiseAngle_1) +
                               noise_amplitude_2 * std::sin(noiseAngle_2) +
                               noise_amplitude_3 * std::sin(noiseAngle_3) +
                               noise_amplitude_4 * std::sin(noiseAngle_4) +
                               noise_amplitude_5 * std::sin(noiseAngle_5) +
                               noise_amplitude_6 * std::sin(noiseAngle_6) +
                               noise_amplitude_7 * std::sin(noiseAngle_7) +
                               noise_amplitude_8 * std::sin(noiseAngle_8) +
                               noise_amplitude_9 * std::sin(noiseAngle_9) ;
    }



    // Use GL_LINE_STRIP to connect consecutive points seamlessly
    glBegin(GL_LINE_STRIP);
    for (int x = 0; x < WINDOW_WIDTH; ++x) {
        float y = (WINDOW_HEIGHT / 4.0f) + (y_array[x] + noise_array[x]);
        // Plot the vertex
        glVertex2f((float)x, y);
    }
    glEnd();

    // Use GL_LINE_STRIP to connect consecutive points seamlessly
    glBegin(GL_LINE_STRIP);
    for (int x = 0; x < WINDOW_WIDTH; ++x) {
        float y = (WINDOW_HEIGHT / 4.0f) - y_array[x] + noise_array[x];
        // Plot the vertex
        glVertex2f((float)x, y);
    }
    glEnd();

    // Use GL_LINE_STRIP to connect consecutive points seamlessly
    glBegin(GL_LINE_STRIP);
    for (int x = 0; x < WINDOW_WIDTH; ++x) {
        float y = (WINDOW_HEIGHT / 2.0f) + y_array[x+60] + noise_array[x];
        // Plot the vertex
        glVertex2f((float)x, y);
    }
    glEnd();

    // Use GL_LINE_STRIP to connect consecutive points seamlessly
    glBegin(GL_LINE_STRIP);
    for (int x = 0; x < WINDOW_WIDTH; ++x) {
        float y = (WINDOW_HEIGHT / 2.0f) - y_array[x+60] + noise_array[x];
        // Plot the vertex
        glVertex2f((float)x, y);
    }
    glEnd();

    // Use GL_LINE_STRIP to connect consecutive points seamlessly
    glBegin(GL_LINE_STRIP);
    for (int x = 0; x < WINDOW_WIDTH; ++x) {
        int x_slow = ((2 * x) / 3) + 100;
        float y = (WINDOW_HEIGHT / 2.666f) - (2.0f * y_array[x_slow]) + noise_array[x];
        // Plot the vertex
        glVertex2f((float)x, y);
    }
    glEnd();

    // Use GL_LINE_STRIP to connect consecutive points seamlessly
    glBegin(GL_LINE_STRIP);
    for (int x = 0; x < WINDOW_WIDTH; ++x) {
        int x_slow = ((2 * x) / 3) + 60;
        float y = (WINDOW_HEIGHT / 2.666f) + (2.0f * y_array[x_slow]) + noise_array[x];
        // Plot the vertex
        glVertex2f((float)x, y);
    }
    glEnd();

    // Use GL_LINE_STRIP to connect consecutive points seamlessly
    glBegin(GL_LINE_STRIP);
    for (int x = 0; x < WINDOW_WIDTH; ++x) {
        int x_slow = ((2 * x) / 3) + 20;
        float y = (WINDOW_HEIGHT / 2.666f) - (2.0f * y_array[x_slow]) + noise_array[x];
        // Plot the vertex
        glVertex2f((float)x, y);
    }
    glEnd();

    glBegin(GL_LINE_STRIP);
    for (int x = 0; x < WINDOW_WIDTH; ++x) {
        glVertex2f(0.0f, (float)WINDOW_HEIGHT/1.600f);
        glVertex2f((float)x, ((float)WINDOW_HEIGHT/1.600f) + (noise_array[x]/4));
    }
    glEnd();

    glBegin(GL_LINE_STRIP);
    for (int x = 0; x < WINDOW_WIDTH; ++x) {
        glVertex2f(0.0f, (float)WINDOW_HEIGHT/2.666f);
        glVertex2f((float)x, ((float)WINDOW_HEIGHT/2.666f) + (noise_array[x]/4));
    }
    glEnd();

    glBegin(GL_LINE_STRIP);
    for (int x = 0; x < WINDOW_WIDTH; ++x) {
        glVertex2f(0.0f, (float)WINDOW_HEIGHT/8.000f);
        glVertex2f((float)x, ((float)WINDOW_HEIGHT/8.000f) + (noise_array[x]/4));
    }
    glEnd();

    // Swap the front and back buffers to display the rendered frame
    glutSwapBuffers();
}

// This function updates logic when OpenGL is idle and requests a redraw
void updateAnimation() {
    // Progress our internal clock tracker
    animationTime += TIME_STEP;

    // Force OpenGL to redraw the screen by calling the drawSineWave function again
    glutPostRedisplay();
}

void init() {
    // Set background clearing color to black
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    // Set up a 2D orthographic view matching pixel coordinates
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, WINDOW_WIDTH, 0.0, WINDOW_HEIGHT);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    // Initialize GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    
    // Create the window
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Animated OpenGL Sine Wave");

    // Initialize custom OpenGL settings
    init();

    // Register callback function for drawing
    glutDisplayFunc(drawSineWave);

    // Register the custom update loop callback for animation
    glutIdleFunc(updateAnimation);

    // Enter the main rendering event loop
    glutMainLoop();
    
    return 0;
}

