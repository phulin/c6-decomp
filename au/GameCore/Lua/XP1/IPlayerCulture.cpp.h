#if AU < 3
#include "Localization/ParameterArgument.hpp"
#include "VertexToIndex.hpp"
#endif
#if AU < 2
#include "FAutoVariableAccess.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Culture.inl"
#include "GameCore/Utilities/Queue.inl"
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
#include "Types/ArrayWrapper.inl"
#include "Types/LinearAlloc/Default.inl"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/LinearAlloc/DefaultStatic.inl"
#include "Types/LinearAlloc/LinearBlock.inl"
#include "Types/Ptr64Support/Storage.inl"
#include "Types/VectorLifetime.inl"
#include "Types/Vector.inl"
#include "Types/VectorAt.inl"
#include "Types/VectorCapacity.inl"
#include "Types/pair.inl"
#include "Types/ptr64.inl"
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
#if AU < 3
#include "auto/GameCore/Lua/XP1/IPlayerCulture.inl"
#endif
