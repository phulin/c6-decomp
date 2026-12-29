#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
namespace GameCore::Quests {
inline void Manager::UnsubscribeFromSignals() {
    if (Context::Globals::GetContext()->GetWorldBuilder().IsActive()) return;
    EditParent();
    m_onPlayersMet.Unsubscribe();
    m_onPlayerChangeEra.Unsubscribe();
    m_onGameEraChanged.Unsubscribe();
}
}
namespace GameCore::Quests {
inline int Manager::CountActiveQuestsFromPlayer(PlayerTypes eActor, PlayerTypes eFromPlayer) const {
    int count = 0;
    for (const auto& q : m_vCurrentQuestData.get())
        if (q.m_eState == QuestStates::ACTIVE && q.m_eActor == eActor && q.m_eClient == eFromPlayer)
            ++count;
    return count;
}
}
