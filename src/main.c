#include "mgl.c"

GLFWwindow *window = NULL;

#define WINDOW_W 1080
#define WINDOW_H 720

int main(void)
{
    mglInit();

    MGL_SET_CONTEXT_VERSION(4, 4);
    MGL_SET_WINDOW_RESIZABLE();

    MGL_ACTIVATE_FREE_FLOAT_FPS_CAM(30.0, 100.0, 0.1);

    window = mglCreateWindow(WINDOW_W, WINDOW_H, "mgl2");

    u32 shader = mglCompileShaderProgram(readEntireFile("../shaders/vert.glsl"), readEntireFile("../shaders/frag.glsl"));

    mglRectangle rect = mglRectangle_init(Vec3f_r(0.0, 0.0, 0.0), 0.2, 0.2, getColor(0xff00ffff));

    while (!glfwWindowShouldClose(window)) {
        mglBeginDrawing(window);
        mglClearBackground(getColor(0x181818ff), GL_COLOR_BUFFER_BIT);

        glUseProgram(shader);
        Mat4f_setUniform(projMat, "proj", shader);
        Mat4f_setUniform(viewMat, "view", shader);
        mglRectangle_draw(rect, shader);
        glUseProgram(0);

        mglEndDrawing(window);
    }

    return 0;
}
