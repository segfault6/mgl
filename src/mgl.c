#ifndef MGL_C_
#define MGL_C_

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#define global static

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t  i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef float f32;
typedef double f64;

typedef int MGL_bool;
#define mglFALSE 0
#define mglTRUE  1

// --- lalala start ----

#include <math.h>

#define sqr(x) ((x) * (x))
#define to_radians(x) (x * M_PI/180.0)

#define X_ vec[0]
#define Y_ vec[1]
#define Z_ vec[2]
#define W_ vec[3]

typedef struct {
    float vec[2];
} Vec2f;

typedef struct {
    float vec[3];
} Vec3f;

typedef struct {
    float vec[4];
} Vec4f;

Vec2f Vec2f_r(float x, float y)
{
    return (Vec2f) {
        .X_ = x,
        .Y_ = y,
    };
}

Vec3f Vec3f_r(float x, float y, float z)
{
    return (Vec3f) {
        .X_ = x,
        .Y_ = y,
        .Z_ = z,
    };
}

Vec4f Vec4f_r(float x, float y, float z, float w)
{
    return (Vec4f) {
        .X_ = x,
        .Y_ = y,
        .Z_ = z,
        .W_ = w,
    };
}

// -- vector scaling
#define Vec_scale(vec, scalar) \
    _Generic(vec, \
            Vec2f: Vec2f_r(vec.X_ * scalar, vec.Y_ * scalar), \
            Vec3f: Vec3f_r(vec.X_ * scalar, vec.Y_ * scalar, vec.Z_ * scalar), \
            Vec4f: Vec4f_r(vec.X_ * scalar, vec.Y_ * scalar, vec.Z_ * scalar, vec.W_ * scalar) \
        )

// -- vector scalar addition --

#define Vec_addScalar(vec, scalar) \
    _Generic(vec, \
            Vec2f: Vec2f_r(vec.X_ + scalar, vec.Y_ + scalar), \
            Vec3f: Vec3f_r(vec.X_ + scalar, vec.Y_ + scalar, vec.Z_ + scalar), \
            Vec4f: Vec4f_r(vec.X_ + scalar, vec.Y_ + scalar, vec.Z_ + scalar, vec.W_ + scalar) \
            )


// --- vector addition ---

#define Vec_addition(vec1, vec2) \
    _Generic((vec1), \
            Vec2f: _Generic((vec2), \
                Vec2f: Vec2f_r(vec1.X_ + vec2.X_, vec1.Y_ + vec2.Y_), \
                Vec3f: Vec3f_r(vec1.X_ + vec2.X_, vec1.Y_ + vec2.Y_, vec2.Z_), \
                Vec4f: Vec4f_r(vec1.X_ + vec2.X_, vec1.Y_ + vec2.Y_, vec2.Z_, vec2.W_) \
                ), \
            Vec3f: _Generic((vec2), \
                Vec2f: Vec3f_r(vec1.X_ + vec2.X_, vec1.Y_ + vec2.Y_, vec1.Z_), \
                Vec3f: Vec3f_r(vec1.X_ + vec2.X_, vec1.Y_ + vec2.Y_, vec1.Z_ + vec2.Z_), \
                Vec4f: Vec4f_r(vec1.X_ + vec2.X_, vec1.Y_ + vec2.Y_, vec1.Z_ + vec2.Z_, vec2.W_) \
                ), \
            Vec4f: _Generic((vec2), \
                Vec2f: Vec4f_r(vec1.X_ + vec2.X_, vec1.Y_ + vec2.Y_, vec1.Z_, vec1.W_), \
                Vec3f: Vec4f_r(vec1.X_ + vec2.X_, vec1.Y_ + vec2.Y_, vec1.Z_ + vec2.Z_, vec1.W_), \
                Vec4f: Vec4f_r(vec1.X_ + vec2.X_, vec1.Y_ + vec2.Y_, vec1.Z_ + vec2.Z_, vec1.W_ + vec2.W_) \
                ) \
            )

// -- subtract vector --
#define Vec_subtract(vec1, vec2) \
    _Generic(vec1, \
            Vec2f: Vec2f_r(vec1.X_ - vec2.X_, vec1.Y_ - vec2.Y_), \
            Vec3f: Vec3f_r(vec1.X_ - vec2.X_, vec1.Y_ - vec2.Y_, vec1.Z_ - vec2.Z_), \
            Vec4f: Vec4f_r(vec1.X_ - vec2.X_, vec1.Y_ - vec2.Y_, vec1.Z_ - vec2.Z_, vec1.W_ - vec2.W_) \
            )

// -- dot product --
#define dotProduct(vec1, vec2) \
    _Generic(vec1, \
            Vec2f: (vec1.X_ * vec2.X_) + (vec1.Y_ * vec2.Y_), \
            Vec3f: (vec1.X_ * vec2.X_) + (vec1.Y_ * vec2.Y_) + (vec1.Z_ * vec2.Z_), \
            Vec4f: (vec1.X_ * vec2.X_) + (vec1.Y_ * vec2.Y_) + (vec1.Z_ * vec2.Z_) + (vec1.W_ * vec2.W_) \
            )

// -- cross product

Vec3f Vec3f_crossProduct(Vec3f vec1, Vec3f vec2) {
    Vec3f result = {};
    result.X_ = vec1.Y_ * vec2.Z_ - vec1.Z_ * vec2.Y_;
    result.Y_ = vec1.Z_ * vec2.X_ - vec1.X_ * vec2.Z_;
    result.Z_ = vec1.X_ * vec2.Y_ - vec1.Y_ * vec2.X_;
    return result;
}

#define crossProduct(vec1, vec2) \
    _Generic(vec1, \
            Vec3f: Vec3f_crossProduct \
            )(vec1, vec2)

// -- normalize vector

Vec2f Vec2f_normalize(Vec2f vec) {
    float magnitude = sqrtf(sqr(vec.X_) + sqr(vec.Y_));
    if (magnitude > 0.0f) {
        return (Vec2f) {
            .X_ = vec.X_ / magnitude,
            .Y_ = vec.Y_ / magnitude,
        };
    } else {
        return vec;
    }
}

Vec3f Vec3f_normalize(Vec3f vec) {
    float magnitude = sqrtf(sqr(vec.X_) + sqr(vec.Y_) + sqr(vec.Z_));
    if (magnitude > 0.0f) {
        return (Vec3f) {
            .X_ = vec.X_ / magnitude,
            .Y_ = vec.Y_ / magnitude,
            .Z_ = vec.Z_ / magnitude,
        };
    } else {
        return vec;
    }
}

Vec4f Vec4f_normalize(Vec4f vec) {
    float magnitude = sqrtf(sqr(vec.X_) + sqr(vec.Y_) + sqr(vec.Z_) + sqr(vec.W_));
    if (magnitude > 0.0f) {
        return (Vec4f) {
            .X_ = vec.X_ / magnitude,
            .Y_ = vec.Y_ / magnitude,
            .Z_ = vec.Z_ / magnitude,
            .W_ = vec.W_ / magnitude,
        };
    } else {
        return vec;
    }
}

#define Vec_getMagnitude(vec) \
    _Generic(vec, \
            Vec2f: (sqrtf(sqr(vec.X_) + sqr(vec.Y_))), \
            Vec3f: (sqrtf(sqr(vec.X_) + sqr(vec.Y_) + sqr(vec.Z_))), \
            Vec4f: (sqrtf(sqr(vec.X_) + sqr(vec.Y_) + sqr(vec.Z_) + sqr(vec.W_))) \
            )

#define Vec_normalize(vec) \
    _Generic(vec, \
            Vec2f: Vec2f_normalize, \
            Vec3f: Vec3f_normalize, \
            Vec4f: Vec4f_normalize \
            )(vec)


// -- matrix
typedef struct {
    float mat[2][2];
} Mat2f;

typedef struct {
    float mat[3][3];
} Mat3f;

typedef struct {
    float mat[4][4];
} Mat4f;

Mat2f Mat2f_identity()
{
    return (Mat2f) {
        .mat[0][0] = 1,
        .mat[0][1] = 0,

        .mat[1][0] = 0,
        .mat[1][1] = 1,
    };
}

Mat3f Mat3f_identity()
{
    return (Mat3f) {
        .mat[0][0] = 1,
        .mat[0][1] = 0,
        .mat[0][2] = 0,

        .mat[1][0] = 0,
        .mat[1][1] = 1,
        .mat[1][2] = 0,

        .mat[2][0] = 0,
        .mat[2][1] = 0,
        .mat[2][2] = 1,
    };
}

Mat4f Mat4f_identity()
{
    return (Mat4f) {
        .mat[0][0] = 1,
        .mat[0][1] = 0,
        .mat[0][2] = 0,
        .mat[0][3] = 0,

        .mat[1][0] = 0,
        .mat[1][1] = 1,
        .mat[1][2] = 0,
        .mat[1][3] = 0,

        .mat[2][0] = 0,
        .mat[2][1] = 0,
        .mat[2][2] = 1,
        .mat[2][3] = 0,

        .mat[3][0] = 0,
        .mat[3][1] = 0,
        .mat[3][2] = 0,
        .mat[3][3] = 1,
    };
}

// -- Mat multiply --

Mat2f Mat2f_multiply(Mat2f mat1, Mat2f mat2) {
    Mat2f result = {};
    for (int y = 0; y < 2; ++y) {
        for (int x = 0; x < 2; ++x) {
            result.mat[y][x] = 
                (mat1.mat[y][0] * mat2.mat[0][x]) +
                (mat1.mat[y][1] * mat2.mat[1][x]);
        }
    }
    return result;
}

Mat3f Mat3f_multiply(Mat3f mat1, Mat3f mat2) {
    Mat3f result = {};
    for (int y = 0; y < 3; ++y) {
        for (int x = 0; x < 3; ++x) {
            result.mat[y][x] = 
                (mat1.mat[y][0] * mat2.mat[0][x]) +
                (mat1.mat[y][1] * mat2.mat[1][x]) +
                (mat1.mat[y][2] * mat2.mat[2][x]);
        }
    }
    return result;
}

Mat4f Mat4f_multiply(Mat4f mat1, Mat4f mat2) {
    Mat4f result = {};
    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 4; ++x) {
            result.mat[y][x] =
                (mat1.mat[y][0] * mat2.mat[0][x]) +
                (mat1.mat[y][1] * mat2.mat[1][x]) +
                (mat1.mat[y][2] * mat2.mat[2][x]) +
                (mat1.mat[y][3] * mat2.mat[3][x]);
        }
    }

    return result;
}

#define Mat_multiply(mat1, mat2) \
    _Generic(mat1, \
            Mat2f: Mat2f_multiply, \
            Mat3f: Mat3f_multiply, \
            Mat4f: Mat4f_multiply \
            )(mat1, mat2)

// -- translation --
// XXX: Add for every combination
Mat4f Mat4f_translate(Vec3f offset)
{
    Mat4f temp = Mat4f_identity();
    temp.mat[0][3] = offset.X_;
    temp.mat[1][3] = offset.Y_;
    temp.mat[2][3] = offset.Z_;
    return temp;
}

#define Mat_translate(vec) \
    _Generic(vec, \
            Vec4f: Mat4f_translate \
            )(vec)

// -- scale
// XXX: Add for every combination
Mat4f Mat4f_scale_Vec3f(Vec3f scaleVec) {
    Mat4f mat = Mat4f_identity();
    mat.mat[0][0] *= scaleVec.X_;
    mat.mat[1][1] *= scaleVec.Y_;
    mat.mat[2][2] *= scaleVec.Z_;
    mat.mat[3][3] *= 1.0;
    return mat;
}

Mat4f Mat4f_scale_Vec4f(Vec4f scaleVec) {
    Mat4f mat = Mat4f_identity();
    mat.mat[0][0] *= scaleVec.X_;
    mat.mat[1][1] *= scaleVec.Y_;
    mat.mat[2][2] *= scaleVec.Z_;
    mat.mat[3][3] *= scaleVec.W_;
    return mat;
}

// TODO IMPLEMENT ROTATION
Mat4f Mat4f_rotate_Vec3f(float radians, Vec3f vec)
{
    Mat4f result = Mat4f_identity();
    Vec3f axis = Vec_normalize(vec);

    float c = cosf(radians);
    float s = sinf(radians);
    float t = 1.0f - c;

    result.mat[0][0] = t * axis.X_ * axis.X_ + c;
    result.mat[0][1] = t * axis.X_ * axis.Y_ - s * axis.Z_;
    result.mat[0][2] = t * axis.X_ * axis.Z_ + s * axis.Y_;

    result.mat[1][0] = t * axis.X_ * axis.Y_ + s * axis.Z_;
    result.mat[1][1] = t * axis.Y_ * axis.Y_ + c;
    result.mat[1][2] = t * axis.Y_ * axis.Z_ - s * axis.X_;

    result.mat[2][0] = t * axis.X_ * axis.Z_ - s * axis.Y_;
    result.mat[2][1] = t * axis.Y_ * axis.Z_ + s * axis.X_;
    result.mat[2][2] = t * axis.Z_ * axis.Z_ + c;

    return result;
}

Mat4f Mat4f_perspective(float fov, float width, float height, float near, float far)
{
    Mat4f result = Mat4f_identity();
    float aspect = width / height;
    float fovRadians = to_radians(fov);
    float zRange = far - near;
    float tan_of_half_of_fovRadians = tanf(fovRadians / 2.0f);

    result.mat[0][0] = 1.0f / (tan_of_half_of_fovRadians * aspect);
    result.mat[1][1] = 1.0f / tan_of_half_of_fovRadians;
    result.mat[2][2] = -(far + near) / zRange;
    result.mat[2][3] = -(2.0 * far * near) / zRange;
    result.mat[3][2] = -1.0;
    result.mat[3][3] = 0.0;

    return result;
}

Mat4f Mat4f_isometricProj(float left, float right, float bottom, float top)
{
    float rml = right - left;
    float tmb = top - bottom;
    Mat4f result = Mat4f_identity();
    result.mat[0][0] = 2.0/rml;
    result.mat[1][1] = 2.0/tmb;
    result.mat[0][3] = -(right + left)/rml;
    result.mat[1][3] = -(top + bottom)/tmb;
    result.mat[2][3] = 1;
    return result;
}

// --- lalala end ------

// --- mgl ---
typedef enum {
    MGL_PROJECTION_NONE = 0,
    MGL_PERSPECTIVE_PROJECTION,
    MGL_ISOMETRIC_PROJECTION,
} MGL_ProjType;

global int MGL_CONTEXT_VERSION_MAJOR = 0;
global int MGL_CONTEXT_VERSION_MINOR = 0;
global MGL_bool MGL_WINDOW_RESIZABLE = mglFALSE;

global MGL_ProjType MGL_PROJECTION_TYPE = 0;

global Mat4f modelMat = {0};
global Mat4f projMat = {0};
global Mat4f viewMat = {0};

global float GUI_PERSPECTIVE_FOV = 0.0;
global float GUI_PERSPECTIVE_WIDTH = 0.0;
global float GUI_PERSPECTIVE_HEIGHT = 0.0;
global float GUI_PERSPECTIVE_NEAR = 0.0;
global float GUI_PERSPECTIVE_FAR = 0.0;

global float GUI_ISOMETRIC_LEFT = 0.0;
global float GUI_ISOMETRIC_RIGHT = 0.0;
global float GUI_ISOMETRIC_BOTTOM = 0.0;
global float GUI_ISOMETRIC_TOP = 0.0;

global MGL_bool MGL_FREE_FLOAT_CAMERA_ACTIVATED = mglFALSE;

struct MGL_FPS_CAM {
    Vec3f pos;
    f32 yaw;
    f32 pitch;
    Vec3f front;
    Vec3f up;
    Vec3f right;
    float fov;
    float far;
    float near;
};

global struct MGL_FPS_CAM mgl_global_fps_cam = {
    .pos = (Vec3f){.X_ = 0.0, .Y_ = 0.0, .Z_ = 2.0},
    .yaw = 0.0,
    .pitch = 0.0,
    .front = (Vec3f) {.X_ = 0.0, .Y_ = 0.0, .Z_ = -1.0},
    .up = (Vec3f) {.X_ = 0.0, .Y_ = 1.0, .Z_ = 0.0},
    .right = (Vec3f) {.X_ = 1.0, .Y_ = 0.0, .Z_ = 0.0}, 
    .fov = 0.0,
    .far = 0.0,
    .near = 0.0,
};

void MGL_ACTIVATE_FREE_FLOAT_FPS_CAM(float fov, float near, float far)
{
    MGL_FREE_FLOAT_CAMERA_ACTIVATED = mglTRUE;
    MGL_PROJECTION_TYPE = MGL_PERSPECTIVE_PROJECTION;
    mgl_global_fps_cam.fov = fov;
    mgl_global_fps_cam.far = far;
    mgl_global_fps_cam.near = near;
}

#define MGL_SET_CONTEXT_VERSION(major, minor) MGL_CONTEXT_VERSION_MAJOR = major; MGL_CONTEXT_VERSION_MINOR = minor
#define MGL_SET_WINDOW_RESIZABLE() MGL_WINDOW_RESIZABLE = mglTRUE

typedef struct {
    Vec2f pos;
    Vec2f lastPos;
    MGL_bool firstMouse;
    Vec2f offset;
    float sensitivity;
} MouseState;

global MouseState mouseState = {
    .lastPos = (Vec2f){
        .X_ = 0.0f,
        .Y_ = 0.0f
    },
    .pos = (Vec2f) {
        .X_ = 0.0f,
        .Y_ = 0.0f
    },
    .offset = (Vec2f) {
        .X_ = 0.0f,
        .Y_ = 0.0f,
    },
    .firstMouse = mglTRUE,
    .sensitivity = 0.1f,
};

typedef struct {
    Vec3f pos;
    float yaw;
    float pitch;
    Vec3f front;
    Vec3f up;
} Camera3D;

global Camera3D camera3d = {0};

Mat4f mglLookAt(Vec3f eye, Vec3f target, Vec3f up)
{
    Vec3f z = Vec_normalize(Vec_subtract(eye, target)); //XXX points backward
    Vec3f x = Vec_normalize(crossProduct(Vec_normalize(up), z));
    Vec3f y = crossProduct(z, x);

    Mat4f result = Mat4f_identity();

    result.mat[0][0] = x.X_;
    result.mat[0][1] = x.Y_;
    result.mat[0][2] = x.Z_;
    result.mat[0][3] = -dotProduct(x, eye);

    result.mat[1][0] = y.X_;
    result.mat[1][1] = y.Y_;
    result.mat[1][2] = y.Z_;
    result.mat[1][3] = -dotProduct(y, eye);

    result.mat[2][0] = z.X_;
    result.mat[2][1] = z.Y_;
    result.mat[2][2] = z.Z_;
    result.mat[2][3] = -dotProduct(z, eye);

    result.mat[3][0] = 0.0f;
    result.mat[3][1] = 0.0f;
    result.mat[3][2] = 0.0f;
    result.mat[3][3] = 1.0f;

    return result;
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (mouseState.firstMouse) {
        glfwSetCursorPos(window, mouseState.pos.X_, mouseState.pos.Y_);
        mouseState.lastPos.X_ = xpos;
        mouseState.lastPos.Y_ = ypos;
        mouseState.firstMouse = mglFALSE;
    }
  
    mouseState.offset.X_ = xpos - mouseState.lastPos.X_;
    mouseState.offset.Y_ = mouseState.lastPos.Y_ - ypos; 
    mouseState.lastPos.X_ = xpos;
    mouseState.lastPos.Y_ = ypos;

    if (MGL_FREE_FLOAT_CAMERA_ACTIVATED) {
        float xoffset = mouseState.offset.X_ * mouseState.sensitivity;
        float yoffset = mouseState.offset.Y_ * mouseState.sensitivity;

        mgl_global_fps_cam.yaw += xoffset;
        mgl_global_fps_cam.pitch += yoffset;

        if (mgl_global_fps_cam.pitch > 89.0f) mgl_global_fps_cam.pitch = 89.0f;
        if (mgl_global_fps_cam.pitch < -89.0f) mgl_global_fps_cam.pitch = -89.0f;

        Vec3f direction = (Vec3f) {
            .X_ = cos(to_radians(mgl_global_fps_cam.yaw)) * cos(to_radians(mgl_global_fps_cam.pitch)),
            .Y_ = sin(to_radians(mgl_global_fps_cam.pitch)),
            .Z_ = sin(to_radians(mgl_global_fps_cam.yaw)) * cos(to_radians(mgl_global_fps_cam.pitch)),
        };
        mgl_global_fps_cam.front = Vec_normalize(direction);
    }
}

void mglCamera3D_init(Vec3f pos, Vec3f up)
{
    camera3d.up = up;
    camera3d.pos = pos;
}

void MGL_SET_PERSPECTIVE_PROJECTION(float fov, float width, float height, float near, float far)
{
    MGL_PROJECTION_TYPE = MGL_PERSPECTIVE_PROJECTION;
    projMat = Mat4f_perspective(fov, width, height, near, far);
    GUI_PERSPECTIVE_FOV = fov;
    GUI_PERSPECTIVE_WIDTH = width;
    GUI_PERSPECTIVE_HEIGHT = height;
    GUI_PERSPECTIVE_NEAR = near;
    GUI_PERSPECTIVE_FAR = far;
}



void MGL_SET_ISOMETRIC_PROJECTION(float left, float right, float bottom, float top)
{
    MGL_PROJECTION_TYPE = MGL_ISOMETRIC_PROJECTION;
    projMat = Mat4f_isometricProj(left, right, bottom, top);
    GUI_ISOMETRIC_LEFT = left;
    GUI_ISOMETRIC_RIGHT = right;
    GUI_ISOMETRIC_BOTTOM = bottom;
    GUI_ISOMETRIC_TOP = top;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
    //glfwGetFramebufferSize(window, &VP_W, &VP_H);
    // projMat = Mat4f_isometricProj(0.0, width, height, 0.0);
}

void framebuffer_size_callback_isometric(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
    //glfwGetFramebufferSize(window, &VP_W, &VP_H);
    projMat = Mat4f_isometricProj(0.0, width, height, 0.0);
}

void framebuffer_size_callback_perspective(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
    // glfwGetFramebufferSize(window, &VP_W, &VP_H);
    projMat = Mat4f_perspective(mgl_global_fps_cam.fov, width, height, mgl_global_fps_cam.near, mgl_global_fps_cam.far);
}

void Mat4f_setUniform(Mat4f mat, const char *name, unsigned int shader)
{
    glUniformMatrix4fv(glGetUniformLocation(shader, name), 1, GL_TRUE, &mat.mat[0][0]);
}

void mglInit() {
    projMat = Mat4f_identity();
    viewMat = Mat4f_identity();
    if (!glfwInit()) {
        printf("[ERROR] failed to initialize GLFW\n");
        exit(-1);
    }
}

void mglGetMonitorSize(int *widthPTR, int *heightPTR)
{
    *widthPTR = glfwGetVideoMode(glfwGetPrimaryMonitor())->width;
    *heightPTR = glfwGetVideoMode(glfwGetPrimaryMonitor())->height;
}

GLFWwindow *mglCreateWindow(int width, int height, const char *title)
{
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, MGL_CONTEXT_VERSION_MAJOR);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, MGL_CONTEXT_VERSION_MINOR);
    glfwWindowHint(GLFW_RESIZABLE, MGL_WINDOW_RESIZABLE);

    GLFWwindow *window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (!window) {
        printf("[ERROR] failed to create GLFWwindow");
        glfwTerminate();
        exit(-1);
    }
    glfwMakeContextCurrent(window);

    if (MGL_WINDOW_RESIZABLE == mglTRUE) {
        switch (MGL_PROJECTION_TYPE) {
            case MGL_PROJECTION_NONE:
                glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
                break;
            case MGL_ISOMETRIC_PROJECTION:
                glfwSetFramebufferSizeCallback(window, framebuffer_size_callback_isometric);
                break;
            case MGL_PERSPECTIVE_PROJECTION:
                glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                glfwSetFramebufferSizeCallback(window, framebuffer_size_callback_perspective);
                break;
        }
    }

    // glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);  

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("[ERROR] failed to load GLAD\n");
        glfwDestroyWindow(window);
        glfwTerminate();
        exit(-1);
    }

    return window;
}

void mglBeginDrawing(GLFWwindow *window)
{
    if (MGL_FREE_FLOAT_CAMERA_ACTIVATED) {
        const float camspeed = 0.05f;
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            mgl_global_fps_cam.pos = Vec_addition(Vec_scale(mgl_global_fps_cam.front, camspeed), mgl_global_fps_cam.pos);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            mgl_global_fps_cam.pos = Vec_subtract(mgl_global_fps_cam.pos, Vec_scale(mgl_global_fps_cam.front, camspeed));
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            mgl_global_fps_cam.pos =
                Vec_subtract(mgl_global_fps_cam.pos, Vec_scale(Vec_normalize
                            (crossProduct(mgl_global_fps_cam.front, mgl_global_fps_cam.up)), camspeed));
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            mgl_global_fps_cam.pos =
                Vec_addition(Vec_scale(Vec_normalize(crossProduct(mgl_global_fps_cam.front, mgl_global_fps_cam.up)),
                            camspeed), mgl_global_fps_cam.pos);

        viewMat = mglLookAt(mgl_global_fps_cam.pos,
                Vec_addition(mgl_global_fps_cam.pos, mgl_global_fps_cam.front), mgl_global_fps_cam.up);

    }
    glfwPollEvents();
}

void mglEndDrawing(GLFWwindow *window)
{
    glfwSwapBuffers(window);
};

typedef struct {
    float r, g, b, a;
} Color;

Color getColor(u32 color)
{
    return (Color) {
        .r = (float)((u8)(color >> (8 * 3)))/255.0,
        .g = (float)((u8)(color >> (8 * 2)))/255.0,
        .b = (float)((u8)(color >> (8 * 1)))/255.0,
        .a = (float)((u8)(color >> (8 * 0)))/255.0,
    };
}

char *readEntireFile(const char *filePath)
{
    char *buffer = 0;
    long length;
    FILE *f = fopen(filePath, "rb");

    if (f) {
        fseek(f, 0, SEEK_END);
        length = ftell (f);
        fseek(f, 0, SEEK_SET);
        buffer = malloc (length + 1);
        if (buffer) {
            fread(buffer, 1, length, f);
        }
        buffer[length] = '\0';
        fclose (f);
    }

    return buffer;
}

u32 mglCompileShaderProgram(const char *vertSource, const char *fragSource) {
    int success;

    unsigned int vertShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertShader, 1, &vertSource, NULL);
    glCompileShader(vertShader);
    glGetShaderiv(vertShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[1024];
        glGetShaderInfoLog(vertShader, 1024, NULL, infoLog);
        printf("[ERROR] failed to compile vertex_shader:\n%s\n", infoLog);
        return 69;
    }

    unsigned int fragShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragShader, 1, &fragSource, NULL);
    glCompileShader(fragShader);
    glGetShaderiv(fragShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[1024];
        glGetShaderInfoLog(fragShader, 1024, NULL, infoLog);
        printf("[ERROR] failed to compile frag_shader:\n%s\n", infoLog);
        return 69;
    }

    unsigned int program = glCreateProgram();
    glAttachShader(program, vertShader);
    glAttachShader(program, fragShader);
    glLinkProgram(program);
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[1024];
        glGetProgramInfoLog(program, 1024, NULL, infoLog);
        printf("[ERROR] failed to link Program:\n%s\n", infoLog);
        return 69;
    }

    glDeleteShader(vertShader);
    glDeleteShader(fragShader);
    return program;
}

void mglClearBackground(Color color, GLbitfield mask)
{
    glClearColor(color.r, color.g, color.b, color.a);
    glClear(mask);
}

void updateAndSetModelUniform(const char *name, u32 shader, Mat4f translation, Mat4f rotation, Mat4f scale) {
    modelMat = Mat_multiply(scale, Mat_multiply(translation, rotation));
    glUniformMatrix4fv(glGetUniformLocation(shader, name), 1, GL_TRUE, &modelMat.mat[0][0]);
}

typedef struct {
    u32 id;
    int width;
    int height;
    int colorChannels;
} mglTexture2D;

mglTexture2D mglTexture2D_init(const char *filePath)
{
    unsigned int texture;
    int imgWidth, imgHeight, colorChannelCount;
    GLenum GlColorChannelCount;

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_set_flip_vertically_on_load(1);
    unsigned char *image = stbi_load(filePath, &imgWidth, &imgHeight, &colorChannelCount, 0);
    if(colorChannelCount == 3) {
        GlColorChannelCount = GL_RGB;
    }
    else if(colorChannelCount == 4) {
        GlColorChannelCount = GL_RGBA;
    }

    if(image) {
        glTexImage2D(GL_TEXTURE_2D,
                0,
                GL_RGBA,
                imgWidth, imgHeight,
                0,
                GlColorChannelCount,
                GL_UNSIGNED_BYTE, image);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        printf("[ERROR] failed to read image %s\n", filePath);
    }
    stbi_image_free(image);

    glBindTexture(GL_TEXTURE_2D, 0);

    return (mglTexture2D) {
        .id = texture,
        .width = imgWidth,
        .height = imgHeight,
        .colorChannels = colorChannelCount,
    };
}

typedef struct {
    Vec3f pos;
    float width, height;
    Vec3f rotation_axis;
    float rotation_angle;
    Vec3f scale;
    u32 VAO;
} mglRectangle;

mglRectangle mglRectangle_init(Vec3f pos, float width, float height, Color color)
{
    float w = width/2.0, h = height/2.0;
    float vertices[] = {
        0.0-w, 0.0+h, 0.0, color.r, color.g, color.b, color.a, 0.0, 1.0,
        0.0-w, 0.0-h, 0.0, color.r, color.g, color.b, color.a, 0.0, 0.0,
        0.0+w, 0.0-h, 0.0, color.r, color.g, color.b, color.a, 1.0, 0.0,
        0.0+w, 0.0+h, 0.0, color.r, color.g, color.b, color.a, 1.0, 1.0,
    };

    u32 indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    u32 VAO, VBO, EBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void*)(7 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    return (mglRectangle) {
        .pos = pos,
        .width = width,
        .height = height,
        .rotation_axis = Vec3f_r(1.0, 1.0, 1.0),
        .rotation_angle = 0.0,
        .scale = Vec3f_r(1.0, 1.0, 1.0),
        .VAO = VAO,
    };
}

void draw_VAO(unsigned int VAO, unsigned int elementCount)
{
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, elementCount, GL_UNSIGNED_INT, (void*)0);
    glBindVertexArray(0);
}

void mglRectangle_draw(mglRectangle rectangle, u32 shader)
{
    updateAndSetModelUniform("model", shader,
            Mat4f_translate(rectangle.pos),
            Mat4f_rotate_Vec3f(rectangle.rotation_angle, rectangle.rotation_axis),
            Mat4f_scale_Vec3f(rectangle.scale));

    draw_VAO(rectangle.VAO, 6);
}

typedef struct {
    Vec3f pos;
    float width, height, depth;
    Vec3f rotation_axis;
    float rotation_angle;
    Vec3f scale;
    u32 VAO;
} mglCuboid;

// FIXME: memory bug
mglCuboid mglCuboid_init(Vec3f pos, float width, float height, float depth, Color color)
{
    float w = width / 2.0f, h = height / 2.0f, d = depth / 2.0f;

    float vertices[] = {
        0.0f-w, 0.0f+h, 0.0f+d, color.r, color.g, color.b, color.a,
        0.0f-w, 0.0f-h, 0.0f+d, color.r, color.g, color.b, color.a,
        0.0f+w, 0.0f-h, 0.0f+d, color.r, color.g, color.b, color.a,
        0.0f+w, 0.0f+h, 0.0f+d, color.r, color.g, color.b, color.a,
        0.0f-w, 0.0f+h, 0.0f-d, color.r, color.g, color.b, color.a,
        0.0f-w, 0.0f-h, 0.0f-d, color.r, color.g, color.b, color.a,
        0.0f+w, 0.0f-h, 0.0f-d, color.r, color.g, color.b, color.a,
        0.0f+w, 0.0f+h, 0.0f-d, color.r, color.g, color.b, color.a,
    };

    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0,

        0, 4, 5,
        5, 2, 0,

        4, 5, 6,
        6, 7, 4,

        3, 7, 2,
        7, 6, 2,

        0, 4, 3,
        4, 7, 3,

        1, 5, 2,
        5, 6, 2
    };

    unsigned int VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    return (mglCuboid) {
        .pos = pos,
        .width = width,
        .height = height,
        .depth = depth,
        .rotation_axis = Vec3f_r(1.0, 1.0, 1.0),
        .rotation_angle = 0.0f,
        .scale = Vec3f_r(1.0, 1.0, 1.0),
        .VAO = VAO,
    };
}

void mglCuboid_draw(mglCuboid cuboid, u32 shader)
{
    updateAndSetModelUniform("model", shader,
            Mat4f_translate(cuboid.pos),
            Mat4f_rotate_Vec3f(cuboid.rotation_angle, cuboid.rotation_axis),
            Mat4f_scale_Vec3f(cuboid.scale));

    draw_VAO(cuboid.VAO, 36);
}

void mglDarawEndlessGrid()
{
    const char *vertSource =
        "#version 440 core\n"
        "uniform mat4 gVP;\n"
        "const vec3 Pos[4] = vec3[4](\n"
        "   vec3(-1.0, 0.0, -1.0),\n"
        "   vec3(1.0, 0.0, -1.0),\n"
        "   vec3(1.0, 0.0, 1.0),\n"
        "   vec3(-1.0, 0.0, 1.0)\n"
        ");\n"
        "const int Indices[6] = int[6](0, 1, 2, 2, 0, 3);\n"
        "void main(){\n"
        "   int Index = Indices[gl_VertexID];\n"
        "   vec4 vPos = vec4(Pos[Index], 1.0);\n"
        "   gl_Position = gVP * vPos;\n"
        "}"
    ;

    const char *fragSource =
        "#version 440 core\n"
        "void main() {\n"
        "   fragColor = vec4();\n"
        "}"
    ;
}

const char *PRIVATE_DEFAULT_vertex_shader_source = 
"#version 440 core\n"
"layout (location = 0) in vec3 InPos;\n"
"layout (location = 1) in vec4 InColor;\n"
"layout (location = 2) in vec2 InTexCoords;\n"
"out vec4 color;\n"
"out vec2 texCoords;\n"
"uniform mat4 model;\n"
"uniform mat4 view;\n"
"uniform mat4 proj;\n"
"void main() {\n"
"   gl_Position = vec4(InPos, 1.0);\n"
"   color = InColor;\n"
"   texCoords = InTexCoords;\n"
"}"
;

const char *PRIVATE_DEFAULT_frag_shader_source =
"#version 440 core\n"
"in vec4 color;\n"
"out vec4 fragColor;\n"
"void main() {\n"
"   fragColor = color;\n"
"}\n"
;

#define MGL_COMPILE_DEFAULT_SHADER() mglCompileShaderProgram(PRIVATE_DEFAULT_vertex_shader_source, PRIVATE_DEFAULT_frag_shader_source)

#endif//MGL_C_
