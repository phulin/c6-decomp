#if AU < 3
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#endif
#if AU < 2
#include "Civ6/Src/GameCore/Core/Common/Core_Component.parts/CoreComponent.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/ClosurePtr.inl"
#endif
#if AU < 1
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultStatic.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_ptr64.parts/Storage.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.parts/pair.inl"
#include "CivTech/Libs/Types/Types_ptr64.parts/ptr64.inl"
#endif
#if AU < 3
#include "CivTech/Libs/AutoVariable/FAutoVariableString.parts/AutoVariableString.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.parts/OccurrenceStringList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.parts/Handle.auto.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/DelegateMemento.auto.inl"
#endif
