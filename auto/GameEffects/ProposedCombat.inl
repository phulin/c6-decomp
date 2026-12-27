#pragma once
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/CaptureCombat.inl"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Instance.hpp"
inline bool GameEffects::ProposedCombat::HasUnit(GameCore::Player::UnitID unitId) const {
    if (AttackingUnit != nullptr && AttackingUnit->GetComponentID() == unitId) {
        return true;
    }
    return DefendingUnit != nullptr && DefendingUnit->GetComponentID() == unitId;
}
inline void GameEffects::ProposedCombat::SetCaptureCombatUnits(bool CanCapture) {
    this->bCanCaptureCombatUnits = CanCapture;
}
inline GameCore::UnitTypes GameEffects::ProposedCombat::GetCaptureUnitType() const { return eCaptureUnitType; }
inline void GameEffects::ProposedCombat::SetCaptureUnitType(GameCore::UnitTypes value) { this->eCaptureUnitType = value; }
inline GameCore::CombatVersusTypes GameEffects::ProposedCombat::GetVersusType() const {
    if (AttackingUnit != nullptr) {
        if (DefendingDistrict != nullptr) {
            return GameCore::CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT;
        }
        return DefendingUnit != nullptr
                   ? GameCore::CombatVersusTypes::COMBAT_UNIT_VS_UNIT
                   : GameCore::CombatVersusTypes::COMBAT_UNIT_VS_LOCATION;
    }
    if (AttackingDistrict == nullptr) {
        return GameCore::CombatVersusTypes::COMBAT_VS_UNKNOWN;
    }
    if (DefendingDistrict != nullptr) {
        return GameCore::CombatVersusTypes::COMBAT_DISTRICT_VS_DISTRICT;
    }
    return DefendingUnit != nullptr
               ? GameCore::CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT
               : GameCore::CombatVersusTypes::COMBAT_DISTRICT_VS_LOCATION;
}
