#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Instance.hpp"

// Linux XP2 RVA 0x242ab40
GameEffects::ProposedCombat::PostCombatYield::PostCombatYield(
    GameCore::YieldTypes eYield, int iPercentDefeatedStrength,
    int iOnlyWhenDefeatedEarlierEraUnit, int iReligiousCombat)
    : m_eYield(eYield),
      m_iPercentDefeatedStrength(iPercentDefeatedStrength),
      m_bOnlyWhenDefeatedEarlierEraUnit(iOnlyWhenDefeatedEarlierEraUnit),
      m_bReligiousCombat(iReligiousCombat) {}

// Linux XP2 RVA 0x23ca920
GameEffects::ProposedCombat::ProposedCombat(
    const GameCore::Unit::Instance *attacker,
    const GameCore::Unit::Instance *defender,
    const GameCore::Map::Plot::Instance *plot,
    GameCore::CombatTypes combatType)
    : AttackingUnit(attacker),
      AttackingDistrict(nullptr),
      DefendingUnit(defender),
      DefendingDistrict(nullptr),
      Plot(plot),
      CombatType(combatType),
      AttackerStrengthModifier(0),
      DefenderStrengthModifier(0),
      bCanCaptureCombatUnits(false),
      eCaptureUnitType(static_cast<GameCore::UnitTypes>(-1)) {}

// Linux XP2 RVA 0x23ca990
GameEffects::ProposedCombat::ProposedCombat(
    const GameCore::District::Instance *attacker,
    const GameCore::Unit::Instance *defender,
    const GameCore::Map::Plot::Instance *plot,
    GameCore::CombatTypes combatType)
    : AttackingUnit(nullptr),
      AttackingDistrict(attacker),
      DefendingUnit(defender),
      DefendingDistrict(nullptr),
      Plot(plot),
      CombatType(combatType),
      AttackerStrengthModifier(0),
      DefenderStrengthModifier(0),
      bCanCaptureCombatUnits(false),
      eCaptureUnitType(static_cast<GameCore::UnitTypes>(-1)) {}

// Linux XP2 RVA 0x23caa00
GameEffects::ProposedCombat::ProposedCombat(
    const GameCore::Unit::Instance *attacker,
    const GameCore::District::Instance *defender,
    const GameCore::Map::Plot::Instance *plot,
    GameCore::CombatTypes combatType)
    : AttackingUnit(attacker),
      AttackingDistrict(nullptr),
      DefendingUnit(nullptr),
      DefendingDistrict(defender),
      Plot(plot),
      CombatType(combatType),
      AttackerStrengthModifier(0),
      DefenderStrengthModifier(0),
      bCanCaptureCombatUnits(false),
      eCaptureUnitType(static_cast<GameCore::UnitTypes>(-1)) {}

// Linux XP2 RVA 0x23caa70
GameEffects::ProposedCombat::ProposedCombat(
    const GameCore::Unit::Instance *attacker,
    const GameCore::Map::Plot::Instance *plot)
    : AttackingUnit(attacker),
      AttackingDistrict(nullptr),
      DefendingUnit(nullptr),
      DefendingDistrict(nullptr),
      Plot(plot),
      CombatType(static_cast<GameCore::CombatTypes>(0x61c414a2)),
      AttackerStrengthModifier(0),
      DefenderStrengthModifier(0),
      bCanCaptureCombatUnits(false),
      eCaptureUnitType(static_cast<GameCore::UnitTypes>(-1)) {}

// Linux XP2 RVA 0x23caae0
void GameEffects::ProposedCombat::AdjustOpponentStrengthModifier(
    GameCore::PlayerTypes ePlayer, int strength) {
    if (PlayerIsAttacking(ePlayer)) {
        DefenderStrengthModifier += strength;
    } else {
        AttackerStrengthModifier += strength;
    }
}

// Linux XP2 RVA 0x23508b0
void GameEffects::ProposedCombat::AdjustPlayerStrengthModifier(
    GameCore::PlayerTypes ePlayer, int strength) {
    if (PlayerIsAttacking(ePlayer)) {
        AttackerStrengthModifier += strength;
    } else {
        DefenderStrengthModifier += strength;
    }
}

// Linux XP2 RVA 0x236d660
bool GameEffects::ProposedCombat::PlayerIsAttacking(
    GameCore::PlayerTypes ePlayer) const {
    if (AttackingUnit != nullptr && AttackingUnit->GetOwner() == ePlayer) {
        return true;
    }
    return AttackingDistrict != nullptr && AttackingDistrict->GetOwner() == ePlayer;
}

// Linux XP2 RVA 0x2343720
bool GameEffects::ProposedCombat::HasUnit(GameCore::Player::UnitID unitId) const {
    if (AttackingUnit != nullptr && AttackingUnit->GetComponentID() == unitId) {
        return true;
    }
    return DefendingUnit != nullptr && DefendingUnit->GetComponentID() == unitId;
}

// Linux XP2 RVA 0x23416d0
bool GameEffects::ProposedCombat::HasPlayer(GameCore::PlayerTypes ePlayer) const {
    if (AttackingUnit != nullptr && AttackingUnit->GetOwner() == ePlayer) {
        return true;
    }
    if (AttackingDistrict != nullptr && AttackingDistrict->GetOwner() == ePlayer) {
        return true;
    }
    if (DefendingUnit != nullptr && DefendingUnit->GetOwner() == ePlayer) {
        return true;
    }
    return DefendingDistrict != nullptr && DefendingDistrict->GetOwner() == ePlayer;
}

// Linux XP2 RVA 0x2428f00
void GameEffects::ProposedCombat::SetCaptureCombatUnits(bool CanCapture) {
    this->bCanCaptureCombatUnits = CanCapture;
}

// Linux XP2 RVA 0x28e0600
bool GameEffects::ProposedCombat::CanCaptureCombatUnits() const {
    return bCanCaptureCombatUnits;
}

// Linux XP2 RVA 0x28e0990
GameCore::UnitTypes GameEffects::ProposedCombat::GetCaptureUnitType() const { return eCaptureUnitType; }

// Linux XP2 RVA 0x2428f10
void GameEffects::ProposedCombat::SetCaptureUnitType(GameCore::UnitTypes value) { this->eCaptureUnitType = value; }

// Linux XP2 RVA 0x23b4d70
GameCore::CombatVersusTypes GameEffects::ProposedCombat::GetVersusType() const {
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

// Linux XP2 RVA 0x23cab00
const GameEffects::ProposedCombat::PostCombatYieldList &
GameEffects::ProposedCombat::GetPostCombatYields(GameCore::PlayerTypes ePlayer) const {
    return PlayerIsAttacking(ePlayer) ? AttackerPostCombatYields : DefenderPostCombatYields;
}

// Linux XP2 RVA 0x23cab20
void GameEffects::ProposedCombat::AddPostCombatYield(
    GameCore::PlayerTypes ePlayer, GameCore::YieldTypes eYield,
    int iPercentDefeatedStrength, bool bOnlyWhenDefeatedEarlierEraUnit,
    bool bReligiousCombat) {
    if (PlayerIsAttacking(ePlayer)) {
        AttackerPostCombatYields.push_back(PostCombatYield(
            eYield, iPercentDefeatedStrength, bOnlyWhenDefeatedEarlierEraUnit,
            bReligiousCombat));
    } else {
        DefenderPostCombatYields.push_back(PostCombatYield(
            eYield, iPercentDefeatedStrength, bOnlyWhenDefeatedEarlierEraUnit,
            bReligiousCombat));
    }
}
