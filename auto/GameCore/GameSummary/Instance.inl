#pragma once
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Configuration/Map/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
namespace GameCore::GameSummary {
inline void Instance::OnCityBuilt(GameCore::City::Instance * city) {
    const uint turn = m_pkParent->GetCurrentGameTurn();
    if (m_pkParent && city && turn == city->GetTurnCityFounded())
        m_OldRepository.AddValueToDataSet(m_TotalCitiesBuiltDataSet, uint(city->GetOwner()), turn, 1);
}
}
namespace GameCore::GameSummary {
inline void Instance::OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * city) {
    if (m_pkParent && city)
        m_OldRepository.AddValueToDataSet(m_TotalCitiesLostDataSet, uint(city->GetOwner()), m_pkParent->GetCurrentGameTurn(), -1);
}
}
namespace GameCore::GameSummary {
inline void Instance::OnGreatPersonCreated(GameCore::Unit::Instance * greatPerson, GameCore::GreatPersonIndividualTypes individualType) {
    if (m_pkParent && greatPerson)
        m_OldRepository.AddValueToDataSet(m_GreatPeopleEarnedDataSet, uint(greatPerson->GetOwner()), m_pkParent->GetCurrentGameTurn(), 1);
}
}
namespace GameCore::GameSummary {
inline void Instance::OnGovernorAppointed(const GameCore::Governor::Instance * governor) {
    if (m_pkParent && governor)
        m_OldRepository.AddValueToDataSet(m_TotalGovernorsDataSet, uint(governor->GetOwner()), m_pkParent->GetCurrentGameTurn(), 1);
}
}
namespace GameCore::GameSummary {
inline void Instance::OnGovernorPromoted(const GameCore::Governor::Instance * governor, GameCore::GovernorPromotionTypes ePromotion) {
    if (m_pkParent && governor)
        m_OldRepository.AddValueToDataSet(m_TotalGovernorTitlesDataSet, uint(governor->GetOwner()), m_pkParent->GetCurrentGameTurn(), 1);
}
}
