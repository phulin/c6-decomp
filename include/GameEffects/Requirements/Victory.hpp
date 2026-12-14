#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Relation.hpp"

namespace Simulation { class Economic; }
namespace Simulation::Civics { struct TourismWorld; }
namespace GameCore::Player { struct Stats; }
namespace GameEffects { class RequirementSystem; }
namespace GameCore::Game { class VictoryManager; }
namespace Simulation::Victory { class VictoryEffects; }

namespace Simulation::Requirements {

struct VictorySignals {
    using Int = std::int32_t;
    PlayerQueries players;
    RelationQueries& relations;
    const Victory::VictoryEffects& roster;
    std::function<const GameCore::Game::VictoryManager*(const Object&)> game;
    std::function<const Simulation::Civics::TourismWorld*(Int)> tourism;
    std::function<const GameCore::Player::Stats*(Int)> stats;
    const Economic& economic;
    Int science_points;
    // External judgment for the diplomatic threat query.
    std::function<bool(Int observer, Int target)> major_threat{};
    Signal<Int> science_changed{};
    bool Register(GameEffects::RequirementSystem&, std::uint32_t, std::string_view);
};

class VictoryRequirement : public RelationRequirement {
public:
    explicit VictoryRequirement(VictorySignals& events)
        : RelationRequirement(events.players, events.relations), events_(events) {}
protected:
    VictorySignals& events_;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2395c60
// Linux XP2 RVA 0x2395cc0
class TouristsExceedStaycationers final : public Simulation::Requirements::VictoryRequirement {
public:
    // Linux XP2 RVA 0x2554c80
    explicit TouristsExceedStaycationers(Simulation::Requirements::VictorySignals& events) : Simulation::Requirements::VictoryRequirement(events) {}
    [[nodiscard]] static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    bool GetProgress(Int&, Int&) const override;
    void OnPlayerTurnStarted(const Simulation::Requirements::PlayerView*);
private:
    bool Counts(Int&, Int&, bool& automatic) const;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23f3600
// Linux XP2 RVA 0x23f3660
class PlayerHasScienceVP final : public Simulation::Requirements::VictoryRequirement {
public:
    // Linux XP2 RVA 0x2631c80
    explicit PlayerHasScienceVP(Simulation::Requirements::VictorySignals& events) : Simulation::Requirements::VictoryRequirement(events) {}
    [[nodiscard]] static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    bool GetProgress(Int&, Int&) const override;
    void OnScienceVPEarned(Int player);
private:
    Int owner_ = -1;
    Int minimum_vp_q8_ = 0;
    const GameCore::Player::Stats* Stats() const;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f3440
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

// Linux XP2 RVA 0x23bde00
// Linux XP2 RVA 0x23bde60
class PlayerHasHighestRankInAnyVictory final : public Simulation::Requirements::VictoryRequirement {
public:
    // Linux XP2 RVA 0x25c64b0
    explicit PlayerHasHighestRankInAnyVictory(Simulation::Requirements::VictorySignals& events) : Simulation::Requirements::VictoryRequirement(events) {}
    [[nodiscard]] static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnGameTurnIncremented();

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2385f10
// Linux XP2 RVA 0x2385f70
class PlayerIsCloseToVictory final : public Simulation::Requirements::VictoryRequirement {
public:
    // Linux XP2 RVA 0x252d500
    explicit PlayerIsCloseToVictory(Simulation::Requirements::VictorySignals& events) : Simulation::Requirements::VictoryRequirement(events) {}
    [[nodiscard]] static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnTurnStart(const Simulation::Requirements::PlayerView*);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
