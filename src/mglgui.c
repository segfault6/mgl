#ifndef MGLGUI_C_
#define MGLGUI_C_

#include "mgl.c"

global char *buttonVertShader =
"layout (location = 0) in vec3 InPos;\n"
"layout (location = 1) in vec4 InColor;\n"
"layout (location = 2) in vec2 InTexCoords;\n"
"\n"
"uniform mat4 model;\n"
"uniform mat4 proj;\n"
"uniform mat4 view;\n"
"\n"
"out vec4 color;\n"
"out vec2 uvMap;\n"
"\n"
"void main()\n"
"{\n"
"    gl_Position = model * vec4(InPos, 1.0);\n"
"    color = InColor;\n"
"    uvMap = InTexCoords;\n"
"}\n"
;

char *buttonFragShader = 
"#version 440 core\n"
"\n"
"in vec4 color;\n"
"in vec2 uvMap;\n"
"uniform sampler2D mTex;\n"
"\n"
"out vec4 fragColor;\n"
"\n"
"void main()\n"
"{\n"
"    fragColor = color * texture(mTex, uvMap);\n"
"}\n"
;

global char *buttonPressedVertShader = 
"layout (location = 0) in vec3 InPos;\n"
"layout (location = 1) in vec4 InColor;\n"
"layout (location = 2) in vec2 InTexCoords;\n"
"\n"
"uniform mat4 model;\n"
"uniform mat4 proj;\n"
"uniform mat4 view;\n"
"\n"
"out vec4 color;\n"
"\n"
"void main()\n"
"{\n"
"    gl_Position = model * vec4(InPos, 1.0);\n"
"    color = InColor;\n"
"}\n"
;

global char *buttonPressedFragShader =
"#version 440 core\n"
"\n"
"in vec4 color;\n"
"out vec4 fragColor;\n"
"\n"
"void main()\n"
"{\n"
"    fragColor = vec4(color.x, color.y, color.z + 0.5, color.w);\n"
"}\n"
;

typedef enum {
    MGL_GUI_BUTTON,
    MGL_GUI_OTHER,
} mglGuiElements;

typedef struct node {
    struct node *next;
    void *guiElement;
} Node;

global u32 GUI_BUTTON_SHADER = 0;
global u32 GUI_BUTTON_HOVER_SHADER = 0;
global u32 GUI_BUTTON_PRESSED_SHADER = 0;

#define MGL_GUI_INIT() GUI_BUTTON_SHADER = mglCompileShaderProgram("buttonVertShader", "buttonFragShader"), GUI_BUTTON_PRESSED_SHADER = mglCompileShaderProgram("buttonPressedVertShader", "buttonPressedFragShader"), GUI_BUTTON_HOVER_SHADER = GUI_BUTTON_SHADER

typedef struct {
    mglRectangle rect;
    mglTexture2D icon;
    u32 shader;
} mglButton;

void mglButton_draw(mglButton button)
{
    glUseProgram(GUI_BUTTON_SHADER);
    glBindTexture(GL_TEXTURE_2D, button.icon.id);
    mglRectangle_draw(button.rect, GUI_BUTTON_SHADER);
    glBindTexture(GL_TEXTURE_2D, 0);
    glUseProgram(0);
}

MGL_bool isButtonPressed(mglButton button)
{
}

#endif//MGLGUI_C_
