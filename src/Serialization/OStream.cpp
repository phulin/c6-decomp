#include "Serialization/OStream.inl"
#include "GameCore/City/Operations/Types/TypeHash.hpp"
#include "GameCore/Shared/GameSummaryRepository.hpp"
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
