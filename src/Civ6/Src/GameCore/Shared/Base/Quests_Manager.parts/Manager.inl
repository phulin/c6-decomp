#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::Quests {

// Linux XP2 RVA 0x2c958b0
inline eastl::vector<QuestData, eastl::allocator>& Manager::GetCurrentQuestData() {
    return m_vCurrentQuestData.edit();
}

} // namespace GameCore::Quests
