#if AU < 2
#include "Data/TypedVariant.inl"
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/TypedVariantMap.inl"
#include "Data/VariantType.inl"
#include "FixedPointT.inl"
#include "GameCore/Cache/Player/Manager.inl"
#include "Platform/StaticHeapAllocator.inl"
#endif
#if AU < 1
#include "String/PaletteAllocator.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/ptr64.inl"
#endif
#if AU < 3
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/TypedVariantMap.inl"
#include "auto/Data/VariantType.inl"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "auto/GameCore/Cache/Player/Manager.inl"
#include "auto/GameCore/Player/Reflection/Constants1.inl"
#endif
