#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Instance.hpp"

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
