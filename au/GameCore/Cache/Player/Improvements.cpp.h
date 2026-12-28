#if AU < 2
#include "Data/VariantValue.inl"
#include "Data/TypedVariant.inl"
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/TypedVariantMap.inl"
#include "Data/VariantType.inl"
#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "FAutoArchivePriority.inl"
#include "FAutoArchive.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "String/PaletteAllocator.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/pair.inl"
#endif
#if AU < 3
#include "auto/AutoVariableString.inl"
#include "auto/Data/ArrayVariant.inl"
#include "auto/Data/TypedVariant.inl"
#include "auto/FAutoArchive.inl"
#include "auto/FAutoArchiveHeader.inl"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "auto/GameCore/Player/Improvements.inl"
#include "auto/GameCore/Player/Reflection/Constants1.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/Player/Improvements.inl"
#endif
