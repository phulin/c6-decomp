#pragma once

#include <cstddef>

namespace Platform {

int sprintf(char* destination, const char* format, ...);
int _strnicmp(const char* left, const char* right, std::size_t count);

} // namespace Platform
