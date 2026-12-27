#if AU < 2
#include "Data/TypedVariant.inl"
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/VariantType.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/PaletteAllocator.inl"
#include "String/TempT.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/VariantType.inl"
#include "auto/GameCore/Context/Globals.inl"
#include "auto/GameCore/Player/Operations/BaseHandler.inl"
#include "auto/GameCore/Player/Operations/Request.inl"
#include "auto/Serialization/IStream.inl"
#include "auto/Serialization/OStream.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
