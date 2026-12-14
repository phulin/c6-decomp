#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Relation.hpp"

namespace c6 { class Economic; }
namespace c6::civics { struct TourismWorld; }
namespace c6::stats { struct Stats; }
namespace c6::modifiers { class RequirementSystem; }
namespace c6::victory { class VictoryManager; class VictoryEffects; }

namespace c6::requirements {

struct VictorySignals {
    using Int = std::int32_t;
    PlayerQueries players;
    RelationQueries& relations;
    const victory::VictoryEffects& roster;
    std::function<const victory::VictoryManager*(const Object&)> game;
    std::function<const civics::TourismWorld*(Int)> tourism;
    std::function<const stats::Stats*(Int)> stats;
    const Economic& economic;
    Int science_points;
    // External judgment for the diplomatic threat query.
    std::function<bool(Int observer, Int target)> major_threat{};
    Signal<Int> science_changed{};
    bool Register(modifiers::RequirementSystem&, std::uint32_t, std::string_view);
};

class VictoryRequirement : public RelationRequirement {
public:
    explicit VictoryRequirement(VictorySignals& events)
        : RelationRequirement(events.players, events.relations), events_(events) {}
protected:
    VictorySignals& events_;
};

// Linux XP2 RVA 0x2395c60
// Linux XP2 RVA 0x2395cc0
class TouristsExceedStaycationers final : public VictoryRequirement {
public:
    // Linux XP2 RVA 0x2554c80
    explicit TouristsExceedStaycationers(VictorySignals& events) : VictoryRequirement(events) {}
    [[nodiscard]] static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    bool GetProgress(Int&, Int&) const override;
    void OnPlayerTurnStarted(const PlayerView*);
private:
    bool Counts(Int&, Int&, bool& automatic) const;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23f3600
// Linux XP2 RVA 0x23f3660
class PlayerHasScienceVP final : public VictoryRequirement {
public:
    // Linux XP2 RVA 0x2631c80
    explicit PlayerHasScienceVP(VictorySignals& events) : VictoryRequirement(events) {}
    [[nodiscard]] static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    bool GetProgress(Int&, Int&) const override;
    void OnScienceVPEarned(Int player);
private:
    Int owner_ = -1;
    Int minimum_vp_q8_ = 0;
    const stats::Stats* Stats() const;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f3440
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

// Linux XP2 RVA 0x23bde00
// Linux XP2 RVA 0x23bde60
class PlayerHasHighestRankInAnyVictory final : public VictoryRequirement {
public:
    // Linux XP2 RVA 0x25c64b0
    explicit PlayerHasHighestRankInAnyVictory(VictorySignals& events) : VictoryRequirement(events) {}
    [[nodiscard]] static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnGameTurnIncremented();

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2385f10
// Linux XP2 RVA 0x2385f70
class PlayerIsCloseToVictory final : public VictoryRequirement {
public:
    // Linux XP2 RVA 0x252d500
    explicit PlayerIsCloseToVictory(VictorySignals& events) : VictoryRequirement(events) {}
    [[nodiscard]] static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStart(const PlayerView*);

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace c6::requirements
