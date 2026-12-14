#pragma once

#include "xp2/types.hpp"

#include "c6/religion/combat_strength.hpp"
#include "c6/found_city/found_city_effects.hpp"
#include "c6/requirements/requirement_system.hpp"

namespace c6::modifiers {
class Instance;

struct MetaDataProvider {
    // Linux XP2 RVA 0x232eab0
    explicit MetaDataProvider(Instance& instance) : owner(instance) {}
    Instance& owner;

public:
    // XP2 declaration 0x232eac0
    // DWARF: bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, GameCore::FixedPoint & value);
    bool GetValue(GameEffects::ModifierReference & modifier, const ::xp2::Type<"std::__1::string"> & fieldName, GameCore::FixedPoint & value);
    // XP2 declaration 0x232eb10
    // DWARF: bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, std::__1::string & value);
    bool GetValue(GameEffects::ModifierReference & modifier, const ::xp2::Type<"std::__1::string"> & fieldName, ::xp2::Type<"std::__1::string"> & value);
    // XP2 declaration 0x232eb60
    // DWARF: bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, const GameEffects::ModifierObjectReference & subject, GameCore::FixedPoint & value);
    bool GetValue(GameEffects::ModifierReference & modifier, const ::xp2::Type<"std::__1::string"> & fieldName, const GameEffects::ModifierObjectReference & subject, GameCore::FixedPoint & value);
    // XP2 declaration 0x232ebd0
    // DWARF: bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, const GameEffects::ModifierObjectReference & subject, std::__1::string & value);
    bool GetValue(GameEffects::ModifierReference & modifier, const ::xp2::Type<"std::__1::string"> & fieldName, const GameEffects::ModifierObjectReference & subject, ::xp2::Type<"std::__1::string"> & value);
};

struct TextProvider {
    // Linux XP2 RVA 0x233b940
    explicit TextProvider(Instance& instance) : owner(instance) {}
    Instance& owner;

public:
    // XP2 declaration 0x233b950
    GameEffects::LocalizedString GetDescription(GameEffects::ModifierReference modifier) const;
    // XP2 declaration 0x233ba90
    // DWARF: std::__1::string GetTextKeyByContext(GameEffects::ModifierId modifierId, const std::__1::string & context) const;
    ::xp2::Type<"std::__1::string"> GetTextKeyByContext(GameEffects::ModifierId modifierId, const ::xp2::Type<"std::__1::string"> & context) const;
    // XP2 declaration 0x233bbb0
    // DWARF: GameEffects::LocalizedString GetText(GameEffects::ModifierReference modifier, const std::__1::string & key, GameEffects::ModifierObjectReference subject) const;
    GameEffects::LocalizedString GetText(GameEffects::ModifierReference modifier, const ::xp2::Type<"std::__1::string"> & key, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x233bc70
    GameEffects::LocalizedString GetSummary(GameEffects::ModifierId modifierId) const;
    // XP2 declaration 0x233bd70
    // DWARF: GameEffects::LocalizedString GetText(GameEffects::ModifierId modifierId, const std::__1::string & key) const;
    GameEffects::LocalizedString GetText(GameEffects::ModifierId modifierId, const ::xp2::Type<"std::__1::string"> & key) const;
    // XP2 declaration 0x233be20
    GameEffects::LocalizedString GetRequirementDescription(GameEffects::RequirementReference requirement) const;
    // XP2 declaration 0x233bf40
    // DWARF: std::__1::string GetRequirementTextKeyByContext(GameEffects::RequirementId requirementId, const std::__1::string & context) const;
    ::xp2::Type<"std::__1::string"> GetRequirementTextKeyByContext(GameEffects::RequirementId requirementId, const ::xp2::Type<"std::__1::string"> & context) const;
    // XP2 declaration 0x233c060
    // DWARF: GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementReference requirement, const std::__1::string & key) const;
    GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementReference requirement, const ::xp2::Type<"std::__1::string"> & key) const;
    // XP2 declaration 0x233c0d0
    GameEffects::LocalizedString GetRequirementSummary(GameEffects::RequirementId requirementId) const;
    // XP2 declaration 0x233c1d0
    // DWARF: GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementId requirementId, const std::__1::string & key) const;
    GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementId requirementId, const ::xp2::Type<"std::__1::string"> & key) const;
    // XP2 declaration 0x233c280
    GameEffects::LocalizedString GetEffectDescription(GameEffects::ModifierReference modifier) const;
    // XP2 declaration 0x233c360
    GameEffects::LocalizedString GetEffectDescriptionWithSource(GameEffects::ModifierReference modifier) const;
    // XP2 declaration 0x233c460
    void PushKnownArguments(const GameEffects::ModifierDefinitionReference & definition, GameEffects::LocalizedString & str, const GameEffects::ModifierObjectReference & owner) const;
    // XP2 declaration 0x233c5b0
    void PushKnownArguments(const GameEffects::RequirementDefinitionReference & definition, GameEffects::LocalizedString & str, const GameEffects::ModifierObjectReference & owner) const;
    // XP2 declaration 0x233c700
    // DWARF: GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierId modifierId, const std::__1::string & context) const;
    GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierId modifierId, const ::xp2::Type<"std::__1::string"> & context) const;
    // XP2 declaration 0x233c7b0
    // DWARF: GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierReference modifier, const std::__1::string & context, GameEffects::ModifierObjectReference subject) const;
    GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierReference modifier, const ::xp2::Type<"std::__1::string"> & context, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x233c8d0
    // DWARF: GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementId requirementId, const std::__1::string & context) const;
    GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementId requirementId, const ::xp2::Type<"std::__1::string"> & context) const;
    // XP2 declaration 0x233c980
    // DWARF: GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementReference requirement, const std::__1::string & context) const;
    GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementReference requirement, const ::xp2::Type<"std::__1::string"> & context) const;
};

struct Validation {
    // Linux XP2 RVA 0x233d5b0
    explicit Validation(Instance& instance) : owner(instance) {}
    Instance& owner;
};

struct DatabaseUtility {
    struct Loaders {
        std::function<void(ModifierSystem&)> modifiers;
        std::function<void(RequirementSystem&)> requirements, sets;
    };
    // Linux XP2 RVA 0x23cab80
    DatabaseUtility(ModifierSystem& m, RequirementSystem& r) : modifiers(m), requirements(r) {}
    void Initialize(const Loaders&);
    ModifierSystem& modifiers;
    RequirementSystem& requirements;

public:
    // XP2 declaration 0x232eed0
    // DWARF: std::__1::vector<GameEffects::DatabaseUtility::DynamicModifier, std::__1::allocator<GameEffects::DatabaseUtility::DynamicModifier> > GetDynamicModifiers();
    ::xp2::Type<"std::__1::vector<GameEffects::DatabaseUtility::DynamicModifier, std::__1::allocator<GameEffects::DatabaseUtility::DynamicModifier> >"> GetDynamicModifiers();
    // XP2 declaration 0x23cab90
    static void PopulateModifierDefinitions(Database::IDatabaseConnection1 * pDB, GameEffects::ModifierSystem & modifierSystem);
    // XP2 declaration 0x23cb230
    static void PopulateRequirementDefinitions(Database::IDatabaseConnection1 * pDB, GameEffects::RequirementSystem & requirementSystem);
    // XP2 declaration 0x23cba70
    static void PopulateRequirementSetDefinitions(Database::IDatabaseConnection1 * pDB, GameEffects::RequirementSystem & requirementSystem);
    // XP2 declaration 0x23cbdc0
    // DWARF: std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > CreateModifierQuery(const char * szQuery) const;
    ::xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> CreateModifierQuery(const char * szQuery) const;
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
};

struct EffectBindings {
    ModifierRegistry modifiers;
    RequirementLibrary::Registry requirements;
    DatabaseUtility::Loaders loaders;
    std::function<void(GameEventHandler&)> bind_events;
    std::function<void()> initialize_logging;
    std::function<void(Validation&)> before_load, after_load;
};

class Instance {
public:
    explicit Instance(ObjectPool&, EffectBindings = {});
    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;
    void Initialize();

    // Linux XP2 RVA 0x23291c0
    ModifierSystem& GetModifierSystem() { return modifiers_; }
    // Linux XP2 RVA 0x23291d0
    const ModifierSystem& GetModifierSystem() const { return modifiers_; }
    // Linux XP2 RVA 0x23291e0
    RequirementSystem& GetRequirementSystem() { return requirements_; }
    // Linux XP2 RVA 0x23291f0
    const RequirementSystem& GetRequirementSystem() const { return requirements_; }
    // Linux XP2 RVA 0x2329220
    GameEventHandler& GetGameEventHandler() { return events_; }
    // Linux XP2 RVA 0x2329230
    const GameEventHandler& GetGameEventHandler() const { return events_; }
    // Linux XP2 RVA 0x2329240
    MetaDataProvider& GetMetaDataProvider() { return metadata_; }
    // Linux XP2 RVA 0x2329250
    const MetaDataProvider& GetMetaDataProvider() const { return metadata_; }
    // Linux XP2 RVA 0x2329260
    TextProvider& GetTextProvider() { return text_; }
    // Linux XP2 RVA 0x2329270
    const TextProvider& GetTextProvider() const { return text_; }
    // Linux XP2 RVA 0x2329280
    DatabaseUtility& GetDatabaseUtility() { return database_; }
    // Linux XP2 RVA 0x2329290
    const DatabaseUtility& GetDatabaseUtility() const { return database_; }
    // Linux XP2 RVA 0x23292a0
    combat::CombatProposals& GetCombatProposals() { return combat_; }
    // Linux XP2 RVA 0x23292b0
    const combat::CombatProposals& GetCombatProposals() const { return combat_; }
    // Linux XP2 RVA 0x23292c0
    found_city::PlotYieldBindings& GetPlotYields() { return plots_; }
    // Linux XP2 RVA 0x23292d0
    const found_city::PlotYieldBindings& GetPlotYields() const { return plots_; }
private:
    ObjectPool& pool_;
    EffectBindings bindings_;
    ModifierSystem modifiers_;
    RequirementSystem requirements_;
    DatabaseUtility database_;
    GameEventHandler events_;
    MetaDataProvider metadata_;
    TextProvider text_;
    combat::CombatProposals combat_;
    found_city::PlotYieldBindings plots_;

public:
    // XP2 declaration 0x23284e0
    void Destruct();
    // XP2 declaration 0x2329200
    GameCore::Game::Signals & GetSignals();
    // XP2 declaration 0x2329210
    const GameCore::Game::Signals & GetSignals() const;
};
}  // namespace c6::modifiers
