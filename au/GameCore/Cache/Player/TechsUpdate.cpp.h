#if AU < 3
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "CoreComponent.inl"
#include "FixedPointT.inl"
#include "GameAttribute.inl"
#include "GameAttributeModifier.inl"
#include "GameCore/Optional.inl"
#include "GameCore/ParentPtr.inl"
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
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/pair.inl"
#endif
#if AU < 3
#include "auto/AutoVariableString.inl"
#include "auto/FAutoArchive.inl"
#include "auto/FAutoArchiveHeader.inl"
#include "auto/GameAttribute.inl"
#include "auto/GameCore/Game/TechNode.inl"
#include "auto/GameCore/Game/Techs.inl"
#include "auto/GameCore/Player/Techs.inl"
#include "auto/GameCore/PlayerTechs/Reflection/Variants1.inl"
#include "auto/TrackedValue.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
