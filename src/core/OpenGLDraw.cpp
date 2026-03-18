#include "OpenGLDraw.h"

void OpenGLDraw::Init(int W, int H) {
    // Clean up previous resources if re-initializing
    if (texture) glDeleteTextures(1, &texture);
    if (fbo) glDeleteFramebuffers(1, &fbo);

    width = W;
    height = H;

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, W, H, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, nullptr);

    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo);
    glFramebufferTexture2D(GL_READ_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);

    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
}

void OpenGLDraw::Draw(const unsigned char* image, int W, int H, int atx, int aty) {
    if (H == 0) H = height;
    if (W == 0) W = width;

    glTexSubImage2D(GL_TEXTURE_2D, 0, atx, aty, W, H,
                    GL_RGB, GL_UNSIGNED_BYTE, image);

    glBindFramebuffer(GL_READ_FRAMEBUFFER, fbo);
    glBlitFramebuffer(0, 0, W, H, atx, aty, W, H,
                      GL_COLOR_BUFFER_BIT, GL_NEAREST);
    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
}
