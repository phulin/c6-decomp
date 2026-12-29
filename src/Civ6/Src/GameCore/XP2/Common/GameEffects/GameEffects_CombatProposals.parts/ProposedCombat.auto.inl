#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CaptureCombat.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
