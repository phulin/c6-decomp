#pragma once
#include "GameCore/Quests/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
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
