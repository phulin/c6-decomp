#if AU < 3
#include "GameAttribute.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "CoreComponent.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/Governor.inl"
#include "GameCore/ParentPtr.inl"
#include "RecycledIDContainer.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "FAutoArchivePriority.inl"
#include "FAutoArchive.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/pair.inl"
#endif
#if AU < 3
#include "auto/AutoVariableString.inl"
#include "auto/FAutoArchive.inl"
#include "auto/FAutoArchiveHeader.inl"
#include "auto/GameCore/Definition/Governor.inl"
#include "auto/GameCore/Definition/GovernorCollectionBuilder.inl"
#include "auto/GameCore/Definition/IProperties.inl"
#include "auto/GameCore/Player/Governors.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
