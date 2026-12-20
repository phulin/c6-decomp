#include "GameEffects/DatabaseUtility.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasMostWMDCityHits.hpp"
#include "GameEffects/Requirements/PlayerIsDifferentSecretSociety.hpp"
#include "GameEffects/Requirements/PlayerIsSameSecretSociety.hpp"
#include "GameEffects/Requirements/PlayerNukeLover.hpp"
#include "GameEffects/Requirements/TeamHasMostWMDCityHits.hpp"
#include "GameEffects/Validation.hpp"
#include "Localization/String.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x23cc4c0
const char * DatabaseUtility::GetAllianceModifiersSingleLevelSql() {
    return "SELECT ModifierId from AllianceEffects where AllianceType = ? AND LevelRequirement = ? ORDER "
        "BY ModifierId;";
}

// Linux XP2 RVA 0x23cc4d0
const char * DatabaseUtility::GetAllianceModifiersSql() {
    return "SELECT ModifierId from AllianceEffects where AllianceType = ? AND LevelRequirement <= ? ORDER "
        "BY ModifierId;";
}

// Linux XP2 RVA 0x23cc4e0
const char * DatabaseUtility::GetBuildingModifiersSql() {
    return "SELECT ModifierId from BuildingModifiers where BuildingType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc4f0
const char * DatabaseUtility::GetCivicModifiersSql() {
    return "SELECT ModifierId from CivicModifiers where CivicType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc500
const char * DatabaseUtility::GetDistrictModifiersSql() {
    return "SELECT ModifierId from DistrictModifiers where DistrictType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc510
const char * DatabaseUtility::GetGameModifiersSql() {
    return "SELECT ModifierId from GameModifiers ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc520
const char * DatabaseUtility::GetImprovementModifiersSql() {
    return "SELECT ModifierId from ImprovementModifiers where ImprovementType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc530
const char * DatabaseUtility::GetPlayerTraitModifiersSql() {
    return "WITH RECURSIVE Leader_Tree(leaderName) AS ( \tVALUES(?) UNION \tSELECT InheritFrom FROM Leaders, "
        "Leader_Tree WHERE Leaders.LeaderType = Leader_Tree.leaderName \t) SELECT "
        "TraitModifiers.ModifierId FROM TraitModifiers LEFT JOIN LeaderTraits ON LeaderTraits.TraitType "
        "= TraitModifiers.TraitType LEFT JOIN CivilizationTraits ON CivilizationTraits.TraitType = "
        "TraitModifiers.TraitType WHERE LeaderTraits.LeaderType IN Leader_Tree OR "
        "CivilizationTraits.CivilizationType = ? ORDER BY TraitModifiers.ModifierId";
}

// Linux XP2 RVA 0x23cc540
const char * DatabaseUtility::GetProjectModifiersSql() {
    return "SELECT ModifierId from ProjectCompletionModifiers where ProjectType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc550
const char * DatabaseUtility::GetAgendaTraitModifiersSql() {
    return "SELECT TraitModifiers.ModifierId FROM TraitModifiers LEFT JOIN AgendaTraits ON "
        "AgendaTraits.TraitType = TraitModifiers.TraitType WHERE AgendaTraits.AgendaType = ? ORDER BY "
        "TraitModifiers.ModifierId";
}

// Linux XP2 RVA 0x23cc560
const char * DatabaseUtility::GetPolicyModifiersSql() {
    return "SELECT ModifierId from PolicyModifiers where PolicyType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc570
const char * DatabaseUtility::GetGovernmentModifiersSql() {
    return "SELECT ModifierId from GovernmentModifiers where GovernmentType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc580
const char * DatabaseUtility::GetBeliefModifiersSql() {
    return "SELECT ModifierId from BeliefModifiers where BeliefType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc590
const char * DatabaseUtility::GetTechModifiersSql() {
    return "SELECT ModifierId from TechnologyModifiers where TechnologyType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc5a0
const char * DatabaseUtility::GetUnitAbilityModifiersSql() {
    return "SELECT ModifierId from UnitAbilityModifiers where UnitAbilityType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc5b0
const char * DatabaseUtility::GetUnitAbilityModifiersForUnitSql() {
    return "SELECT ModifierId FROM UnitAbilityModifiers Mods INNER JOIN UnitAbilities Abilities ON "
        "Abilities.UnitAbilityType = Mods.UnitAbilityType INNER JOIN TypeTags AbilityTags ON "
        "Abilities.UnitAbilityType = AbilityTags.Type WHERE Abilities.Inactive = 0 AND AbilityTags.Tag "
        "IN ( SELECT Tag FROM TypeTags UnitTags WHERE UnitTags.Type = ? );";
}

// Linux XP2 RVA 0x23cc5c0
const char * DatabaseUtility::GetUnitPromotionModifiersSql() {
    return "SELECT ModifierId from UnitPromotionModifiers where UnitPromotionType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc5d0
const char * DatabaseUtility::GetGoodyHutSql() {
    return "SELECT ModifierId from GoodyHutSubTypes where SubTypeGoodyHut = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc5e0
const char * DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql() {
    return "SELECT ModifierId from GreatPersonIndividualBirthModifiers where GreatPersonIndividualType = ? "
        "ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc5f0
const char * DatabaseUtility::GetGreatPersonIndividualActionModifiersSql() {
    return "SELECT ModifierId from GreatPersonIndividualActionModifiers where GreatPersonIndividualType = "
        "? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc600
const char * DatabaseUtility::GetGreatPersonIndividualActionModifiersWithTargetSql() {
    return "SELECT ModifierId, AttachmentTargetType from GreatPersonIndividualActionModifiers where "
        "GreatPersonIndividualType = ? AND AttachmentTargetType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc610
const char * DatabaseUtility::GetProjectCompletionModifiersSql() {
    return "SELECT ModifierId from ProjectCompletionModifiers where ProjectType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc620
const char * DatabaseUtility::GetGovernorModifiersSql() {
    return "SELECT ModifierId FROM GovernorPromotionModifiers gpm inner join GovernorPromotions gp on "
        "gpm.GovernorPromotionType = gp.GovernorPromotionType inner join GovernorPromotionSets gps on "
        "gp.GovernorPromotionType = gps.GovernorPromotion where gps.GovernorType = ? and gp.BaseAbility "
        "= 1";
}

// Linux XP2 RVA 0x23cc630
const char * DatabaseUtility::GetGovernorPromotionsModifiersSql() {
    return "SELECT ModifierId from GovernorPromotionModifiers where GovernorPromotionType = ? ORDER BY "
        "ModifierId;";
}

// Linux XP2 RVA 0x23cc640
const char * DatabaseUtility::GetCommemorationModifiersSql() {
    return "SELECT ModifierId from CommemorationModifiers where CommemorationType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc650
const char * DatabaseUtility::GetComplimentModifiersSql() {
    return "SELECT ModifierId from ComplimentModifiers where CommemorationType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc660
const char * DatabaseUtility::GetCongressResolutionModifiersSql() {
    return "SELECT ModifierId from ResolutionEffects where ResolutionType = ? AND WhichEffect = ? ORDER BY "
        "ModifierId;";
}

// Linux XP2 RVA 0x23cc670
const char * DatabaseUtility::GetGreatWorkModifiersSql() {
    return "SELECT ModifierId from GreatWorkModifiers where GreatWorkType = ? ORDER BY ModifierId;";
}

} // namespace GameEffects
