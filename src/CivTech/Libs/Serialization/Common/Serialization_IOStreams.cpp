#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x2d25360
size_t IStream::GetSizeLeft() const {
    return GetOffset() < GetSize() ? GetSize() - GetOffset() : 0;
}

// Civ6 VA 0x3c53d5c
bool IStream::IsMemoryStream() const { return false; }

template IStream& IStream::operator>>(char&);
template IStream& IStream::operator>>(int64&);
template IStream& IStream::operator>>(double&);

} // namespace Serialization

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityOperations.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

// Civ6 VA 0x3c53d60
bool OStream::IsMemoryStream() const { return false; }

template OStream& OStream::operator<<(const uchar&);
template OStream& OStream::operator<<(const char&);
template OStream& OStream::operator<<(const int64&);
template OStream& OStream::operator<<(const double&);
template OStream& OStream::operator<<(const GameCore::City::Operations::Types::TypeHash&);

} // namespace Serialization
