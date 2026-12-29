#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
namespace GameCore::Game {
inline void GreatPeople::UnsubscribeFromSignals() {
    m_onGreatPersonPointsChanged.Unsubscribe();
    m_onGameEraChanged.Unsubscribe();
    m_onPlayerChangeEra.Unsubscribe();
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
namespace GameCore::Game {
inline GreatPeople::TimelineEntry * GreatPeople::EditAvailablePerson(GameCore::GreatPersonIndividualTypes eIndividual) {
    for (TimelineEntry & kTimelineEntry : m_vPresentTimeline.edit()) {
        if (kTimelineEntry.m_eIndividual == eIndividual) return &kTimelineEntry;
    }
    return nullptr;
}
}
namespace GameCore::Game {
inline int GreatPeople::CountPeopleReceivedByPlayer(GameCore::EraTypes eEraFilter,
                                             GameCore::PlayerTypes eRecipient) const {
    int iCount = 0;
    for (const TimelineEntry & kTimelineEntry : m_vPastTimeline.get()) {
        if ((eEraFilter == GameCore::EraTypes::NO_ERA || kTimelineEntry.m_eEra == eEraFilter) &&
            kTimelineEntry.m_eClaimant == eRecipient)
            ++iCount;
    }
    return iCount;
}
}
