#pragma once

#if 0 // XP2 scaffold
// GameEffects::DatabaseUtility
namespace GameEffects {
class DatabaseUtility {
public:
    // XP2 declaration 0x23cab80
    DatabaseUtility(GameEffects::ModifierSystem & modifierSystem, GameEffects::RequirementSystem & requirementSystem);
    // No separate body
    DatabaseUtility(const GameEffects::DatabaseUtility &);
    // No separate body
    DatabaseUtility(GameEffects::DatabaseUtility &&);
    // No separate body
    GameEffects::DatabaseUtility & operator=(const GameEffects::DatabaseUtility &);
    // No separate body
    GameEffects::DatabaseUtility & operator=(GameEffects::DatabaseUtility &&);
    // No separate body
    ~DatabaseUtility();
private:
    struct DynamicModifier;
public:
    // XP2 declaration 0x2328d60
    void Initialize();
    // XP2 declaration 0x23cbdc0
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > CreateModifierQuery(const char * szQuery) const;
    // XP2 declaration 0x23cbe00
    bool GetModifierDefinitions(Database::IDatabaseQuery1 * pQuery, GameEffects::ModifierDefinitionReferenceList & list) const;
    // XP2 declaration 0x23cbfd0
    GameEffects::ModifierDefinitionReferenceList GetModifierDefinitions(Database::IDatabaseQuery1 * pQuery) const;
    // XP2 declaration 0x23cc1c0
    GameEffects::ModifierDefinitionReferenceList GetModifierDefinitions(const char * modQueryString) const;
    // XP2 declaration 0x23cc2a0
    GameEffects::ModifierDefinitionReferenceList GetModifierDefinitions(const char * modQueryString, const char * modQueryArg1) const;
    // XP2 declaration 0x23cc3a0
    GameEffects::ModifierDefinitionReferenceList GetModifierDefinitions(const char * modQueryString, const char * modQueryArg1, const char * modQueryArg2) const;
    // XP2 declaration 0x232eed0
    std::__1::vector<GameEffects::DatabaseUtility::DynamicModifier, std::__1::allocator<GameEffects::DatabaseUtility::DynamicModifier> > GetDynamicModifiers();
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
    static void PopulateModifierDefinitions(Database::IDatabaseConnection1 * pDB, GameEffects::ModifierSystem & modifierSystem);
    // XP2 declaration 0x23cb230
    static void PopulateRequirementDefinitions(Database::IDatabaseConnection1 * pDB, GameEffects::RequirementSystem & requirementSystem);
    // XP2 declaration 0x23cba70
    static void PopulateRequirementSetDefinitions(Database::IDatabaseConnection1 * pDB, GameEffects::RequirementSystem & requirementSystem);
    GameEffects::ModifierSystem & m_ModifierSystem;  // offset 0x0
    GameEffects::RequirementSystem & m_RequirementSystem;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::DatabaseUtility::DynamicModifier
namespace GameEffects {
struct DatabaseUtility::DynamicModifier {
public:
    GameEffects::CollectionTypeId CollectionTypeId;  // offset 0x0
    GameEffects::EffectTypeId EffectTypeId;  // offset 0x4
    GameEffects::ModifierTypeId ModifierTypeId;  // offset 0x8
};
}
#endif // XP2 scaffold
