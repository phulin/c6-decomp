#pragma once

#include "c6/civics.hpp"

namespace c6::research {

struct WeightedPrereq {
    std::int32_t type;
    std::int32_t weight;
};

[[nodiscard]] std::int32_t ChooseRandomCost(std::span<const std::int32_t> costs_q8, Random&);
[[nodiscard]] TechId ChooseTechByWeight(std::span<const WeightedPrereq>, Random&);
[[nodiscard]] civics::CivicId ChooseCivicByWeight(std::span<const WeightedPrereq>, Random&);

// Signal fields from a resolved Boosts row. Award amounts still come from
// the first matching definition in the corresponding game manager.
struct BoostRule {
    static constexpr int research_tech = 10;
    static constexpr int culturvate_civic = 39;
    std::int32_t kind = -1;
    TechId boosting_tech = no_tech;
    civics::CivicId boosting_civic = civics::no_civic;
    TechId technology = no_tech;
    civics::CivicId civic = civics::no_civic;
};

struct BoostPlayer {
    PlayerTechs& techs;
    civics::PlayerCulture& culture;
    const ResearchEffects& effects;
    bool scratch = false;
    bool barbarian = false;
};

struct BoostWorld {
    const GameTechs& techs;
    const civics::GameCulture& culture;
    std::vector<BoostRule> definitions{};
    std::function<std::optional<BoostPlayer>(std::int32_t)> player{};
    bool game_present = true;
};

// A game component. The parent, players and their effect bindings are
// borrowed. Keep the subscription lists stable during synchronous delivery.
struct BoostManager {
    BoostWorld* parent = nullptr;
    // Other callers can supply the unsubscription operations for handles
    // they own. Empty requirement slots correspond to null requirement sets.
    std::vector<std::function<void()>> requirements{};
    std::vector<std::function<void()>> handles{};

    void Initialize(BoostWorld*);
    void Uninitialize();
    void Reset();
    void TriggerBoost(const BoostRule&, const BoostPlayer*) const;
    void OnResearchedTech(std::int32_t owner, TechId id, const BoostRule&) const;
    void OnCulturvatedCivic(std::int32_t owner, civics::CivicId id, const BoostRule&) const;

    void TechAcquired(std::int32_t owner, TechId id) const;
    void CivicAcquired(std::int32_t owner, civics::CivicId id) const;

private:
    std::vector<BoostRule> tech_listeners_, civic_listeners_;
};

} // namespace c6::research
