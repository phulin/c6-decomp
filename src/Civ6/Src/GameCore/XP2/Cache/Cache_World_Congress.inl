#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_World_Congress.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Reconstruction/inc/GameCore/Rules/Diplomacy/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
namespace GameCore::Cache::Congress {
inline const Manager& Manager::Get() {
    return *static_cast<const Manager*>(GameCore::Cache::Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Congress {
inline void Manager::Uninitialize() {}
}
namespace GameCore::Cache::Congress {
inline void Manager::Reset() {}
}
namespace GameCore::Cache::Congress {
inline void Manager::InitializeCache(bool) {}
}
namespace GameCore::Cache::Congress {
inline void Manager::Fill(Values&, bool) {}
}
namespace GameCore::Cache::Congress {
inline void Manager::Check(const Values&) {
    Values scratch;
}
}
namespace GameCore::Cache::Congress {
inline const Manager::Values& Manager::GetCacheValues() const { return m_kValues; }
}
namespace GameCore::Cache::Congress {
inline ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0>> Manager::GetPossibleResolutionTargets(
    GameCore::PlayerTypes ePlayer, GameCore::ResolutionTypes eRes) const {
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0>> targets;
    GameCore::Congress::Manager::Get().GetPossibleResolutionTargets(ePlayer, eRes, targets);
    return targets;
}
}
namespace GameCore::Cache::Congress {
inline Manager::Manager() {}
}
namespace GameCore::Cache::Congress {
inline Manager::~Manager() {}
}
