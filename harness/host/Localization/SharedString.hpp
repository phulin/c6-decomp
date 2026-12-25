#pragma once

#include <memory>

namespace Localization {

// Text shared between strings. The view may cover part of the buffer.
class SharedString {
public:
    SharedString();
    SharedString(const char* text, unsigned int length);
    SharedString(const SharedString& other);
    SharedString(SharedString&& other);
    SharedString& operator=(const SharedString& other);
    SharedString& operator=(SharedString&& other);
    bool operator==(const SharedString& other) const;
    const char* GetString(unsigned int& length) const;
    const char* GetBuffer(unsigned int& length) const;
    bool SetOffsetAndLength(unsigned int offset, unsigned int length);
    unsigned int GetBufferLength() const;
    unsigned int GetOffset() const;
    unsigned int GetLength() const;

private:
    std::shared_ptr<char> buffer;
    unsigned int bufferLength;
    unsigned int offset;
    unsigned int length;
};

static_assert(sizeof(SharedString) == 0x20);

} // namespace Localization
