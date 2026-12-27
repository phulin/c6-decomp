#if AU < 2
#include "Data/TypedVariant.inl"
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/TypedVariantMap.inl"
#include "Data/VariantType.inl"
#include "GameCore/Diplomacy/Deal/Instance.inl"
#include "GameCore/Diplomacy/Deal/InstanceProposal.inl"
#include "GameCore/Diplomacy/Deal/InstancePlayers.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/PaletteAllocator.inl"
#endif
#if AU < 3
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/TypedVariantMap.inl"
#include "auto/Data/VariantType.inl"
#include "auto/GameCore/Context/Globals.inl"
#include "auto/GameCore/Diplomacy/Deal/Instance.inl"
#include "auto/GameCore/Diplomacy/Deal/Item/Instance.inl"
#include "auto/GameCore/Lua/IDeal.inl"
#include "auto/GameCore/Lua/IDealItem.inl"
#endif
