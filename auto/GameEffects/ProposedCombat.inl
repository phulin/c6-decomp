#pragma once
#include "GameEffects/ProposedCombat.hpp"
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
