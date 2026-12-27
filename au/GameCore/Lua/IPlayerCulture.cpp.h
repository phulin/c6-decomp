#if AU < 3
#include "Localization/ParameterArgument.hpp"
#include "VertexToIndex.hpp"
#endif
#if AU < 2
#include "FAutoVariableAccess.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Culture.inl"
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
#include "auto/GameCore/Lua/IPlayerCulture.inl"
#include "auto/GameCore/Player/BuildingFavor.inl"
#include "auto/GameCore/Player/Culture.inl"
#include "auto/GameCore/Player/CultureBombTrigger.inl"
#include "auto/GameCore/Player/FeatureUnlock.inl"
#include "auto/GameCore/Player/GreatWorkObjectTourismModifier.inl"
#include "auto/GameCore/Player/PolicyFavor.inl"
#include "auto/GameCore/Player/TourismIntoFavor.inl"
#include "auto/fastdelegate/DelegateMemento.inl"
#endif
