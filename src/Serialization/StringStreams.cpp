#include "Types/VectorSize.inl"
#include "String/BasicT.inl"
#include "Platform/StaticHeapAllocator.hpp"
#include "Serialization/StringStreams.inl"
#include "au/Serialization/StringStreams.cpp.h"

namespace Serialization {

using StringAllocator = Platform::StaticHeapAllocator<5, 0>;
template OStream& operator<<(OStream&, const String::BasicT<StringAllocator, String::ASCII>&);
template OStream& operator<<(OStream&, const String::BasicT<StringAllocator, String::UTF8>&);
template IStream& operator>>(IStream&, String::BasicT<StringAllocator, String::ASCII>&);
template IStream& operator>>(IStream&, String::BasicT<StringAllocator, String::UTF8>&);

} // namespace Serialization
