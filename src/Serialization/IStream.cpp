#include "Serialization/IStream.inl"
#include "fastdelegate/FastDelegate1.inl"

namespace Serialization {

// Linux XP2 RVA 0x1fcdb20
IStream::ReadRequest::ReadRequest(size_t size, size_t alignment)
    : m_uiStart(UINT32_MAX), m_uiSize(size), m_uiAlignment(alignment) {}

// Linux XP2 RVA 0x2d25360
size_t IStream::GetSizeLeft() const {
    return GetOffset() < GetSize() ? GetSize() - GetOffset() : 0;
}

// Civ6 VA 0x3c53d5c
bool IStream::IsMemoryStream() const { return false; }

// Linux XP2 RVA 0x1fe81a0
void IStream::ReadObject(bool& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}

// Linux XP2 RVA 0x1fcdbb0
void IStream::ReadObject(uint& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}

// Linux XP2 RVA 0x2bc8400
void IStream::ReadObject(char& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}

// Linux XP2 RVA 0x2635060
void IStream::ReadObject(uchar& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}

// Linux XP2 RVA 0x26369b0
void IStream::ReadObject(word& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}

// Linux XP2 RVA 0x21449c0
void IStream::ReadObject(int16& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}

// Linux XP2 RVA 0x1fcdad0
void IStream::ReadObject(int32& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}

// Linux XP2 RVA 0x2addfe0
void IStream::ReadObject(int64& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}

// Linux XP2 RVA 0x2009400
void IStream::ReadObject(float& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}

// Linux XP2 RVA 0x2d51690
void IStream::ReadObject(double& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}

template IStream& IStream::operator>>(char&);
template IStream& IStream::operator>>(int64&);
template IStream& IStream::operator>>(double&);

} // namespace Serialization
