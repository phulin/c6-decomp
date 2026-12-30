#pragma once

#include <cstddef>

namespace Path {

// Lengths exclude the terminating zero. Pass nullptr and zero capacity to
// query a length. A missing extension or a drive without a directory returns -1.
// GetFilePath writes a second zero after a directory separator. Allow space
// for both zeros, including when the directory just fits the advertised capacity.
int GetFileExtension(const char16_t* path, char16_t* out, std::size_t capacity);
int GetFileName(const char16_t* path, char16_t* out, std::size_t capacity);
int GetFilePath(const char16_t* path, char16_t* out, std::size_t capacity);
int GetFileTitle(const char16_t* path, char16_t* out, std::size_t capacity);
unsigned int Concat(const char16_t* left, const char16_t* right, char16_t* out, std::size_t capacity);

int GetFileExtension(const wchar_t* path, wchar_t* out, std::size_t capacity);
int GetFileName(const wchar_t* path, wchar_t* out, std::size_t capacity);
int GetFilePath(const wchar_t* path, wchar_t* out, std::size_t capacity);
int GetFileTitle(const wchar_t* path, wchar_t* out, std::size_t capacity);
unsigned int Concat(const wchar_t* left, const wchar_t* right, wchar_t* out, std::size_t capacity);

} // namespace Path
