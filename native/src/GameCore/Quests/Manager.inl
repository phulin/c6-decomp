#pragma once

#include "GameCore/Quests/Manager.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Quests {

// Linux XP2 RVA 0x2c958b0
inline eastl::vector<QuestData, eastl::allocator>& Manager::GetCurrentQuestData() {
    return m_vCurrentQuestData.edit();
}

} // namespace GameCore::Quests
