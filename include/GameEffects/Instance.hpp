#pragma once

#include "Database/Interfaces.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "XP2/Types.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameEffects/RequirementSystem.hpp"

#include <memory>
#include <string>
#include <vector>

namespace Simulation::Requirements { struct PlotConditions; }
namespace Simulation::Diplomacy { struct DiplomacyEffectContext; }
namespace Simulation::Initialization { struct StartingGrants; }

namespace GameEffects {

class Instance;

struct MetaDataProvider {
    // Linux XP2 RVA 0x232eab0
    explicit MetaDataProvider(Instance& instance) : owner(instance) {}
    Instance& owner;

public:
    // XP2 declaration 0x232eac0
    // DWARF: bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, GameCore::FixedPoint & value);
    bool GetValue(GameEffects::ModifierReference & modifier, const std::string & fieldName, GameCore::FixedPoint & value);
    // XP2 declaration 0x232eb10
    // DWARF: bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, std::__1::string & value);
    bool GetValue(GameEffects::ModifierReference & modifier, const std::string & fieldName, std::string & value);
    // XP2 declaration 0x232eb60
    // DWARF: bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, const GameEffects::ModifierObjectReference & subject, GameCore::FixedPoint & value);
    bool GetValue(GameEffects::ModifierReference & modifier, const std::string & fieldName, const GameEffects::ModifierObjectReference & subject, GameCore::FixedPoint & value);
    // XP2 declaration 0x232ebd0
    // DWARF: bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, const GameEffects::ModifierObjectReference & subject, std::__1::string & value);
    bool GetValue(GameEffects::ModifierReference & modifier, const std::string & fieldName, const GameEffects::ModifierObjectReference & subject, std::string & value);
};

struct TextProvider {
    // Linux XP2 RVA 0x233b940
    explicit TextProvider(Instance& instance) : owner(instance) {}
    Instance& owner;

public:
    // XP2 declaration 0x233b950
    GameEffects::LocalizedString GetDescription(GameEffects::ModifierReference modifier) const;
    // DWARF: std::__1::string GetTextKeyByContext(GameEffects::ModifierId modifierId, const std::__1::string & context) const;
    std::string GetTextKeyByContext(GameEffects::ModifierId modifierId, const std::string & context) const;
    // XP2 declaration 0x233bbb0
    // DWARF: GameEffects::LocalizedString GetText(GameEffects::ModifierReference modifier, const std::__1::string & key, GameEffects::ModifierObjectReference subject) const;
    GameEffects::LocalizedString GetText(GameEffects::ModifierReference modifier, const std::string & key, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x233bc70
    GameEffects::LocalizedString GetSummary(GameEffects::ModifierId modifierId) const;
    // XP2 declaration 0x233bd70
    // DWARF: GameEffects::LocalizedString GetText(GameEffects::ModifierId modifierId, const std::__1::string & key) const;
    GameEffects::LocalizedString GetText(GameEffects::ModifierId modifierId, const std::string & key) const;
    // XP2 declaration 0x233be20
    GameEffects::LocalizedString GetRequirementDescription(GameEffects::RequirementReference requirement) const;
    // DWARF: std::__1::string GetRequirementTextKeyByContext(GameEffects::RequirementId requirementId, const std::__1::string & context) const;
    std::string GetRequirementTextKeyByContext(GameEffects::RequirementId requirementId, const std::string & context) const;
    // XP2 declaration 0x233c060
    // DWARF: GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementReference requirement, const std::__1::string & key) const;
    GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementReference requirement, const std::string & key) const;
    // XP2 declaration 0x233c0d0
    GameEffects::LocalizedString GetRequirementSummary(GameEffects::RequirementId requirementId) const;
    // XP2 declaration 0x233c1d0
    // DWARF: GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementId requirementId, const std::__1::string & key) const;
    GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementId requirementId, const std::string & key) const;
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
    GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierId modifierId, const std::string & context) const;
    // XP2 declaration 0x233c7b0
    // DWARF: GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierReference modifier, const std::__1::string & context, GameEffects::ModifierObjectReference subject) const;
    GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierReference modifier, const std::string & context, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x233c8d0
    // DWARF: GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementId requirementId, const std::__1::string & context) const;
    GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementId requirementId, const std::string & context) const;
    // XP2 declaration 0x233c980
    // DWARF: GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementReference requirement, const std::__1::string & context) const;
    GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementReference requirement, const std::string & context) const;
};

} // namespace GameEffects

namespace Simulation::Modifiers {

struct Validation {
    // Linux XP2 RVA 0x233d5b0
    explicit Validation(GameEffects::Instance& instance) : owner(instance) {}
    GameEffects::Instance& owner;
};

}

namespace GameEffects {

struct DatabaseUtility {
    struct DynamicModifier {
        GameEffects::CollectionTypeId CollectionTypeId;
        GameEffects::EffectTypeId EffectTypeId;
        GameEffects::ModifierTypeId ModifierTypeId;
    };

    using DefinitionList = std::vector<Simulation::Modifiers::Definition, GameEffects::Memory::Allocator<Simulation::Modifiers::Definition>>;

    // Linux XP2 RVA 0x23cab80
    DatabaseUtility(ModifierSystem& m, RequirementSystem& r) : modifiers(m), requirements(r) {}
    void Initialize();
    ModifierSystem& modifiers;
    RequirementSystem& requirements;

    std::vector<DynamicModifier> GetDynamicModifiers();
    static void PopulateModifierDefinitions(Database::IDatabaseConnection1* pDB, GameEffects::ModifierSystem& modifierSystem);
    static void PopulateRequirementDefinitions(Database::IDatabaseConnection1* pDB, GameEffects::RequirementSystem& requirementSystem);
    static void PopulateRequirementSetDefinitions(Database::IDatabaseConnection1* pDB, GameEffects::RequirementSystem& requirementSystem);
    std::unique_ptr<Database::IDatabaseQuery1> CreateModifierQuery(const char* szQuery) const;
    bool GetModifierDefinitions(Database::IDatabaseQuery1* pQuery, DefinitionList& list) const;
    DefinitionList GetModifierDefinitions(Database::IDatabaseQuery1* pQuery) const;
    DefinitionList GetModifierDefinitions(const char* modQueryString) const;
    DefinitionList GetModifierDefinitions(const char* modQueryString, const char* modQueryArg1) const;
    DefinitionList GetModifierDefinitions(const char* modQueryString, const char* modQueryArg1, const char* modQueryArg2) const;
    static const char* GetAllianceModifiersSingleLevelSql();
    static const char* GetAllianceModifiersSql();
    static const char* GetBuildingModifiersSql();
    static const char* GetCivicModifiersSql();
    static const char* GetDistrictModifiersSql();
    static const char* GetGameModifiersSql();
    static const char* GetImprovementModifiersSql();
    static const char* GetPlayerTraitModifiersSql();
    static const char* GetProjectModifiersSql();
    static const char* GetAgendaTraitModifiersSql();
    static const char* GetPolicyModifiersSql();
    static const char* GetGovernmentModifiersSql();
    static const char* GetBeliefModifiersSql();
    static const char* GetTechModifiersSql();
    static const char* GetUnitAbilityModifiersSql();
    static const char* GetUnitAbilityModifiersForUnitSql();
    static const char* GetUnitPromotionModifiersSql();
    static const char* GetGoodyHutSql();
    static const char* GetGreatPersonIndividualBirthModifiersSql();
    static const char* GetGreatPersonIndividualActionModifiersSql();
    static const char* GetGreatPersonIndividualActionModifiersWithTargetSql();
    static const char* GetProjectCompletionModifiersSql();
    static const char* GetGovernorModifiersSql();
    static const char* GetGovernorPromotionsModifiersSql();
    static const char* GetCommemorationModifiersSql();
    static const char* GetComplimentModifiersSql();
    static const char* GetCongressResolutionModifiersSql();
    static const char* GetGreatWorkModifiersSql();
};

} // namespace GameEffects

namespace Simulation::Modifiers {

struct UnitServices;

struct EffectBindings {
    ModifierRegistry modifiers;
    GameEffects::RequirementSystem::Registry requirements;
    std::function<void(GameEventHandler&)> bind_events;
    std::function<void()> initialize_logging;
    std::function<void(Validation&)> before_load, after_load;
    Diplomacy::DiplomacyEffectContext* diplomacy = nullptr;
    Events::Objects* objects = nullptr;
    Initialization::StartingGrants* unit_grants = nullptr;
    GameCore::City::Placement* cities = nullptr;
    Requirements::PlotConditions* plot_conditions = nullptr;
};

}

namespace GameEffects {

class Instance {
public:
    explicit Instance(ObjectPool&, Simulation::Modifiers::EffectBindings = {});
    ~Instance();
    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;
    void Initialize();
    Simulation::Modifiers::UnitServices* units() const { return units_.get(); }
    ObjectPool& pool() { return pool_; }
    const auto& dynamicModifierTypes() const { return bindings_.modifiers.rows; }
    Simulation::Diplomacy::DiplomacyEffectContext* diplomacy() const { return bindings_.diplomacy; }

    // Linux XP2 RVA 0x23291c0
    ModifierSystem& GetModifierSystem() { return modifiers_; }
    // Linux XP2 RVA 0x23291d0
    const ModifierSystem& GetModifierSystem() const { return modifiers_; }
    // Linux XP2 RVA 0x23291e0
    RequirementSystem& GetRequirementSystem() { return requirements_; }
    // Linux XP2 RVA 0x23291f0
    const RequirementSystem& GetRequirementSystem() const { return requirements_; }
    GameCore::Game::Signals& GetSignals();
    const GameCore::Game::Signals& GetSignals() const;
    // Linux XP2 RVA 0x2329220
    Simulation::Modifiers::GameEventHandler& GetGameEventHandler() { return events_; }
    // Linux XP2 RVA 0x2329230
    const Simulation::Modifiers::GameEventHandler& GetGameEventHandler() const { return events_; }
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
    CombatProposals& GetCombatProposals() { return combat_; }
    // Linux XP2 RVA 0x23292b0
    const CombatProposals& GetCombatProposals() const { return combat_; }
    // Linux XP2 RVA 0x23292c0
    PlotYields& GetPlotYields() { return *plots_; }
    // Linux XP2 RVA 0x23292d0
    const PlotYields& GetPlotYields() const { return *plots_; }
private:
    ObjectPool& pool_;
    Simulation::Modifiers::EffectBindings bindings_;
    std::shared_ptr<Simulation::Modifiers::UnitServices> units_;
    ModifierSystem modifiers_;
    RequirementSystem requirements_;
    DatabaseUtility database_;
    Simulation::Modifiers::GameEventHandler events_;
    MetaDataProvider metadata_;
    TextProvider text_;
    CombatProposals combat_;
    std::shared_ptr<PlotYields> plots_;
};

} // namespace GameEffects
