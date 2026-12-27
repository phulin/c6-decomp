#if AU < 3
#include "value_type.hpp"
#endif
#if AU < 2
#include "MSVC2012.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/BasicT.inl"
#include "String/TempT.inl"
#endif
#if AU < 3
#include "auto/GameCore/Serializer/DatabaseLoader.inl"
#include "auto/GameCore/UTF8TextReader.inl"
#include "auto/Platform/Allocator.inl"
#endif
