#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <array>
#include <optional>
#include <span>
#include <tuple>

namespace GameEffects {

class ArgumentProcessor;

struct ArgumentFunction;

} // namespace GameEffects

namespace GameCore::City { struct Instance; }
namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::Unit { struct Instance; }
namespace GameEffects { class RequirementSystem; }
namespace Simulation::Modifiers::Events { struct Objects; }
namespace Simulation::Victory { struct TeamWorld; }
namespace GameCore::Player { struct Stats; }

namespace Simulation::Requirements {

// All borrowed managers and pooled objects refer to the same game and outlive the leaves.
struct ScenarioBindings {
    Modifiers::Events::Objects& objects;
    Victory::TeamWorld& world;

    const GameCore::Definition::EraCollection* era_definitions = nullptr;
    std::span<const GameEffects::ArgumentFunction> functions{};
    GameEffects::ArgumentProcessor Arguments(const Parameters&) const;
    const char* PromotionClass(const GameCore::Unit::Instance*) const;
    int GetNumUnitsOfPromotionClass(int player, const std::string& promotion) const;
    int Followers(int player) const;
    bool Register(GameEffects::RequirementSystem&, std::uint32_t, std::string_view);
    std::optional<int> Player(const Object&) const;
    std::optional<int> Team(const Object&) const;
    const GameCore::Player::List* TeamPlayers(const Object&) const;
    bool IsGame(const Object&) const;
    const GameCore::Player::Stats& Stats(int) const;
    unsigned GetAICitiesCaptured(int player, bool never_human) const;
};

using PlayerStandings = std::vector<std::tuple<GameCore::Player::Instance*, int>>;
using PlayerMetric = int (*)(const ScenarioBindings&, int);

void AppendStatusIcon(GameEffects::LocalizedString&, const char* name, bool leading, std::size_t count);

class ScenarioRequirement : public GameEffects::Requirements::SimpleRequirement {
protected:
    explicit ScenarioRequirement(ScenarioBindings& data);
    ScenarioBindings& data_;
    static void Disconnect(std::span<Unsubscribe>);
    GameCore::Player::List AliveMajors() const;

    template<PlayerMetric Metric>
    auto BindScore() const {
        return fastdelegate::FastDelegate1<const GameCore::Player::Instance*, int>::Bind<
            [](const ScenarioBindings& data, const GameCore::Player::Instance* player) {
                return Metric(data, PlayerID(player));
            }>(data_);
    }

private:
    static int PlayerID(const GameCore::Player::Instance*);
};

} // namespace Simulation::Requirements
