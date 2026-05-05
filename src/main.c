#include "mgl.c"
#include <GLFW/glfw3.h>

#define WINDOW_W 1080
#define WINDOW_H 720

GLFWwindow *window = NULL;

int main()
{
    mglInit();

    MGL_SET_CONTEXT_VERSION(4, 4);
    MGL_SET_WINDOW_RESIZABLE();
    window = mglCreateWindow(WINDOW_W, WINDOW_H, "t1");

    while (!glfwWindowShouldClose(window)) {
        mglBeginDrawing(window);
        mglClearBackground(getColor(0x181818ff), GL_COLOR_BUFFER_BIT);
        mglEndDrawing(window);
    }
}
