#if AU < 2
#include "Data/VariantValue.inl"
#include "Data/TypedVariant.inl"
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/VariantType.inl"
#include "GameCore/Diplomacy/Statement/MakeDeal.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/PaletteAllocator.inl"
#endif
#if AU < 3
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/TypedVariant.inl"
#include "auto/GameCore/Diplomacy/AI/AiStateInformation.inl"
#include "auto/GameCore/Diplomacy/Statement/Instance.inl"
#include "auto/GameCore/Diplomacy/Statement/MakeDeal.inl"
#endif
#if AU < 3
#include "auto/GameCore/Diplomacy/Statement/MakeDemand.inl"
#endif
