#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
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
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
namespace GameCore::GameSummary {
inline GameCore::GameSummary::Repository & Instance::EditRepository() {
    return m_Repository;
}
}
namespace GameCore::GameSummary {
inline void Instance::Listen(GameCore::Message::Handle handle) {
    m_SignalHandles.push_back(std::move(handle));
}
}
namespace GameCore::GameSummary {
inline void Instance::OnCityRazed(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    if (m_pkParent && city)
        m_OldRepository.AddValueToDataSet(m_TotalCitiesDestroyedDataSet, uint(previousOwner), m_pkParent->GetCurrentGameTurn(), 1);
}
}
namespace GameCore::GameSummary {
inline void Instance::OnReligionFounded(GameCore::PlayerTypes player, GameCore::ReligionTypes religionType) {
    if (m_pkParent)
        m_OldRepository.AddValueToDataSet(m_TotalReligionsFoundedDataSet, uint(player), m_pkParent->GetCurrentGameTurn(), 1);
}
}
namespace GameCore::GameSummary {
inline void Instance::OnPantheonFounded(GameCore::PlayerTypes player, GameCore::BeliefTypes belief) {
    if (m_pkParent)
        m_OldRepository.AddValueToDataSet(m_TotalPantheonsFoundedDataSet, uint(player), m_pkParent->GetCurrentGameTurn(), 1);
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetCulture() const {
    return m_CultureDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalGold() const {
    return m_TotalGoldDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesBuilt() const {
    return m_TotalCitiesBuiltDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalDistrictsBuilt() const {
    return m_TotalDistrictsBuiltDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWondersBuilt() const {
    return m_TotalWondersBuiltDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalBuildingsBuilt() const {
    return m_TotalBuildingsBuiltDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesCaptured() const {
    return m_TotalCitiesCapturedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesLost() const {
    return m_TotalCitiesLostDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCitiesDestroyed() const {
    return m_TotalCitiesDestroyedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWarsDeclared() const {
    return m_TotalWarsDeclaredDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWarsAgainstPlayer() const {
    return m_TotalWarsAgainstPlayerDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalWarsWon() const {
    return m_TotalWarsWonDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalCombats() const {
    return m_TotalCombatsDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalUnitsDestroyed() const {
    return m_TotalUnitsDestroyedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalPlayerUnitsDestroyed() const {
    return m_TotalPlayerUnitsDestroyedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalReligionsFounded() const {
    return m_TotalReligionsFoundedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetTotalPantheonsFounded() const {
    return m_TotalPantheonsFoundedDataSet;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::DataSetType Instance::GetDataSetGreatPeopleEarned() const {
    return m_GreatPeopleEarnedDataSet;
}
}
namespace GameCore::GameSummary {
inline const GameCore::Shared::GameSummaryRepository & Instance::GetOldRepository() const {
    return m_OldRepository;
}
}
namespace GameCore::GameSummary {
inline GameCore::GameSummary::Repository & Instance::GetRepository() {
    return m_Repository;
}
}
namespace GameCore::GameSummary {
inline Instance::~Instance() = default;
}
