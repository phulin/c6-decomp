#pragma once

#include "Simulation/Religion/Faith.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Player/Operations/Manager.hpp"

#include <string>

namespace Simulation::Religion {

struct FoundingEffects : PantheonEffects, PlayerOperations::Effects {
    virtual void ReportHolyCity(const GameCore::City::Religion&) = 0;
    virtual void ReportFounding(Id player, Id type) = 0;
    virtual void ReligionFounded(Id player, Id type) = 0;
    virtual void ReportBelief(Id player, Id belief) = 0;
    virtual void FoundedReligionAIEvent(Id player) = 0;
    virtual void BeliefEarned(Id player) = 0;
    virtual void ReportBeliefsEarned(Id player) = 0;
    virtual void FounderActivated(GameCore::Unit::Instance&, Id individual) = 0;
    virtual void FounderChosen(Id player) = 0;
};

} // namespace Simulation::Religion

namespace Simulation::ReligiousUnits {

enum class FoundingFailure { no_pantheon, already_founded, no_holy_city };

struct FoundingRules {
    GameCore::City::Placement& world;
    Simulation::Religion::FoundingEffects& effects;
    std::span<const bool> can_found; // IsFoundReligion, indexed by unit type.
    Id initial_beliefs = 2;
    bool observer_can_see_player = false;
    bool visible_to_local_player = false;
};

}

namespace GameCore::Unit::Operations {

struct FoundReligion : BaseHandler {
    static std::unique_ptr<FoundReligion> Create(Simulation::ReligiousUnits::FoundingRules& rules);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::ReligiousUnits::FoundingRules& rules);
    explicit FoundReligion(Simulation::ReligiousUnits::FoundingRules&, std::vector<Simulation::ReligiousUnits::FoundingFailure>* = nullptr);
    [[nodiscard]] static Simulation::ReligiousUnits::Hash GetOperationHash();
    [[nodiscard]] static Simulation::ReligiousUnits::Id GetOperationType(const Simulation::SkipTurn::Context&);
    [[nodiscard]] static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    [[nodiscard]] GameCore::City::Instance* GetEligibleHolyCity(Simulation::ReligiousUnits::Id player, const GameCore::Map::IInstance::Plot*) const;
    [[nodiscard]] GameCore::City::Instance* GetEligibleHolyCity(
        const GameCore::Unit::Instance*, const GameCore::Map::IInstance::Plot*) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                  bool visible_only) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

private:
    Simulation::ReligiousUnits::FoundingRules& rules;
    std::vector<Simulation::ReligiousUnits::FoundingFailure>* failures;
    GameCore::Unit::Instance& Actor(const Manager&) const;

public:
    ~FoundReligion() override;
};

} // namespace GameCore::Unit::Operations
