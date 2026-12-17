#include <array>
#include <string>
#include <cstdlib>

#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#include "glad/gl.h"

#include "core/Logger.h"
#include "core/Shader.h"

static void APIENTRY glDebugCallback(
    GLenum source,
    GLenum type,
    GLuint identifier,
    GLenum severity,
    GLsizei length,
    const GLchar* message,
    const void* userParam
) {
    // Ignore non-significant driver notifications (e.g., buffer memory hints)
    if (severity == GL_DEBUG_SEVERITY_NOTIFICATION) {
        return;
    }

    const char* sourceStr = "UNKNOWN";
    switch (source) {
        case GL_DEBUG_SOURCE_API:             sourceStr = "API"; break;
        case GL_DEBUG_SOURCE_WINDOW_SYSTEM:   sourceStr = "WINDOW SYSTEM"; break;
        case GL_DEBUG_SOURCE_SHADER_COMPILER: sourceStr = "SHADER COMPILER"; break;
        case GL_DEBUG_SOURCE_THIRD_PARTY:     sourceStr = "THIRD PARTY"; break;
        case GL_DEBUG_SOURCE_APPLICATION:     sourceStr = "APPLICATION"; break;
        case GL_DEBUG_SOURCE_OTHER:           sourceStr = "OTHER"; break;
        default:                              sourceStr = "UNKNOWN"; break;
    }

    const char* typeStr = "UNKNOWN";
    switch (type) {
        case GL_DEBUG_TYPE_ERROR:               typeStr = "ERROR"; break;
        case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: typeStr = "DEPRECATED"; break;
        case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:  typeStr = "UNDEFINED BEHAVIOR"; break;
        case GL_DEBUG_TYPE_PORTABILITY:         typeStr = "PORTABILITY"; break;
        case GL_DEBUG_TYPE_PERFORMANCE:         typeStr = "PERFORMANCE"; break;
        case GL_DEBUG_TYPE_MARKER:              typeStr = "MARKER"; break;
        case GL_DEBUG_TYPE_OTHER:               typeStr = "OTHER"; break;
        default:                                typeStr = "UNKNOWN"; break;
    }

    if (severity == GL_DEBUG_SEVERITY_HIGH) {
        LOG_ERROR("[OpenGL %s - %s] (%u): %s", sourceStr, typeStr, identifier, message);
    } else {
        LOG_INFO("[OpenGL %s - %s] (%u): %s", sourceStr, typeStr, identifier, message);
    }
}


int main() {
    std::string title { "Hello, OpenGL!" };
    const int width = 800;
    const int height = 640;

    glfwSetErrorCallback([](int code, const char* description) {
        LOG_ERROR("GLFW report error with code %d: %s", code, description);
    });

    if (glfwInit() == GLFW_FALSE) {
        LOG_ERROR("GLFW failed to initialize");
        exit(EXIT_FAILURE);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);

    if (window == nullptr) {
        LOG_ERROR("GLFW window creation failed");
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    glfwMakeContextCurrent(window);

    const int gladVersion = gladLoadGL(glfwGetProcAddress);

    if (gladVersion == 0) {
        LOG_ERROR("GLAD failed to load");
        glfwDestroyWindow(window);
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    GLint flags = 0;
    glGetIntegerv(GL_CONTEXT_FLAGS, &flags);

    if ((flags & GL_CONTEXT_FLAG_DEBUG_BIT) > 0) {
        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        glDebugMessageCallback(glDebugCallback, nullptr);
        glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DEBUG_SEVERITY_NOTIFICATION, 0, nullptr, GL_FALSE);
    }

    glfwSetKeyCallback(window, [](GLFWwindow *window, int key, int, int action, int) {
        if (action == GLFW_PRESS && key == GLFW_KEY_ESCAPE) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }
    });

        int framebufferWidth;
    int framebufferHeight;

    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    glViewport(0, 0, framebufferWidth, framebufferHeight);

    glfwSetFramebufferSizeCallback(window, [](GLFWwindow* window, int framebufferWidth, int framebufferHeight) {
        glViewport(0, 0, framebufferWidth, framebufferHeight);
    });

    LOG_INFO("GLFW initialized with version %s", glfwGetVersionString());
    LOG_INFO("OpenGL loaded version %i.%i", GLAD_VERSION_MAJOR(gladVersion), GLAD_VERSION_MINOR(gladVersion));
    LOG_INFO("OpenGL version supported - %s.", glGetString(GL_VERSION));
    LOG_INFO("Device Graphics Renderer - %s.", glGetString(GL_RENDERER));

    // --

    Shader shader("./shaders/vertex.glsl", "./shaders/fragment.glsl");

    // --

    std::array<float, 12> rectangleVertices = {
        // x, y, z

         0.5,  0.5, 0.0,  // top right
         0.5, -0.5, 0.0,  // bottom right
        -0.5, -0.5, 0.0,  // bottom left
        -0.5,  0.5, 0.0,   // top left 
    };

    std::array<uint, 6> rectangleIndices = {  // note that we start from 0!
        0, 1, 3,   // first triangle
        1, 2, 3,    // second triangle
    };  

    uint rectangleVertexArrayObject;
    glGenVertexArrays(1, &rectangleVertexArrayObject);
    glBindVertexArray(rectangleVertexArrayObject);

    uint rectangleVertexBufferObject;
    glGenBuffers(1, &rectangleVertexBufferObject);
    glBindBuffer(GL_ARRAY_BUFFER, rectangleVertexBufferObject); 
    glBufferData(GL_ARRAY_BUFFER, rectangleVertices.size() * sizeof(float), rectangleVertices.data(), GL_STATIC_DRAW);

    uint rectangleElementBufferObject;
    glGenBuffers(1, &rectangleElementBufferObject);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, rectangleElementBufferObject);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, rectangleIndices.size() * sizeof(uint), rectangleIndices.data(), GL_STATIC_DRAW); 

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0); 

    glBindVertexArray(0);

    // --

    std::array<float, 12> triangleVertices = {
        // x, y, z

         0.0,  0.5, 0.0,  // top
         0.5, -0.5, 0.0,  // bottom right
        -0.5, -0.5, 0.0,  // bottom left
    };

    std::array<uint, 6> triangleIndices = {  // note that we start from 0!
        0, 1, 2,   // first triangle
    };  

    uint triangleVertexArrayObject;
    glGenVertexArrays(1, &triangleVertexArrayObject);
    glBindVertexArray(triangleVertexArrayObject);

    uint triangleVertexBufferObject;
    glGenBuffers(1, &triangleVertexBufferObject);
    glBindBuffer(GL_ARRAY_BUFFER, triangleVertexBufferObject); 
    glBufferData(GL_ARRAY_BUFFER, triangleVertices.size() * sizeof(float), triangleVertices.data(), GL_STATIC_DRAW);

    uint triangleElementBufferObject;
    glGenBuffers(1, &triangleElementBufferObject);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, triangleElementBufferObject);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, triangleIndices.size() * sizeof(uint), triangleIndices.data(), GL_STATIC_DRAW); 

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0); 

    glBindVertexArray(0);

    // --

    while (glfwWindowShouldClose(window) == GLFW_FALSE) {
        glClear(GL_COLOR_BUFFER_BIT);
        glClearColor(0.2, 0.2, 0.2, 1.0);

        shader.useProgram();

        glBindVertexArray(rectangleVertexArrayObject);
        glDrawElements(GL_TRIANGLES, rectangleIndices.size(), GL_UNSIGNED_INT, nullptr);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
