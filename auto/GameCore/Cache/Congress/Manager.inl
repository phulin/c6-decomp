#pragma once
#include "GameCore/Cache/Congress/Manager.hpp"
#include "FixedPointT.inl"
#include "GameCore/Congress/Policy.inl"
#include "CoreComponentContainer.inl"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/Cache/Game/Functions.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/Congress/Discussion.inl"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Congress/Resolution.inl"
#include "GameCore/Definition/Resolution.inl"
#include "GameCore/Definition/ResolutionCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Diplomacy/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Types/StaticArray.inl"
#include "Types/Vector.inl"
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
