#if AU < 3
#include "Reconstruction/inc/value_type.hpp"
#endif
#if AU < 2
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#endif
#if AU < 3
#include "Civ6/Src/GameCore/Shared/DatabaseLoader.parts/DatabaseLoader.auto.inl"
#include "Civ6/Src/GameCore/Shared/TempReaders.parts/UTF8TextReader.auto.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.auto.inl"
#endif
