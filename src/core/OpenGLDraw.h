#pragma once

#include <GL/glew.h>

class OpenGLDraw {
private:
    int width = 0;
    int height = 0;
    GLuint fbo = 0;
    GLuint texture = 0;

public:
    void Init(int W, int H);
    void Draw(const unsigned char* image, int W = 0, int H = 0, int atx = 0, int aty = 0);
};
