#if AU < 2
#include "Data/TypedVariant.inl"
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/TypedVariantMap.inl"
#include "Data/VariantType.inl"
#include "GameCore/Configuration/Game/Instance.inl"
#include "GameCore/Configuration/Player/Instance.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "String/PaletteAllocator.inl"
#endif
#if AU < 3
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/TypedVariantMap.inl"
#include "auto/Data/VariantType.inl"
#include "auto/GameCore/Configuration/Game/Instance.inl"
#include "auto/GameCore/Configuration/Map/Instance.inl"
#include "auto/GameCore/Context/Globals.inl"
#include "auto/Serialization/IStream.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
