#ifndef LEARNGL_CORE_SHADER_H_
#define LEARNGL_CORE_SHADER_H_

#include <string>

#include "Common.h"

class Shader {
  public:
    Shader() = default;
    explicit Shader(std::string vertexFile, std::string fragmentFile);
    ~Shader();

    void useProgram() const;
    auto getProgram() const -> uint;

  private: 
    uint shaderProgram_;

    std::string vertexFile_;
    std::string fragmentFile_;

    void constructor();
    void destructor();
};

#endif // LEARNGL_CORE_SHADER_H_