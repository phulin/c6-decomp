#if AU < 2
#include "Data/VariantValue.inl"
#include "Data/TypedVariant.inl"
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/TypedVariantMap.inl"
#include "Data/VariantType.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"
#include "String/PaletteAllocator.inl"
#endif
#if AU < 3
#include "auto/AutoVariableString.inl"
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/TypedVariant.inl"
#include "auto/Serialization/IStream.inl"
#include "auto/Serialization/OStream.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 3
#include "auto/GameCore/SharedParameters/Instance.inl"
#endif
