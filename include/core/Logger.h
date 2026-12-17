#ifndef LEARNGL_CORE_LOGGER_H_
#define LEARNGL_CORE_LOGGER_H_

#include <cstdio>

#define LOG_INFO(...)                        \
    do {                                     \
        std::fprintf(stdout, "[INFO] ");     \
        std::fprintf(stdout, __VA_ARGS__);   \
        std::fprintf(stdout, "\n");          \
    } while (0)

#define LOG_ERROR(...)                                            \
    do {                                                          \
        std::fprintf(stderr, "[ERROR] %s:%d - ", __FILE__, __LINE__); \
        std::fprintf(stderr, __VA_ARGS__);                        \
        std::fprintf(stderr, "\n");                               \
    } while (0)

#endif // LEARNGL_CORE_LOGGER_H_