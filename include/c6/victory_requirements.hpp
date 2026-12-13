#pragma once

#include "c6/relation_requirements.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::TouristsExceedStaycationers
public:
    // XP2 declaration 0x2395c60
    // XP2 declaration 0x2395cc0
    virtual ~TouristsExceedStaycationers();  // virtual slot 0
    // XP2 declaration 0x2395ba0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasScienceVP
public:
    // XP2 declaration 0x23f3600
    // XP2 declaration 0x23f3660
    virtual ~PlayerHasScienceVP();  // virtual slot 0
    // XP2 declaration 0x23f3390
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f3440
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
#endif // XP2 scaffold
};

class PlayerHasHighestRankInAnyVictory final : public VictoryRequirement {
public:
    // Linux XP2 RVA 0x25c64b0
    explicit PlayerHasHighestRankInAnyVictory(VictorySignals& events) : VictoryRequirement(events) {}
    [[nodiscard]] static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnGameTurnIncremented();

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasHighestRankInAnyVictory
public:
    // XP2 declaration 0x23bde00
    // XP2 declaration 0x23bde60
    virtual ~PlayerHasHighestRankInAnyVictory();  // virtual slot 0
    // XP2 declaration 0x23bdd40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerIsCloseToVictory final : public VictoryRequirement {
public:
    // Linux XP2 RVA 0x252d500
    explicit PlayerIsCloseToVictory(VictorySignals& events) : VictoryRequirement(events) {}
    [[nodiscard]] static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStart(const PlayerView*);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsCloseToVictory
public:
    // XP2 declaration 0x2385f10
    // XP2 declaration 0x2385f70
    virtual ~PlayerIsCloseToVictory();  // virtual slot 0
    // XP2 declaration 0x2386050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
