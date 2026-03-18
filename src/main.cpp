#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "core/Scene.h"
#include "core/Camera.h"
#include "core/OpenGLDraw.h"
#include "utilities/Constants.h"
#include "utilities/Vector3Extensions.h"

#include <cmath>
#include <cstdio>
#include <ctime>
#include <vector>

#ifdef _OPENMP
#include <omp.h>
#endif

static bool g_saveRequested = false;
static bool g_previewMode = true;
static float g_longitudeAngle = 30.0f * Constants::PI / 180.0f;
static float g_latitudeAngle = 5.0f * Constants::PI / 180.0f;
static Scene* g_scene = nullptr;
static const char* g_areaLightPosition = "Center";

static void printControls() {
    printf("\n--- Controls ---\n");
    printf("Arrow keys   : Rotate camera (15 deg)\n");
    printf("P            : Render mode [%s]\n", g_previewMode ? "Performance" : "Quality");
    printf("S            : Save screenshot (PPM)\n");
    printf("L            : Area light [%s]\n", g_scene && g_scene->areaLightEnabled ? "ON" : "OFF");
    printf("A/B/C/D/E    : Area light position [%s]\n", g_areaLightPosition);
    printf("Escape       : Quit\n");
    printf("----------------\n");
}

static void keyCallback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/) {
    if (action != GLFW_PRESS) return;

    switch (key) {
        case GLFW_KEY_S:
            g_saveRequested = true;
            break;
        case GLFW_KEY_ESCAPE:
            glfwSetWindowShouldClose(window, GLFW_TRUE);
            break;
        case GLFW_KEY_P:
            g_previewMode = !g_previewMode;
            if (g_previewMode) {
                Constants::NumberOfSamplesPerPixel = 1;
                Constants::NumberOfSamplesForAreaLight = 2;
            } else {
                Constants::NumberOfSamplesPerPixel = 8;
                Constants::NumberOfSamplesForAreaLight = 8;
            }
            break;
        case GLFW_KEY_LEFT:
            g_longitudeAngle -= 15.0f * Constants::PI / 180.0f;
            g_longitudeAngle = std::fmod(g_longitudeAngle, 2.0f * Constants::PI);
            break;
        case GLFW_KEY_RIGHT:
            g_longitudeAngle += 15.0f * Constants::PI / 180.0f;
            g_longitudeAngle = std::fmod(g_longitudeAngle, 2.0f * Constants::PI);
            break;
        case GLFW_KEY_UP:
            g_latitudeAngle += 15.0f * Constants::PI / 180.0f;
            g_latitudeAngle = std::fmod(g_latitudeAngle, 2.0f * Constants::PI);
            break;
        case GLFW_KEY_DOWN:
            g_latitudeAngle -= 15.0f * Constants::PI / 180.0f;
            g_latitudeAngle = std::fmod(g_latitudeAngle, 2.0f * Constants::PI);
            break;
        case GLFW_KEY_L:
            if (g_scene) {
                g_scene->areaLightEnabled = !g_scene->areaLightEnabled;
            }
            break;
        case GLFW_KEY_C:
            if (g_scene) {
                g_scene->SetAreaLightPosition(glm::vec3(0.0f, 36.0f, -150.0f));
                g_areaLightPosition = "Center";
            }
            break;
        case GLFW_KEY_A:
            if (g_scene) {
                g_scene->SetAreaLightPosition(glm::vec3(-37.5f, 101.0f, -187.5f));
                g_areaLightPosition = "Back-Left";
            }
            break;
        case GLFW_KEY_B:
            if (g_scene) {
                g_scene->SetAreaLightPosition(glm::vec3(37.5f, 101.0f, -187.5f));
                g_areaLightPosition = "Back-Right";
            }
            break;
        case GLFW_KEY_D:
            if (g_scene) {
                g_scene->SetAreaLightPosition(glm::vec3(-37.5f, 101.0f, -112.5f));
                g_areaLightPosition = "Front-Left";
            }
            break;
        case GLFW_KEY_E:
            if (g_scene) {
                g_scene->SetAreaLightPosition(glm::vec3(37.5f, 101.0f, -112.5f));
                g_areaLightPosition = "Front-Right";
            }
            break;
    }
    printControls();
}

static void render(std::vector<unsigned char>& data, int height, int width, const Scene& scene, const Camera& camera) {
    #pragma omp parallel for schedule(dynamic)
    for (int j = 0; j < height; j++) {
        int rowOffset = (height - j - 1) * width;

        for (int i = 0; i < width; i++) {
            glm::vec3 color(0.0f);

            for (int s = 0; s < Constants::NumberOfSamplesPerPixel; s++) {
                float di = Util::randomFloat();
                float dj = Util::randomFloat();
                glm::vec3 rayOrigin, rayDirection;
                camera.GetRayAtPixel(static_cast<float>(i) + di, static_cast<float>(j) + dj, rayOrigin, rayDirection);
                color += scene.RayCast(rayOrigin, rayDirection, 0);
            }

            color /= static_cast<float>(Constants::NumberOfSamplesPerPixel);
            color = Vec3Ext::applyReinhardToneMapping(color);
            color = Vec3Ext::fastGammaCorrect(color);
            color = glm::clamp(color * 255.0f, 0.0f, 255.0f);

            // Calculate the position in framebuffer
            int pixelIndex = i + rowOffset;

            // Write directly to data array (3 bytes per pixel)
            int dataIndex = pixelIndex * 3;
            data[dataIndex]     = static_cast<unsigned char>(color.x);
            data[dataIndex + 1] = static_cast<unsigned char>(color.y);
            data[dataIndex + 2] = static_cast<unsigned char>(color.z);
        }
    }
}

int main() {
    if (!glfwInit()) {
        fprintf(stderr, "Failed to initialize GLFW\n");
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE); // This is needed to run on macos

    printf("Select resolution:\n");
    printf("  1. VGA    (640x480)\n");
    printf("  2. XGA    (1024x768)\n");
    printf("  3. WXGA   (1280x720)\n");
    printf("  4. FHD    (1920x1080)\n");
    printf("  5. QHD    (2560x1440)\n");
    printf("  6. UHD    (3840x2160)\n");
    printf("Choice [2]: ");

    int choice = 2;
    int c = getchar();
    if (c >= '1' && c <= '6') choice = c - '0';

    int windowWidth, windowHeight;
    switch (choice) {
        case 1: windowWidth = 640;  windowHeight = 480;  break;
        case 2: windowWidth = 1024; windowHeight = 768;  break;
        case 3: windowWidth = 1280; windowHeight = 720;  break;
        case 4: windowWidth = 1920; windowHeight = 1080; break;
        case 5: windowWidth = 2560; windowHeight = 1440; break;
        case 6: windowWidth = 3840; windowHeight = 2160; break;
        default: windowWidth = 1024; windowHeight = 768; break;
    }

    printf("\n--- Controls ---\n");
    printf("Arrow keys   : Rotate camera (15 deg)\n");
    printf("P            : Render mode [Performance]\n");
    printf("S            : Save screenshot (PPM)\n");
    printf("L            : Area light [ON]\n");
    printf("A/B/C/D/E    : Area light position [Center]\n");
    printf("Escape       : Quit\n");
    printf("----------------\n\n");

    GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, "Recursive Ray Tracer", nullptr, nullptr);
    if (!window) {
        fprintf(stderr, "Failed to create GLFW window\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, keyCallback);
    glfwSwapInterval(1); // vsync

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        fprintf(stderr, "Failed to initialize GLEW\n");
        return -1;
    }

    OpenGLDraw openGLDraw;
    Scene scene;
    g_scene = &scene;

    constexpr float fieldOfView = 45.0f;
    glm::vec3 cameraLooksAt(0.0f, 25.5f, -150.0f);
    glm::vec3 worldUp(0.0f, 1.0f, 0.0f);

    constexpr float heightOfBoundingBox = 151.0f;
    constexpr float widthOfBoundingBox = 100.0f;
    constexpr float depthOfBoundingBox = 100.0f;
    constexpr float halfWidth = widthOfBoundingBox / 2.0f;
    constexpr float halfHeight = heightOfBoundingBox / 2.0f;
    constexpr float halfDepth = depthOfBoundingBox / 2.0f;
    float cornerDistance = std::sqrt(halfWidth * halfWidth + halfHeight * halfHeight + halfDepth * halfDepth);
    float radiusOfCameraSphere = cornerDistance / std::sin(fieldOfView * Constants::PI / 360.0f);

    // Initialize OpenGL state
    glClearColor(0.5f, 1.0f, 1.0f, 0.0f);
    openGLDraw.Init(windowWidth, windowHeight);
    std::vector<unsigned char> data(windowWidth * windowHeight * 3);
    printf("Width = %d, Height = %d\n", windowWidth, windowHeight);

    double previousTime = 0.0;
    int frameCount = 0;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // Handle resize
        int currentWidth, currentHeight;
        glfwGetFramebufferSize(window, &currentWidth, &currentHeight);
        if (currentWidth != windowWidth || currentHeight != windowHeight) {
            windowWidth = currentWidth;
            windowHeight = currentHeight;
            glViewport(0, 0, windowWidth, windowHeight);
            openGLDraw.Init(windowWidth, windowHeight);
            data.resize(windowWidth * windowHeight * 3);
            printf("Width = %d, Height = %d\n", windowWidth, windowHeight);
        }

        // Input

        // Render
        glClear(GL_COLOR_BUFFER_BIT);

        float cosLat = std::cos(g_latitudeAngle);
        float sinLat = std::sin(g_latitudeAngle);
        float cosLong = std::cos(g_longitudeAngle);
        float sinLong = std::sin(g_longitudeAngle);
        glm::vec3 conversionMatrix(cosLat * sinLong, sinLat, cosLat * cosLong);
        glm::vec3 cameraAt = cameraLooksAt + radiusOfCameraSphere * conversionMatrix;

        Camera camera(cameraAt, cameraLooksAt, worldUp, fieldOfView,
                      static_cast<float>(windowHeight), static_cast<float>(windowWidth));

        render(data, windowHeight, windowWidth, scene, camera);

        // Draw to screen
        openGLDraw.Draw(data.data(), windowWidth, windowHeight, 0, 0);

        if (g_saveRequested) {
            g_saveRequested = false;
            char filename[64];
            std::time_t now = std::time(nullptr);
            std::tm* t = std::localtime(&now);
            snprintf(filename, sizeof(filename), "screenshot_%04d%02d%02d_%02d%02d%02d.ppm",
                     t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
                     t->tm_hour, t->tm_min, t->tm_sec);
            FILE* fp = fopen(filename, "wb");
            if (fp) {
                fprintf(fp, "P6\n%d %d\n255\n", windowWidth, windowHeight);
                int rowBytes = windowWidth * 3;
                for (int row = windowHeight - 1; row >= 0; row--) {
                    fwrite(data.data() + row * rowBytes, 1, rowBytes, fp);
                }
                fclose(fp);
                printf("Saved screenshot to %s\n", filename);
            }
        }

        frameCount++;
        double currentTime = glfwGetTime();
        if (currentTime - previousTime >= 2.0) {
            char title[256];
            snprintf(title, sizeof(title), "Recursive Ray Tracer [%.2f FPS] | %s | Light: %s [%s]",
                     frameCount / (currentTime - previousTime),
                     g_previewMode ? "Performance" : "Quality",
                     g_scene->areaLightEnabled ? "ON" : "OFF",
                     g_areaLightPosition);
            glfwSetWindowTitle(window, title);
            frameCount = 0;
            previousTime = currentTime;
        }

        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
