#pragma once

#include "c6/religion/combat_strength.hpp"
#include "c6/found_city/found_city_effects.hpp"
#include "c6/requirements/requirement_system.hpp"

namespace c6::modifiers {
class Instance;

struct MetaDataProvider {
    // Linux XP2 RVA 0x232eab0
    explicit MetaDataProvider(Instance& instance) : owner(instance) {}
    Instance& owner;
};

struct TextProvider {
    // Linux XP2 RVA 0x233b940
    explicit TextProvider(Instance& instance) : owner(instance) {}
    Instance& owner;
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
};
}  // namespace c6::modifiers
