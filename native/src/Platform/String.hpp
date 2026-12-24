#pragma once

#include <cstddef>

namespace Platform {

int sprintf(char* destination, const char* format, ...);
int vscprintf_dargs(const char* format, ...);
int snprintf(char* destination, std::size_t size, const char* format, ...);
int strcpy_s(char* destination, std::size_t size, const char* source);
char* strncpy(char* destination, const char* source, std::size_t count);
char* strncat(char* destination, const char* source, std::size_t count);
int _strnicmp(const char* left, const char* right, std::size_t count);

} // namespace Platform
