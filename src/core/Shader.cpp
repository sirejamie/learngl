#include "core/Shader.h"

#include <cstdlib>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;

#include "glad/gl.h"

#include "core/Logger.h"
#include "core/Common.h"

Shader::Shader(std::string vertexFile, std::string fragmentFile) 
    : vertexFile_(std::move(vertexFile)), fragmentFile_(std::move(fragmentFile)) { constructor(); }

Shader::~Shader() { destructor(); }

// ---

std::string readFile(const std::string& filePath) {
    std::ifstream file;
    fs::path path(filePath);

    if (!fs::exists(path)) {
        LOG_ERROR("ReadFile: Could not read the file at path '%s'", filePath.c_str());
        exit(EXIT_FAILURE);
    }

    if (!fs::is_regular_file(path)) {
        LOG_ERROR("ReadFile: Item at path '%s' is not a file", filePath.c_str());
        exit(EXIT_FAILURE);
    }

    // ensure ifstream objects can throw exceptions
    file.exceptions(std::ifstream::badbit);

    try {
        file.open(path);

        if (!file.is_open()) {
            LOG_ERROR("ReadFile: Unable to open file at path '%s' or permission was denied", filePath.c_str());
            exit(EXIT_FAILURE);
        }

        std::stringstream stream;
        stream << file.rdbuf();
        file.close();

        return stream.str();
    } catch (std::ifstream::failure e) {
        LOG_ERROR("ReadFile: Read failure for file '%s': %s", filePath.c_str(), e.what());
        exit(EXIT_FAILURE);
    }
}

static bool checkShader(GLuint shader, const char *name) {
    GLint isOkay = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &isOkay);

    if (isOkay == GL_TRUE) {
        return true;
    }

    GLint length = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
    
    std::vector<char> log(length > 1 ? length : 1);
    glGetShaderInfoLog(shader, static_cast<GLsizei>(log.size()), nullptr, log.data());
    LOG_ERROR("Shader '%s' failed to compile:\n%s", name, log.data());
    return false;
}

static bool checkProgram(GLuint program) {
    GLint isOkay = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &isOkay);

    if (isOkay == GL_TRUE) {
        return true;
    }

    GLint length = 0;
    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
    
    std::vector<char> log(length > 1 ? length : 1);
    glGetProgramInfoLog(program, static_cast<GLsizei>(log.size()), nullptr, log.data());
    LOG_ERROR("Program failed to link:\n%s", log.data());

    return false;
}

// ---

void Shader::useProgram() const { glUseProgram(shaderProgram_); }

auto Shader::getProgram() const -> uint { return shaderProgram_; }

// ---

void Shader::constructor() {
    std::string vertexStringSource = readFile(vertexFile_);
    std::string fragmentStringSource = readFile(fragmentFile_);

    const char* vertexSource = vertexStringSource.c_str();
    const char* fragmentSource = fragmentStringSource.c_str();

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexSource, nullptr);
    glCompileShader(vertexShader);

    if (!checkShader(vertexShader, "VERTEX")) {
        exit(EXIT_FAILURE);
    }

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentSource, nullptr);
    glCompileShader(fragmentShader);

    if (!checkShader(fragmentShader, "FRAGMENT")) {
        exit(EXIT_FAILURE);
    }

    shaderProgram_ = glCreateProgram();
    glAttachShader(shaderProgram_, vertexShader);
    glAttachShader(shaderProgram_, fragmentShader);
    glLinkProgram(shaderProgram_);

    if (!checkProgram(shaderProgram_)) {
        exit(EXIT_FAILURE);
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void Shader::destructor() {
    glDeleteProgram(shaderProgram_);
    shaderProgram_ = 0;
}
