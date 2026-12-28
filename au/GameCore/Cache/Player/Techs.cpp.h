#if AU < 3
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "Data/VariantValue.inl"
#include "Data/TypedVariant.inl"
#include "Data/TypedVariantKeyedContainer.inl"
#include "Data/TypedVariantMap.inl"
#include "Data/VariantType.inl"
#include "FAutoVariableAccess.inl"
#include "GameAttribute.inl"
#include "GameAttributeModifier.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Utilities/Queue.inl"
#include "Platform/StaticHeapAllocator.inl"
#include "TrackedValue.inl"
#include "TrackedValueLoad.inl"
#include "TrackedValueShrinkToFit.inl"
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
#include "Types/LinearAlloc/DefaultInline.inl"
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
#include "auto/GameAttribute.inl"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "auto/GameCore/Player/Reflection/Constants1.inl"
#include "auto/GameCore/Player/Techs.inl"
#include "auto/GameCore/PlayerTechs/Reflection/Variants1.inl"
#include "auto/TrackedValue.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 3
#include "auto/GameCore/Cache/Player/Techs.inl"
#endif
