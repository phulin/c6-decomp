#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_SimpleModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_SimpleRequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_SimpleRequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasMostWMDCityHits.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsDifferentSecretSociety.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsSameSecretSociety.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerNukeLove.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TeamHasMostWMDCityHits.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementLibrary.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_SimpleRequirementSetDefinition.inl"

namespace GameEffects {

// Linux XP2 RVA 0x232eed0
std::vector<DatabaseUtility::DynamicModifier> DatabaseUtility::GetDynamicModifiers() {
    auto * pDB = GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    std::vector<DynamicModifier> dynamicModifiers;
    const char * szSQL =
        "SELECT ModifierTypes.Hash, CollectionTypes.Hash, EffectTypes.Hash from DynamicModifiers inner "
        "join Types as ModifierTypes on DynamicModifiers.ModifierType = ModifierTypes.Type inner join "
        "Types as CollectionTypes on DynamicModifiers.CollectionType = CollectionTypes.Type inner join "
        "Types as EffectTypes on DynamicModifiers.EffectType = EffectTypes.Type order by "
        "DynamicModifiers.rowid";
    std::unique_ptr<Database::IDatabaseQuery1> pQuery(pDB->Query(szSQL, -1));
    while (pQuery && pQuery->Step()) {
        DynamicModifier dynamicModifier;
        dynamicModifier.ModifierTypeId = pQuery->GetInt(0);
        dynamicModifier.CollectionTypeId = pQuery->GetInt(1);
        dynamicModifier.EffectTypeId = pQuery->GetInt(2);
        dynamicModifiers.push_back(dynamicModifier);
    }
    return dynamicModifiers;
}

// Linux XP2 RVA 0x23cab90
void DatabaseUtility::PopulateModifierDefinitions(Database::IDatabaseConnection1 * pDB,
                                                   ModifierSystem & modifierSystem) {
    std::unique_ptr<Database::IDatabaseQuery1> pModifierQuery(pDB->Query(
        "SELECT M.ModifierId, T.Hash, M.RunOnce, M.Permanent, M.NewOnly, M.Repeatable, "
        "M.OwnerRequirementSetId, M.SubjectRequirementSetId, M.OwnerStackLimit, M.SubjectStackLimit "
        "FROM Types T INNER JOIN Modifiers M ON T.Type = M.ModifierType ORDER BY T.Hash", -1));
    std::unique_ptr<Database::IDatabaseQuery1> pArgumentsQuery(pDB->Query(
        "SELECT Name, Value, Type, Extra, SecondExtra FROM ModifierArguments WHERE ModifierId = ?", -1));
    if (pModifierQuery && pArgumentsQuery) {
        unsigned count = 0;
        while (pModifierQuery->Step()) {
            ModifierId id = StringOrEmpty(pModifierQuery->GetText(0));
            ModifierTypeId typeId = static_cast<ModifierTypeId>(pModifierQuery->GetInt(1));
            bool runOnce = pModifierQuery->GetBool(2);
            bool permanent = pModifierQuery->GetBool(3);
            bool newOnly = pModifierQuery->GetBool(4);
            bool repeatable = pModifierQuery->GetBool(5);
            RequirementSetId ownerRequirementSetId = StringOrEmpty(pModifierQuery->GetText(6));
            RequirementSetId subjectRequirementSetId = StringOrEmpty(pModifierQuery->GetText(7));
            int ownerStackLimit = pModifierQuery->GetInt(8);
            int subjectStackLimit = pModifierQuery->GetInt(9);
            if (!id.empty()) {
                ArgumentList arguments;
                pArgumentsQuery->BindText(1, id.c_str(), -1);
                while (pArgumentsQuery->Step()) {
                    std::string name = StringOrEmpty(pArgumentsQuery->GetText(0));
                    std::string value = StringOrEmpty(pArgumentsQuery->GetText(1));
                    std::string function = StringOrEmpty(pArgumentsQuery->GetText(2));
                    std::string extra = StringOrEmpty(pArgumentsQuery->GetText(3));
                    std::string secondExtra = StringOrEmpty(pArgumentsQuery->GetText(4));
                    arguments.emplace_back(std::move(name), std::move(value), std::move(function),
                                           std::move(extra), std::move(secondExtra));
                }
                pArgumentsQuery->Reset();

                ModifierFlags flags;
                flags.RunOnce = runOnce;
                flags.Permanent = permanent;
                flags.NewOnly = newOnly;
                flags.Repeatable = repeatable;
                ownerStackLimit = ownerStackLimit > 0 ? ownerStackLimit : 0;
                subjectStackLimit = subjectStackLimit > 0 ? subjectStackLimit : 0;
                GameEffects::Memory::Allocator<IModifierDefinition> allocator;
                ModifierDefinitionReference definition = std::allocate_shared<SimpleModifierDefinition>(
                    allocator, std::move(id), typeId, flags, std::move(arguments),
                    std::move(ownerRequirementSetId), std::move(subjectRequirementSetId),
                    static_cast<uint16_t>(ownerStackLimit),
                    static_cast<uint16_t>(subjectStackLimit));
                modifierSystem.AddModifierDefinition(std::move(definition));
                ++count;
            }
        }
        Logging::LoadedModifierDefinitions(count);
        pModifierQuery->Reset();
    } else {
        Logging::ErrorLoadingModifierDefinitions();
    }
}

// Linux XP2 RVA 0x23cb230
void DatabaseUtility::PopulateRequirementDefinitions(Database::IDatabaseConnection1 * pDB,
                                                      RequirementSystem & requirementSystem) {
    std::unique_ptr<Database::IDatabaseQuery1> pQuery(pDB->Query(
        "Select R.RequirementId, T.Hash, R.Inverse, R.Persistent, R.Reverse, R.Triggered, R.Impact, "
        "R.Likeliness, R.ProgressWeight from Types T inner join Requirements R on T.Type = "
        "R.RequirementType order by T.Hash", -1));
    std::unique_ptr<Database::IDatabaseQuery1> pArgumentsQuery(pDB->Query(
        "SELECT Name, Value, Type, Extra, SecondExtra from RequirementArguments where RequirementId = ?", -1));
    if (pQuery && pArgumentsQuery) {
        std::vector<RequirementDefinitionReference> requirements;
        unsigned count = 0;
        while (pQuery->Step()) {
            RequirementId id = StringOrEmpty(pQuery->GetText(0));
            RequirementTypeId typeId = static_cast<RequirementTypeId>(pQuery->GetInt(1));
            bool inverse = pQuery->GetBool(2);
            bool persistent = pQuery->GetBool(3);
            bool reverse = pQuery->GetBool(4);
            bool triggered = pQuery->GetBool(5);
            int impact = pQuery->GetInt(6);
            int likeliness = pQuery->GetInt(7);
            int progressweight = pQuery->GetInt(8);
            if (!id.empty()) {
                ArgumentList arguments;
                pArgumentsQuery->BindText(1, id.c_str(), -1);
                while (pArgumentsQuery->Step()) {
                    std::string name = StringOrEmpty(pArgumentsQuery->GetText(0));
                    std::string value = StringOrEmpty(pArgumentsQuery->GetText(1));
                    std::string function = StringOrEmpty(pArgumentsQuery->GetText(2));
                    std::string extra = StringOrEmpty(pArgumentsQuery->GetText(3));
                    std::string secondExtra = StringOrEmpty(pArgumentsQuery->GetText(4));
                    arguments.emplace_back(std::move(name), std::move(value), std::move(function),
                                           std::move(extra), std::move(secondExtra));
                }
                pArgumentsQuery->Reset();

                GameEffects::Memory::Allocator<SimpleRequirementDefinition> allocator;
                RequirementDefinitionReference definition = std::allocate_shared<SimpleRequirementDefinition>(
                    allocator, std::move(id), typeId, impact, likeliness, progressweight, inverse,
                    persistent, reverse, triggered, std::move(arguments));
                requirements.push_back(std::move(definition));
                ++count;
            }
        }

        std::vector<std::string> aliases;
        for (auto first = requirements.begin(); first != requirements.end(); ++first) {
            aliases.clear();
            auto& a = *first;
            requirementSystem.AddRequirementDefinition(a);
            for (auto next = first + 1; next != requirements.end();) {
                auto& b = *next;
                if (a->Matches(b.get())) {
                    requirementSystem.AddRequirementDefinition(b);
                    Logging::DuplicateRequirementDefinition(a.get(), b.get());
                    aliases.emplace_back(b->GetId());
                    next = requirements.erase(next);
                } else {
                    ++next;
                }
            }
        }
        Logging::LoadedRequirementDefinitions(count);
        pQuery->Reset();
    } else {
        Logging::ErrorLoadingRequirementDefinitions();
    }
}

// Linux XP2 RVA 0x23cba70
void DatabaseUtility::PopulateRequirementSetDefinitions(Database::IDatabaseConnection1 * pDB,
                                                         RequirementSystem & requirementSystem) {
    std::unique_ptr<Database::IDatabaseQuery1> pQuery(pDB->Query(
        "Select RequirementSets.RequirementSetId, Types.Hash from Types inner join RequirementSets on "
        "Types.Type = RequirementSets.RequirementSetType order by Types.Hash", -1));
    std::unique_ptr<Database::IDatabaseQuery1> pRequirementsQuery(pDB->Query(
        "Select RequirementId from RequirementSetRequirements where RequirementSetId = ?", -1));
    if (!pQuery || !pRequirementsQuery) {
        Logging::ErrorLoadingRequirementSetDefinitions();
        return;
    }

    unsigned count = 0;
    while (pQuery->Step()) {
        std::string id = StringOrEmpty(pQuery->GetText(0));
        if (id.empty()) continue;

        std::vector<std::string, GameEffects::Memory::Allocator<std::string>> requirements;
        pRequirementsQuery->BindText(1, id.c_str(), -1);
        while (pRequirementsQuery->Step()) {
            std::string requirement = StringOrEmpty(pRequirementsQuery->GetText(0));
            if (!requirement.empty()) requirements.emplace_back(std::move(requirement));
        }
        pRequirementsQuery->Reset();

        GameEffects::Memory::Allocator<SimpleRequirementDefinition> allocator;
        requirementSystem.AddRequirementSetDefinition(std::move(std::allocate_shared<SimpleRequirementSetDefinition>(
            allocator, std::move(id), static_cast<RequirementSetTypeId>(pQuery->GetInt(1)), std::move(requirements))));
        ++count;
    }
    Logging::LoadedRequirementSetDefinitions(count);
    pQuery->Reset();
}

// Linux XP2 RVA 0x23cbdc0
std::unique_ptr<Database::IDatabaseQuery1> DatabaseUtility::CreateModifierQuery(const char * szQuery) const {
    auto * pDB = GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    std::unique_ptr<Database::IDatabaseQuery1> pQuery(pDB ? pDB->Query(szQuery, -1) : nullptr);
    return pQuery;
}

// Linux XP2 RVA 0x23cbe00
bool DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1 * pQuery,
                                             ModifierDefinitionReferenceList & list) const {
    if (!pQuery) return false;
    std::string modifierId;
    while (pQuery->Step()) {
        modifierId = StringOrEmpty(pQuery->GetText(0));
        if (modifierId.empty()) continue;
        auto definition = m_ModifierSystem.GetModifierDefinition(modifierId);
        if (definition) list.emplace_back(std::move(definition));
    }
    return false;
}

// Linux XP2 RVA 0x23cbfd0
ModifierDefinitionReferenceList DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1 * pQuery) const {
    ModifierDefinitionReferenceList definitions;
    if (pQuery) {
        std::string modifierId;
        while (pQuery->Step()) {
            modifierId = StringOrEmpty(pQuery->GetText(0));
            if (!modifierId.empty()) {
                auto definition = m_ModifierSystem.GetModifierDefinition(modifierId);
                if (definition) definitions.emplace_back(std::move(definition));
            }
        }
        pQuery->Reset();
    }
    return definitions;
}

// Linux XP2 RVA 0x23cc1c0
ModifierDefinitionReferenceList DatabaseUtility::GetModifierDefinitions(const char * modQueryString) const {
    auto * pDB = GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    std::unique_ptr<Database::IDatabaseQuery1> pQuery(pDB->Query(modQueryString, -1));
    if (pQuery) return GetModifierDefinitions(pQuery.get());
    ModifierDefinitionReferenceList emptyModifiers;
    return emptyModifiers;
}

// Linux XP2 RVA 0x23cc2a0
ModifierDefinitionReferenceList DatabaseUtility::GetModifierDefinitions(const char * modQueryString,
                                                                         const char * modQueryArg1) const {
    auto * pDB = GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    std::unique_ptr<Database::IDatabaseQuery1> pQuery(pDB->Query(modQueryString, -1));
    if (pQuery) {
        pQuery->BindText(1, modQueryArg1, -1);
        return GetModifierDefinitions(pQuery.get());
    }
    ModifierDefinitionReferenceList emptyModifiers;
    return emptyModifiers;
}

// Linux XP2 RVA 0x23cc3a0
ModifierDefinitionReferenceList DatabaseUtility::GetModifierDefinitions(const char * modQueryString,
                                                                         const char * modQueryArg1,
                                                                         const char * modQueryArg2) const {
    auto * pDB = GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    std::unique_ptr<Database::IDatabaseQuery1> pQuery(pDB->Query(modQueryString, -1));
    if (pQuery) {
        pQuery->BindText(1, modQueryArg1, -1);
        pQuery->BindText(2, modQueryArg2, -1);
        return GetModifierDefinitions(pQuery.get());
    }
    ModifierDefinitionReferenceList emptyModifiers;
    return emptyModifiers;
}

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
