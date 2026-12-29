#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fcd0f0
inline const GameCore::Player::Trade & Instance::GetTrade() const {
    return *m_pkTrade;
}

// Linux XP2 RVA 0x1fd02a0
inline GameCore::Player::Signals & Instance::GetSignals() {
    return *m_pkPlayerSignals.get();
}

// Linux XP2 RVA 0x2907230
inline GameCore::Player::Scoring & Instance::EditScoring() {
    return *m_pkScoring;
}

// Linux XP2 RVA 0x1fccde0
inline GameCore::AI::BehaviorTree::Manager & Instance::GetBehaviorTreeManager() {
    return *m_pkBehaviorMonitor;
}

// Linux XP2 RVA 0x1fcc8d0
inline GameCore::AI::GrandStrategic & Instance::GetGrandStrategicAI() {
    return *m_pkGrandStrategicAI;
}

// Linux XP2 RVA 0x1fcca90
inline GameCore::AI::Control::Manager & Instance::GetAiControlManager() {
    return *m_pkAiControlManager;
}

// Linux XP2 RVA 0x2421870
inline ::Data::TypedVariantMap& Instance::EditDynamicProperties() {
    return m_kProperties.edit();
}

// Linux XP2 RVA 0x1fe58f0
inline const GameCore::AI::Control::Manager & Instance::GetAiControlManager() const {
    return *m_pkAiControlManager;
}

// Linux XP2 RVA 0x21269d0
inline const GameCore::AI::InfluenceMap & Instance::GetInfluenceMap() const {
    return *m_pkInfluenceMap;
}

// Linux XP2 RVA 0x1fcccd0
inline const GameCore::Player::Districts & Instance::GetDistricts() const {
    return *m_pkDistricts;
}

// Linux XP2 RVA 0x1fccc70
inline const GameCore::Player::Units & Instance::GetUnits() const {
    return *m_pkUnits;
}

// Linux XP2 RVA 0x1fccc20
inline const GameCore::Player::Cities & Instance::GetCities() const {
    return *m_pkCities;
}

// Linux XP2 RVA 0x27a30a0
inline const GameCore::Player::NameManager & Instance::GetNameManager() const {
    return *m_pkNameManager;
}

// Linux XP2 RVA 0x1fe5110
inline const GameCore::AI::Diplomatic & Instance::GetDiplomaticAI() const {
    return *m_pkDiplomaticAi;
}

// Linux XP2 RVA 0x1fe5670
inline const GameCore::Player::Diplomacy & Instance::GetDiplomacy() const {
    return *m_pkDiplomacy;
}

// Linux XP2 RVA 0x1fcd110
inline const GameCore::Player::Techs & Instance::GetTechs() const {
    return *m_pkTechs;
}

// Linux XP2 RVA 0x2189e70
inline GameCore::Player::Techs & Instance::EditTechs() {
    return *m_pkTechs;
}

// Linux XP2 RVA 0x1fcd150
inline const GameCore::AI::Targets & Instance::GetTargets() const {
    return *m_pkTargetingAI;
}

// Linux XP2 RVA 0x2020570
inline GameCore::AI::Tactical & Instance::GetTacticalAI() {
    return *m_pkTacticalAI;
}

// Linux XP2 RVA 0x20a8cb0
inline GameCore::Player::Cities & Instance::EditCities() {
    return *m_pkCities;
}

// Linux XP2 RVA 0x1fe4d90
inline GameCore::Player::Units & Instance::EditUnits() {
    return *m_pkUnits;
}

// Linux XP2 RVA 0x1fe28b0
inline const GameCore::Player::Culture & Instance::GetCulture() const {
    return *m_pkCulture;
}

// Linux XP2 RVA 0x2020280
inline GameCore::AI::Diplomatic & Instance::GetDiplomaticAI() {
    return *m_pkDiplomaticAi;
}

// Linux XP2 RVA 0x1fe27b0
inline const GameCore::Player::Stats & Instance::GetStats() const {
    return *m_pkStats;
}

// Linux XP2 RVA 0x208ec20
inline const GameCore::Player::Influence & Instance::GetInfluence() const {
    return *m_pkInfluence;
}

// Linux XP2 RVA 0x208ec80
inline GameCore::Player::Influence & Instance::EditInfluence() {
    return *m_pkInfluence;
}

// Linux XP2 RVA 0x24243d0
inline GameCore::Player::Districts & Instance::EditDistricts() {
    return *m_pkDistricts;
}

// Linux XP2 RVA 0x1fceb10
inline GameCore::AI::CultureAi & Instance::GetCultureAI() {
    return *m_pkCultureAi;
}

// Linux XP2 RVA 0x20e0980
inline const GameCore::Player::Improvements & Instance::GetImprovements() const {
    return *m_pkImprovements;
}

// Linux XP2 RVA 0x2421650
inline GameCore::Player::Resources & Instance::EditResources() {
    return *m_pkResources;
}

// Linux XP2 RVA 0x2423e20
inline GameCore::Player::Stats & Instance::EditStats() {
    return *m_pkStats;
}

// Linux XP2 RVA 0x27e3600
inline const GameCore::Player::CulturalIdentity & Instance::GetCulturalIdentity() const {
    return *m_pkCulturalIdentity;
}

// Linux XP2 RVA 0x1fe23c0
inline const GameCore::AI::GrandStrategic & Instance::GetGrandStrategicAI() const {
    return *m_pkGrandStrategicAI;
}

} // namespace GameCore::Player
