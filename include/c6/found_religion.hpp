#pragma once

#include "c6/religious_units.hpp"

#include <string>

namespace c6::religion {

struct FoundingEffects : PantheonEffects {
    virtual void ReportHolyCity(const CityReligion&) = 0;
    virtual void ReportFounding(Id player, Id type) = 0;
    virtual void ReligionFounded(Id player, Id type) = 0;
    virtual void ReportBelief(Id player, Id belief) = 0;
    virtual void FoundedReligionAIEvent(Id player) = 0;
    virtual void BeliefEarned(Id player) = 0;
    virtual void ReportBeliefsEarned(Id player) = 0;
    virtual void ReportOperation(Id player, std::uint32_t hash) = 0;
    virtual void UpdateEndTurnBlockingState(Id player) = 0;
    virtual void FounderActivated(initialization::StartingUnit&, Id individual) = 0;
    virtual void FounderChosen(Id player) = 0;
};

// The three non-handler player operations share the same turn restrictions.
enum class Operation : std::uint32_t {
    found_pantheon = 0x9671c7d1, found_religion = 0xa4daffb5, add_belief = 0xf8828e24
};

struct Parameters {
    std::optional<std::uint32_t> belief{}, religion{}, insert_mode{};
    std::optional<std::string> name{};
    bool operator==(const Parameters&) const = default;
};

struct Request {
    Operation type;
    Id mode;
    Parameters parameters{};
    Request();
};

struct PlayerOperations {
    GameReligion& game;
    world::Religion& world;
    FoundingEffects& effects;
    PlayerReligion& player;
    Id turn;
    bool turn_active, strategic_commands, human, paused;

    static bool GetInsertMode(const Parameters&, Request&);
    [[nodiscard]] bool MakeRequest(Operation, const Parameters&, Request&) const;
    [[nodiscard]] bool CanStart(Operation, const Parameters&, bool visible_only) const;
    [[nodiscard]] bool CanStart(const Request&, bool visible_only) const;
    void Process(const Request&) const;
};

} // namespace c6::religion

namespace c6::religious_units {

struct GreatPerson {
    Id class_id;
    Id individual;
};

enum class FoundingFailure { no_pantheon, already_founded, no_holy_city };

struct FoundingRules {
    found_city::World& world;
    religion::FoundingEffects& effects;
    std::span<const bool> can_found; // IsFoundReligion, indexed by unit type.
    std::function<std::optional<GreatPerson>(const initialization::StartingUnit&)> great_person;
    Id initial_beliefs = 2;
    bool observer_can_see_player = false;
    bool visible_to_local_player = false;
};

struct FoundReligion : ops::BaseHandler {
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
};

} // namespace c6::religious_units
