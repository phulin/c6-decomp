#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"

namespace Serialization {

// Civ6 VA 0x3c53d5c
bool IStream::IsMemoryStream() const { return false; }

template IStream& IStream::operator>>(char&);
template IStream& IStream::operator>>(int64&);
template IStream& IStream::operator>>(double&);

} // namespace Serialization

#include "Civ6/Src/GameCore/Interfaces/GameCore_CityOperations.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

namespace Serialization {

// Civ6 VA 0x3c53d60
bool OStream::IsMemoryStream() const { return false; }

template OStream& OStream::operator<<(const uchar&);
template OStream& OStream::operator<<(const char&);
template OStream& OStream::operator<<(const int64&);
template OStream& OStream::operator<<(const double&);
template OStream& OStream::operator<<(const GameCore::City::Operations::Types::TypeHash&);

} // namespace Serialization

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace Serialization {

template OStream& OStream::operator<<(const uint64&);

void IStream::Skip(size_t bytes) { SetOffset(GetOffset() + bytes); }

// Linux Civ6 VA 0x2f68b70
void OStream::WriteObject(const uint64& value) {
    Write(&value, sizeof(value));
}

// Linux Civ6 VA 0x2f68a60
void IStream::ReadObject(uint64& value) {
    ReadRequest request(sizeof(value), 16);
    Read(request, &value, sizeof(value));
    Block();
}

} // namespace Serialization
