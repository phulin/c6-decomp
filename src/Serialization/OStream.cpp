#include "Serialization/OStream.inl"
#include "GameCore/City/Operations/Types/TypeHash.hpp"
#include "GameCore/Shared/GameSummaryRepository.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2a46d30
OStream::~OStream() = default;

// Civ6 VA 0x3c53d60
bool OStream::IsMemoryStream() const { return false; }

// Linux XP2 RVA 0x1fe7900
void OStream::WriteObject(const bool& value) {
    Write(&value, sizeof(value));
}

// Linux XP2 RVA 0x1fcdba0
void OStream::WriteObject(const uint& value) {
    Write(&value, sizeof(value));
}

// Linux XP2 RVA 0x2bc83f0
void OStream::WriteObject(const char& value) {
    Write(&value, sizeof(value));
}

// Linux XP2 RVA 0x2635050
void OStream::WriteObject(const uchar& value) {
    Write(&value, sizeof(value));
}

// Linux XP2 RVA 0x2636790
void OStream::WriteObject(const word& value) {
    Write(&value, sizeof(value));
}

// Linux XP2 RVA 0x2144b60
void OStream::WriteObject(const int16& value) {
    Write(&value, sizeof(value));
}

// Linux XP2 RVA 0x1fcdac0
void OStream::WriteObject(const int32& value) {
    Write(&value, sizeof(value));
}

// Linux XP2 RVA 0x2add8f0
void OStream::WriteObject(const int64& value) {
    Write(&value, sizeof(value));
}

// Linux XP2 RVA 0x20e9e30
void OStream::WriteObject(const float& value) {
    Write(&value, sizeof(value));
}

// Linux XP2 RVA 0x2d51680
void OStream::WriteObject(const double& value) {
    Write(&value, sizeof(value));
}

template OStream& OStream::operator<<(const uchar&);
template OStream& OStream::operator<<(const char&);
template OStream& OStream::operator<<(const int64&);
template OStream& OStream::operator<<(const double&);
template OStream& OStream::operator<<(const GameCore::City::Operations::Types::TypeHash&);
template OStream& OStream::operator<<(const GameCore::Shared::GameSummaryRepository::CollectionType&);

} // namespace Serialization
