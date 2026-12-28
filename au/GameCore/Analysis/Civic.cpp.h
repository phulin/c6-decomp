#if AU < 3
#include "GameAttribute.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "Localization/ParameterArgument.hpp"
#endif
#if AU < 2
#include "CoreComponent.inl"
#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/Types/Functions.inl"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/detail/ClosurePtr.inl"
#endif
#if AU < 1
#include "FAutoArchivePriority.inl"
#include "FAutoArchive.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "String/Base.inl"
#include "String/BasicT.inl"
#include "String/Buffer.inl"
#include "String/TempT.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/pair.inl"
#endif
#if AU < 3
#include "auto/AutoVariableString.inl"
#include "auto/FAutoArchive.inl"
#include "auto/FAutoArchiveHeader.inl"
#include "auto/GameCore/Game/CivicNode.inl"
#include "auto/GameCore/Game/Culture.inl"
#include "auto/GameCore/Game/GreatWork.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
#if AU < 3
#include "auto/GameCore/Analysis/Civic.inl"
#endif
