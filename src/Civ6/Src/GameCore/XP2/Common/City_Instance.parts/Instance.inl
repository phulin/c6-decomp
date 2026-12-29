#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::City {

// Linux XP2 RVA 0x28bdee0
inline GameCore::City::TurnManager & Instance::EditTurnManager() {
    return m_kTurnManager;
}

// Linux XP2 RVA 0x1fe5be0
inline const GameCore::City::CulturalIdentity & Instance::GetCulturalIdentity() const {
    return m_kCulturalIdentity;
}

// Linux XP2 RVA 0x1fe4890
inline BuildQueue& Instance::EditBuildQueue() {
    return m_kBuildQueue.edit();
}

// Linux XP2 RVA 0x241f750
inline Combat& Instance::EditCombat() {
    return m_kCombat.edit();
}

// Linux XP2 RVA 0x241f8b0
inline Culture& Instance::EditCulture() {
    return m_kCulture.edit();
}

// Linux XP2 RVA 0x241f9a0
inline Growth& Instance::EditGrowth() {
    return m_kGrowth.edit();
}

// Linux XP2 RVA 0x241fea0
inline Gold& Instance::EditGold() {
    return m_kGold.edit();
}

// Linux XP2 RVA 0x241ff00
inline Buildings& Instance::EditBuildings() {
    return m_kBuildings.edit();
}

// Linux XP2 RVA 0x24200c0
inline Districts& Instance::EditDistricts() {
    return m_kDistricts.edit();
}

// Linux XP2 RVA 0x2420350
inline Data::TypedVariantMap& Instance::EditDynamicProperties() {
    return m_kProperties.edit();
}

// Linux XP2 RVA 0x2420430
inline Religion& Instance::EditReligion() {
    return m_kReligion.edit();
}

// Linux XP2 RVA 0x2420510
inline Trade& Instance::EditTrade() { return m_kTrade.edit(); }

// Linux XP2 RVA 0x24222e0
inline Resources& Instance::EditResources() {
    return m_kResources.edit();
}

// Linux XP2 RVA 0x242b310
inline Power& Instance::EditPower() {
    return m_kPower.edit();
}

// Linux XP2 RVA 0x2819910
inline Citizens& Instance::EditCitizens() {
    return m_kCitizens.edit();
}

// Linux XP2 RVA 0x1fcd170
inline const GameCore::AI::CityBuild & Instance::GetCityBuildAI() const {
    return *m_pCityBuildAI;
}

} // namespace GameCore::City
