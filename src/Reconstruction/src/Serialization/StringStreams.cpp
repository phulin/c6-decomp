#include "CivTech/Libs/Types/Types_Vector.parts/VectorSize.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/StringStreams.inl"
#include "au/Serialization/StringStreams.cpp.h"

namespace Serialization {

using StringAllocator = Platform::StaticHeapAllocator<5, 0>;
template OStream& operator<<(OStream&, const String::BasicT<StringAllocator, String::ASCII>&);
template OStream& operator<<(OStream&, const String::BasicT<StringAllocator, String::UTF8>&);
template IStream& operator>>(IStream&, String::BasicT<StringAllocator, String::ASCII>&);
template IStream& operator>>(IStream&, String::BasicT<StringAllocator, String::UTF8>&);

} // namespace Serialization
