#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseConnection1; }
namespace Database { class IDatabaseQuery1; }
namespace GameEffects { class ModifierSystem; }
namespace GameEffects { class RequirementSystem; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

class DatabaseUtility {
    struct DynamicModifier;
    struct DynamicModifier {
        GameEffects::CollectionTypeId CollectionTypeId;
        GameEffects::EffectTypeId EffectTypeId;
        GameEffects::ModifierTypeId ModifierTypeId;
    };
    GameEffects::ModifierSystem & m_ModifierSystem;
    GameEffects::RequirementSystem & m_RequirementSystem;
public:
    // XP2 declaration 0x23cab80
    DatabaseUtility(GameEffects::ModifierSystem & modifierSystem, GameEffects::RequirementSystem & requirementSystem);
    DatabaseUtility(const GameEffects::DatabaseUtility &);
    DatabaseUtility(GameEffects::DatabaseUtility &&);
    GameEffects::DatabaseUtility & operator=(const GameEffects::DatabaseUtility &);
    GameEffects::DatabaseUtility & operator=(GameEffects::DatabaseUtility &&);
    ~DatabaseUtility() = default;
    // XP2 declaration 0x2328d60
    void Initialize();
    // XP2 declaration 0x23cbdc0
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > CreateModifierQuery(const char * szQuery) const;
    // XP2 declaration 0x23cbe00
    bool GetModifierDefinitions(::Database::IDatabaseQuery1 * pQuery, GameEffects::ModifierDefinitionReferenceList & list) const;
    // XP2 declaration 0x23cbfd0
    GameEffects::ModifierDefinitionReferenceList GetModifierDefinitions(::Database::IDatabaseQuery1 * pQuery) const;
    // XP2 declaration 0x23cc1c0
    GameEffects::ModifierDefinitionReferenceList GetModifierDefinitions(const char * modQueryString) const;
    // XP2 declaration 0x23cc2a0
    GameEffects::ModifierDefinitionReferenceList GetModifierDefinitions(const char * modQueryString, const char * modQueryArg1) const;
    // XP2 declaration 0x23cc3a0
    GameEffects::ModifierDefinitionReferenceList GetModifierDefinitions(const char * modQueryString, const char * modQueryArg1, const char * modQueryArg2) const;
    // XP2 declaration 0x232eed0
    std::vector<GameEffects::DatabaseUtility::DynamicModifier, std::allocator<GameEffects::DatabaseUtility::DynamicModifier> > GetDynamicModifiers();
    // XP2 declaration 0x23cc4c0
    static const char * GetAllianceModifiersSingleLevelSql();
    // XP2 declaration 0x23cc4d0
    static const char * GetAllianceModifiersSql();
    // XP2 declaration 0x23cc4e0
    static const char * GetBuildingModifiersSql();
    // XP2 declaration 0x23cc4f0
    static const char * GetCivicModifiersSql();
    // XP2 declaration 0x23cc500
    static const char * GetDistrictModifiersSql();
    // XP2 declaration 0x23cc510
    static const char * GetGameModifiersSql();
    // XP2 declaration 0x23cc520
    static const char * GetImprovementModifiersSql();
    // XP2 declaration 0x23cc530
    static const char * GetPlayerTraitModifiersSql();
    // XP2 declaration 0x23cc540
    static const char * GetProjectModifiersSql();
    // XP2 declaration 0x23cc550
    static const char * GetAgendaTraitModifiersSql();
    // XP2 declaration 0x23cc560
    static const char * GetPolicyModifiersSql();
    // XP2 declaration 0x23cc570
    static const char * GetGovernmentModifiersSql();
    // XP2 declaration 0x23cc580
    static const char * GetBeliefModifiersSql();
    // XP2 declaration 0x23cc590
    static const char * GetTechModifiersSql();
    // XP2 declaration 0x23cc5a0
    static const char * GetUnitAbilityModifiersSql();
    // XP2 declaration 0x23cc5b0
    static const char * GetUnitAbilityModifiersForUnitSql();
    // XP2 declaration 0x23cc5c0
    static const char * GetUnitPromotionModifiersSql();
    // XP2 declaration 0x23cc5d0
    static const char * GetGoodyHutSql();
    // XP2 declaration 0x23cc5e0
    static const char * GetGreatPersonIndividualBirthModifiersSql();
    // XP2 declaration 0x23cc5f0
    static const char * GetGreatPersonIndividualActionModifiersSql();
    // XP2 declaration 0x23cc600
    static const char * GetGreatPersonIndividualActionModifiersWithTargetSql();
    // XP2 declaration 0x23cc610
    static const char * GetProjectCompletionModifiersSql();
    // XP2 declaration 0x23cc620
    static const char * GetGovernorModifiersSql();
    // XP2 declaration 0x23cc630
    static const char * GetGovernorPromotionsModifiersSql();
    // XP2 declaration 0x23cc640
    static const char * GetCommemorationModifiersSql();
    // XP2 declaration 0x23cc650
    static const char * GetComplimentModifiersSql();
    // XP2 declaration 0x23cc660
    static const char * GetCongressResolutionModifiersSql();
    // XP2 declaration 0x23cc670
    static const char * GetGreatWorkModifiersSql();
private:
    // XP2 declaration 0x23cab90
    static void PopulateModifierDefinitions(::Database::IDatabaseConnection1 * pDB, GameEffects::ModifierSystem & modifierSystem);
    // XP2 declaration 0x23cb230
    static void PopulateRequirementDefinitions(::Database::IDatabaseConnection1 * pDB, GameEffects::RequirementSystem & requirementSystem);
    // XP2 declaration 0x23cba70
    static void PopulateRequirementSetDefinitions(::Database::IDatabaseConnection1 * pDB, GameEffects::RequirementSystem & requirementSystem);
};

} // namespace GameEffects

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameEffects {
inline DatabaseUtility::DatabaseUtility(ModifierSystem & modifierSystem, RequirementSystem & requirementSystem)
    : m_ModifierSystem(modifierSystem), m_RequirementSystem(requirementSystem) {}
}
namespace GameEffects {
inline void DatabaseUtility::Initialize() {
    auto * pDB = GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    PopulateModifierDefinitions(pDB, m_ModifierSystem);
    PopulateRequirementDefinitions(pDB, m_RequirementSystem);
    PopulateRequirementSetDefinitions(pDB, m_RequirementSystem);
}
}
