#include "Localization/SharedString.hpp"

#include <cstddef>
#include <cstring>

namespace Platform { int strncmp(const char* left, const char* right, std::size_t count); }

namespace Localization {

// Linux Civ6 VA 0x3bdfdf0
SharedString::SharedString() : bufferLength(0), offset(0), length(0) {}

// Linux Civ6 VA 0x3bdfe00
SharedString::SharedString(const char* text, unsigned int length)
    : buffer(new char[length + 1], [](char* data) { delete[] data; }), bufferLength(length + 1), offset(0), length(length) {
    char* data = buffer.get();
    const std::size_t padding = bufferLength > length ? static_cast<std::size_t>(bufferLength) - length : 0;
    std::memset(data + length, 0, padding);
    std::memcpy(data, text, length);
}

// Linux Civ6 VA 0x3bdfef0
SharedString::SharedString(const SharedString& other)
    : buffer(other.buffer), bufferLength(other.bufferLength), offset(other.offset), length(other.length) {}

// Linux Civ6 VA 0x3bdff20
SharedString::SharedString(SharedString&& other)
    : buffer(std::move(other.buffer)), bufferLength(other.bufferLength), offset(other.offset), length(other.length) {}

// Linux Civ6 VA 0x3bdff50
SharedString& SharedString::operator=(SharedString&& other) {
    buffer = std::move(other.buffer);
    bufferLength = other.bufferLength;
    offset = other.offset;
    length = other.length;
    return *this;
}

// Linux Civ6 VA 0x3bdffb0
SharedString& SharedString::operator=(const SharedString& other) {
    buffer = other.buffer;
    bufferLength = other.bufferLength;
    offset = other.offset;
    length = other.length;
    return *this;
}

// Linux Civ6 VA 0x3be0030
bool SharedString::operator==(const SharedString& other) const {
    unsigned int count = 0;
    const char* text = other.GetString(count);
    if (length == count) return Platform::strncmp(buffer.get() + offset, text, length) == 0;
    return false;
}

// Linux Civ6 VA 0x3be0080
const char* SharedString::GetString(unsigned int& length) const {
    length = this->length;
    return buffer.get() + offset;
}

// Linux Civ6 VA 0x3be0090
const char* SharedString::GetBuffer(unsigned int& length) const {
    length = bufferLength;
    return buffer.get();
}

// Linux Civ6 VA 0x3be00a0
bool SharedString::SetOffsetAndLength(unsigned int offset, unsigned int length) {
    if (offset + length > bufferLength) return false;
    this->offset = offset;
    this->length = length;
    return true;
}

// Linux Civ6 VA 0x3be00c0
unsigned int SharedString::GetBufferLength() const { return bufferLength; }

// Linux Civ6 VA 0x3be00d0
unsigned int SharedString::GetOffset() const { return offset; }

// Linux Civ6 VA 0x3be00e0
unsigned int SharedString::GetLength() const { return length; }

} // namespace Localization
