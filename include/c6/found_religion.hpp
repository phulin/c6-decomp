#pragma once

#include "c6/religious_units.hpp"
#include "c6/player_operations.hpp"

#include <string>

namespace c6::religion {

struct FoundingEffects : PantheonEffects, player_operations::Effects {
    virtual void ReportHolyCity(const CityReligion&) = 0;
    virtual void ReportFounding(Id player, Id type) = 0;
    virtual void ReligionFounded(Id player, Id type) = 0;
    virtual void ReportBelief(Id player, Id belief) = 0;
    virtual void FoundedReligionAIEvent(Id player) = 0;
    virtual void BeliefEarned(Id player) = 0;
    virtual void ReportBeliefsEarned(Id player) = 0;
    virtual void FounderActivated(initialization::StartingUnit&, Id individual) = 0;
    virtual void FounderChosen(Id player) = 0;
};

} // namespace c6::religion

namespace c6::religious_units {

enum class FoundingFailure { no_pantheon, already_founded, no_holy_city };

struct FoundingRules {
    found_city::World& world;
    religion::FoundingEffects& effects;
    std::span<const bool> can_found; // IsFoundReligion, indexed by unit type.
    Id initial_beliefs = 2;
    bool observer_can_see_player = false;
    bool visible_to_local_player = false;
};

struct FoundReligion : ops::BaseHandler {
    static std::unique_ptr<FoundReligion> Create(FoundingRules& rules);
    static bool Register(unit_operations::Registry&, FoundingRules& rules);
    explicit FoundReligion(FoundingRules&, std::vector<FoundingFailure>* = nullptr);
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] static Id GetOperationType(const ops::Context&);
    [[nodiscard]] static ops::Request MakeRequest(const ops::Context&);
    [[nodiscard]] found_city::Record* GetEligibleHolyCity(Id player, const Map::Plot*) const;
    [[nodiscard]] found_city::Record* GetEligibleHolyCity(
        const initialization::StartingUnit*, const Map::Plot*) const;
    bool CanStart(const ops::Manager&, const ops::Operation&, std::optional<PlotCoord>,
                  bool visible_only) const override;
    void Start(ops::Manager&, const ops::Node&, ops::StartData&) const override;

private:
    FoundingRules& rules;
    std::vector<FoundingFailure>* failures;
    initialization::StartingUnit& Actor(const ops::Manager&) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::FoundReligion
public:
    // XP2 declaration 0x2d9f010
    virtual ~FoundReligion();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::religious_units
