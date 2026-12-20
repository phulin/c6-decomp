#include "Serialization/Stream.hpp"

#include <bit>
#include <istream>
#include <ostream>

namespace Serialization {
static_assert(sizeof(IStream::ReadRequest) == 48);
static_assert(std::endian::native == std::endian::little && sizeof(long) == 8 &&
              sizeof(short) == 2 && sizeof(int) == 4 && sizeof(bool) == 1 &&
              sizeof(float) == 4 && sizeof(double) == 8);

// Linux XP2 RVA 0x1fcdb20
IStream::ReadRequest::ReadRequest(std::size_t size, std::size_t alignment)
    : m_uiStart(START_AT_CURRENT_OFFSET), m_uiSize(size), m_uiAlignment(alignment),
      m_Callback{} {}

namespace {
// Seekable simulator byte streams stand in for a synchronous memory stream.
struct ByteInput final : IStream::Service {
    explicit ByteInput(std::istream& input) : bytes(input) {}
    std::istream& bytes;

    std::size_t GetSize() const override {
        const auto saved = bytes.tellg();
        if (saved < 0) return 0;
        bytes.seekg(0, std::ios::end);
        const auto size = bytes.tellg();
        bytes.seekg(saved);
        return size < 0 ? 0 : static_cast<std::size_t>(size);
    }

    std::size_t GetOffset() const override {
        return static_cast<std::size_t>(bytes.tellg());
    }

    void Read(const IStream::ReadRequest& request, void* destination, std::size_t) override {
        bytes.read(static_cast<char*>(destination), request.m_uiSize);
    }

    void Block() override {}
};

template<class T>
void read_primitive(IStream& input, T& value) {
    const IStream::ReadRequest request(sizeof(T), 16);
    ByteInput fallback(input.bytes);
    auto& service = input.service ? *input.service : fallback;
    service.Read(request, &value, sizeof(T));
    service.Block();
}

template<class T>
void write_primitive(OStream& output, const T& value) {
    if (output.service)
        output.service->Write(&value, sizeof(T));
    else
        output.bytes.write(reinterpret_cast<const char*>(&value), sizeof(T));
}
} // namespace

// Linux XP2 RVA 0x2d25360
std::size_t IStream::GetSizeLeft() const {
    ByteInput fallback(bytes);
    const auto& input = service ? *service : fallback;
    const auto offset = input.GetOffset();
    if (offset >= input.GetSize()) return 0;
    const auto size = input.GetSize();
    return size - input.GetOffset();
}

template<StreamPrimitive T>
IStream& IStream::operator>>(T& value) {
    ReadObject(value);
    return *this;
}

template<StreamPrimitive T>
OStream& OStream::operator<<(const T& value) {
    WriteObject(value);
    return *this;
}

// Linux XP2 RVA 0x1fcc1a0
template IStream& IStream::operator>>(int&);
// Linux XP2 RVA 0x1fcdad0
void IStream::ReadObject(int& value) { read_primitive(*this, value); }
// Linux XP2 RVA 0x1fcc130
template OStream& OStream::operator<<(const int&);
// Linux XP2 RVA 0x1fcdac0
void OStream::WriteObject(const int& value) { write_primitive(*this, value); }

// Linux XP2 RVA 0x1fcc1c0
template IStream& IStream::operator>>(unsigned int&);
// Linux XP2 RVA 0x1fcdbb0
void IStream::ReadObject(unsigned int& value) { read_primitive(*this, value); }
// Linux XP2 RVA 0x1fcc150
template OStream& OStream::operator<<(const unsigned int&);
// Linux XP2 RVA 0x1fcdba0
void OStream::WriteObject(const unsigned int& value) { write_primitive(*this, value); }

// Linux XP2 RVA 0x1fe2000
template IStream& IStream::operator>>(bool&);
// Linux XP2 RVA 0x1fe81a0
void IStream::ReadObject(bool& value) { read_primitive(*this, value); }
// Linux XP2 RVA 0x1fe1f90
template OStream& OStream::operator<<(const bool&);
// Linux XP2 RVA 0x1fe7900
void OStream::WriteObject(const bool& value) { write_primitive(*this, value); }

// Linux XP2 RVA 0x2144990
template IStream& IStream::operator>>(short&);
// Linux XP2 RVA 0x21449c0
void IStream::ReadObject(short& value) { read_primitive(*this, value); }
// Linux XP2 RVA 0x2144b50
template OStream& OStream::operator<<(const short&);
// Linux XP2 RVA 0x2144b60
void OStream::WriteObject(const short& value) { write_primitive(*this, value); }

// Linux XP2 RVA 0x20093f0
template IStream& IStream::operator>>(float&);
// Linux XP2 RVA 0x2009400
void IStream::ReadObject(float& value) { read_primitive(*this, value); }
// Linux XP2 RVA 0x20e82d0
template OStream& OStream::operator<<(const float&);
// Linux XP2 RVA 0x20e9e30
void OStream::WriteObject(const float& value) { write_primitive(*this, value); }

// Linux XP2 RVA 0x24304e0
template IStream& IStream::operator>>(unsigned char&);
// Linux XP2 RVA 0x2635060
void IStream::ReadObject(unsigned char& value) { read_primitive(*this, value); }
// Linux XP2 RVA 0x24304d0
template OStream& OStream::operator<<(const unsigned char&);
// Linux XP2 RVA 0x2635050
void OStream::WriteObject(const unsigned char& value) { write_primitive(*this, value); }

// Linux XP2 RVA 0x2430920
template IStream& IStream::operator>>(unsigned short&);
// Linux XP2 RVA 0x26369b0
void IStream::ReadObject(unsigned short& value) { read_primitive(*this, value); }
// Linux XP2 RVA 0x24308a0
template OStream& OStream::operator<<(const unsigned short&);
// Linux XP2 RVA 0x2636790
void OStream::WriteObject(const unsigned short& value) { write_primitive(*this, value); }

// Linux XP2 RVA 0x2addf90
template IStream& IStream::operator>>(long&);
// Linux XP2 RVA 0x2addfe0
void IStream::ReadObject(long& value) { read_primitive(*this, value); }
// Linux XP2 RVA 0x2add8a0
template OStream& OStream::operator<<(const long&);
// Linux XP2 RVA 0x2add8f0
void OStream::WriteObject(const long& value) { write_primitive(*this, value); }

// Linux XP2 RVA 0x2bc83e0
template IStream& IStream::operator>>(char&);
// Linux XP2 RVA 0x2bc8400
void IStream::ReadObject(char& value) { read_primitive(*this, value); }
// Linux XP2 RVA 0x2bc83d0
template OStream& OStream::operator<<(const char&);
// Linux XP2 RVA 0x2bc83f0
void OStream::WriteObject(const char& value) { write_primitive(*this, value); }

// Linux XP2 RVA 0x2d51040
template IStream& IStream::operator>>(double&);
// Linux XP2 RVA 0x2d51690
void IStream::ReadObject(double& value) { read_primitive(*this, value); }
// Linux XP2 RVA 0x2d51030
template OStream& OStream::operator<<(const double&);
// Linux XP2 RVA 0x2d51680
void OStream::WriteObject(const double& value) { write_primitive(*this, value); }

} // namespace Serialization
