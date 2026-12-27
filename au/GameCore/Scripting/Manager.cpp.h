#if AU < 2
#include "Data/TypedVariant.inl"
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/TypedVariantMap.inl"
#include "Data/VariantType.inl"
#include "GameCore/Configuration/Game/Instance.inl"
#include "GameCore/Configuration/Player/Instance.inl"
#include "GameCore/Context/Instance.inl"
#include "Platform/ReadWriteLock.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/PaletteAllocator.inl"
#include "String/PaletteT.inl"
#include "String/TempT.inl"
#include "Types/EASTL_LocalBlockAllocator.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#endif
#if AU < 3
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/TypedVariantMap.inl"
#include "auto/Data/VariantType.inl"
#include "auto/GameCore/Configuration/Game/Instance.inl"
#include "auto/GameCore/Configuration/Map/Instance.inl"
#include "auto/GameCore/Context/Globals.inl"
#include "auto/GameCore/Context/Instance.inl"
#include "auto/GameCore/Scripting/Manager.inl"
#endif
