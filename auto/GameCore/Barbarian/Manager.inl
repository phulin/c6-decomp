#pragma once
#include "GameCore/Barbarian/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Barbarian/Instance.inl"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Barbarian/Manager.inl"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Barbarian {
inline GameCore::Barbarian::Instance * Manager::GetTribe(int index) {
    return EditTribe(index);
}
}
namespace GameCore::Barbarian {
inline const TribeInstanceVector & Manager::GetTribes() const {
    return m_tribes.get();
}
}
namespace GameCore::Barbarian {
inline const Instance * Manager::GetTribe(int iTribeIndex) const {
    if (iTribeIndex < 0 || iTribeIndex >= int(m_tribes.get().size())) return nullptr;
    return &m_tribes.get()[iTribeIndex];
}
}
namespace GameCore::Barbarian {
inline Instance * Manager::EditTribeByCampLocation(PlotCoord kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    for (auto& tribe : m_tribes.edit())
        if (tribe.GetCampLocation() == kLocation) return &tribe;
    return nullptr;
}
}
namespace GameCore::Barbarian {
inline Instance* Manager::GetTribeByCampLocation(PlotCoord location) {
    return EditTribeByCampLocation(location);
}
}
namespace GameCore::Barbarian {
inline const Instance * Manager::GetRaidingTribe(PlayerTypes player) const {
    for (const auto& tribe : m_tribes.get())
        if (tribe.GetRaidingTarget() == player) return &tribe;
    return nullptr;
}
}
namespace GameCore::Barbarian {
inline const Instance * Manager::GetAttackingTribe(PlayerTypes player) const {
    for (const auto& tribe : m_tribes.get())
        if (tribe.GetAttackTarget() == player) return &tribe;
    return nullptr;
}
}
namespace GameCore::Barbarian {
inline const bool Manager::IsPlotBarbarianCamp(const Map::Plot::Instance * pkPlot) const {
    return pkPlot && pkPlot->GetImprovementType() == m_campImprovement.get();
}
}
namespace GameCore::Barbarian {
inline void Manager::OnGameStarted() {
    InitializeCampEvaluators();
    if (GetClansManager().IsActive()) EditClansManager().OnGameStarted();
}
}
namespace GameCore::Barbarian {
inline void Manager::InitializePostLoad() {
    if (GetClansManager().IsActive()) EditClansManager().InitializePostLoad();
}
}
namespace GameCore::Barbarian {
inline void Manager::OnPillage(const Unit::Instance * unit, ImprovementTypes improvement, BuildingTypes bulding, DistrictTypes district, int plotIndex) {
    if (unit && unit->GetOwner() == m_player->GetID() && unit->GetBarbarianTribeIndex() >= 0)
        m_tribes.edit()[unit->GetBarbarianTribeIndex()].m_raidingScore += 5;
}
}
inline const GameCore::Barbarian::ClansManager & GameCore::Barbarian::Manager::GetClansManager() const {
    return m_kClansManager.get();
}
