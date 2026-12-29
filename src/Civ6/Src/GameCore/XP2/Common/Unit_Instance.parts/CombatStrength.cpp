#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "au/GameCore/Unit/CombatStrength.cpp.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c285d0
int Instance::GetCombat(bool bIgnoreEmbarked) const {
    const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
    const GameCore::Definition::Unit* pkDefinition = GetDefinition();
    int iCombatStrength = 0;
    if (pkDefinition) iCombatStrength = pkDefinition->GetCombat();
    if (pkDefinition && pkDefinition->IsUseMaxMeleeTrainedStrength()) {
        if (Context::Globals::GetPlayer(GetOwner()).GetStats().GetMaxMeleeStrengthTrained() > iCombatStrength) {
            iCombatStrength = Context::Globals::GetPlayer(GetOwner()).GetStats().GetMaxMeleeStrengthTrained();
        }
    }
    if (!bIgnoreEmbarked && IsEmbarked() && !GetCombatModifiers().CanFightWhileEmbarked() &&
        GetFormationClass() != FormationClassTypes::FORMATION_CLASS_CIVILIAN &&
        GetFormationClass() != FormationClassTypes::FORMATION_CLASS_SUPPORT && !GetHero().IsHero()) {
        const GameCore::EraTypes ePlayerEra = Context::Globals::GetPlayer(GetOwner()).GetEra();
        if (ePlayerEra != static_cast<GameCore::EraTypes>(-1)) {
            iCombatStrength = Definitions::GetEraDefinitions().At(static_cast<uint>(ePlayerEra))->GetEmbarkedUnitStrength();
        }
    }
    int iModifier = GetCombatModifiers().GetCombatStrengthModifier();
    if (iModifier < 0) iModifier = 0;
    iCombatStrength += iModifier;
    if (iCombatStrength > 0) {
        if (GetMilitaryFormation() == MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
            int iCorpsModifier = Context::Globals::GetParameters()->COMBAT_CORPS_STRENGTH_MODIFIER();
            iCorpsModifier += kPlayer.GetUnits().GetModifiedArmyCorpsStrength(GetDomain() != DomainTypes::DOMAIN_SEA, true);
            iCombatStrength += iCorpsModifier;
        } else if (GetMilitaryFormation() == MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
            int iArmyModifier = Context::Globals::GetParameters()->COMBAT_ARMY_STRENGTH_MODIFIER();
            iArmyModifier += kPlayer.GetUnits().GetModifiedArmyCorpsStrength(GetDomain() != DomainTypes::DOMAIN_SEA, false);
            iCombatStrength += iArmyModifier;
        }
    }
    if (iCombatStrength > 0) iCombatStrength += GetEraStrengthModifier();
    return iCombatStrength;
}

// Linux XP2 RVA 0x2c287f0
int Instance::GetRangedCombat() const {
    const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
    const GameCore::Definition::Unit* pkDefinition = GetDefinition();
    int iModifier = GetCombatModifiers().GetRangedStrengthModifier();
    int iRangedStrength = 0;
    if (pkDefinition) iRangedStrength = pkDefinition->GetRangedCombat();
    if (iModifier < 0) iModifier = 0;
    iRangedStrength += iModifier;
    if (iRangedStrength > 0) {
        if (GetMilitaryFormation() == MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
            int iCorpsModifier = Context::Globals::GetParameters()->COMBAT_CORPS_STRENGTH_MODIFIER();
            iCorpsModifier += kPlayer.GetUnits().GetModifiedArmyCorpsStrength(GetDomain() != DomainTypes::DOMAIN_SEA, true);
            iRangedStrength += iCorpsModifier;
        } else if (GetMilitaryFormation() == MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
            int iArmyModifier = Context::Globals::GetParameters()->COMBAT_ARMY_STRENGTH_MODIFIER();
            iArmyModifier += kPlayer.GetUnits().GetModifiedArmyCorpsStrength(GetDomain() != DomainTypes::DOMAIN_SEA, false);
            iRangedStrength += iArmyModifier;
        }
    }
    if (iRangedStrength > 0) iRangedStrength += GetEraStrengthModifier();
    return iRangedStrength;
}

// Linux XP2 RVA 0x2c288d0
int Instance::GetBombardCombat() const {
    const GameCore::Definition::Unit* pkDefinition = GetDefinition();
    int iBombardStrength = 0;
    if (pkDefinition) iBombardStrength = pkDefinition->GetBombard();
    int iModifier = GetCombatModifiers().GetBombardStrengthModifier();
    if (iModifier < 0) iModifier = 0;
    iBombardStrength += iModifier;
    if (iBombardStrength > 0) {
        if (GetMilitaryFormation() == MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
            int iCorpsModifier = Context::Globals::GetParameters()->COMBAT_CORPS_STRENGTH_MODIFIER();
            iBombardStrength += iCorpsModifier;
        } else if (GetMilitaryFormation() == MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
            int iArmyModifier = Context::Globals::GetParameters()->COMBAT_ARMY_STRENGTH_MODIFIER();
            iBombardStrength += iArmyModifier;
        }
    }
    if (iBombardStrength > 0) iBombardStrength += GetEraStrengthModifier();
    return iBombardStrength;
}

// Linux XP2 RVA 0x2c28960
int Instance::GetAntiAirCombat() const {
    const GameCore::Definition::Unit* pkDefinition = GetDefinition();
    int iAntiAirStrength = pkDefinition ? pkDefinition->GetAntiAirCombat() : 0;
    if (iAntiAirStrength > 0) {
        if (GetMilitaryFormation() == MilitaryFormationTypes::CORPS_MILITARY_FORMATION) {
            int iCorpsModifier = Context::Globals::GetParameters()->COMBAT_CORPS_ANTIAIR_STRENGTH_MODIFIER();
            iAntiAirStrength += iCorpsModifier;
        } else if (GetMilitaryFormation() == MilitaryFormationTypes::ARMY_MILITARY_FORMATION) {
            int iArmyModifier = Context::Globals::GetParameters()->COMBAT_ARMY_ANTIAIR_STRENGTH_MODIFIER();
            iAntiAirStrength += iArmyModifier;
        }
        int iModifier = GetCombatModifiers().GetAntiAirStrengthModifier();
        if (iModifier < 0) iModifier = 0;
        iAntiAirStrength += iModifier;
    }
    if (iAntiAirStrength > 0) iAntiAirStrength += GetEraStrengthModifier();
    return iAntiAirStrength;
}

} // namespace GameCore::Unit
