#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityOperations.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
#include "au/Serialization/OStream.cpp.h"

namespace Serialization {

// Civ6 VA 0x3c53d60
bool OStream::IsMemoryStream() const { return false; }

template OStream& OStream::operator<<(const uchar&);
template OStream& OStream::operator<<(const char&);
template OStream& OStream::operator<<(const int64&);
template OStream& OStream::operator<<(const double&);
template OStream& OStream::operator<<(const GameCore::City::Operations::Types::TypeHash&);

} // namespace Serialization
