#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace GameCore { class Random; }

namespace Simulation::Diplomacy {

using Int = std::int32_t;
using Id = std::uint32_t;
}

namespace GameCore::Player {

struct Diplomacy;

struct DiplomaticModifierTracker {
    // Raw signed Q8 values. The active and inactive intervals share one counter.
    bool active = false;
    Simulation::Diplomacy::Int value = 0, elapsed = 0;
    std::string name = "Unknown";
    Simulation::Diplomacy::Int visibility = -1;
    Simulation::Diplomacy::Int initial = 0, maximum = 0, increment = 0, increment_turns = 0, reduction = 0, reduction_turns = 0;

    DiplomaticModifierTracker();
    DiplomaticModifierTracker(const DiplomaticModifierTracker&);
    DiplomaticModifierTracker& operator=(const DiplomaticModifierTracker&) = default;
    bool Initialize(Simulation::Diplomacy::Int start, Simulation::Diplomacy::Int limit, Simulation::Diplomacy::Int step, Simulation::Diplomacy::Int interval, Simulation::Diplomacy::Int decay_interval,
                    Simulation::Diplomacy::Int decay, const std::string& label, Simulation::Diplomacy::Int access);
    void Activate();
    void Deactivate();
    void Update();
    [[nodiscard]] Simulation::Diplomacy::Int Value() const;
    [[nodiscard]] Simulation::Diplomacy::Int Visibility() const;
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] const std::string& GetName() const;

public:
    // XP2 declaration 0x2ac9cd0
    ~DiplomaticModifierTracker();
    // XP2 declaration 0x2adae60
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct DiplomacyBlackboard {
    using Trackers = std::map<Simulation::Diplomacy::Id, DiplomaticModifierTracker>;
    template<class T> using Slots = std::array<T, 64>;
    template<class T> using Records = std::map<std::int64_t, Slots<T>>;

    DiplomacyBlackboard();
    DiplomacyBlackboard(const DiplomacyBlackboard&) = default;
    DiplomacyBlackboard& operator=(const DiplomacyBlackboard&) = default;
    DiplomacyBlackboard(DiplomacyBlackboard&&) = default;
    void Initialize(Diplomacy& owner, GameCore::Random& gameplay, bool flag0, bool flag1);
    void Uninitialize();
    [[nodiscard]] const Diplomacy& GetPlayer() const;
    void Activate(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Int start, Simulation::Diplomacy::Int limit, Simulation::Diplomacy::Int step, Simulation::Diplomacy::Int interval,
                  Simulation::Diplomacy::Int decay_interval, Simulation::Diplomacy::Int decay, const std::string& label, Simulation::Diplomacy::Int access);
    void Deactivate(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id modifier);
    void Update();
    [[nodiscard]] const Trackers& GetAllDiplomaticModifiersFrom(Simulation::Diplomacy::Int other) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetDiplomaticModifier(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int visibility) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetDiplomaticModifierFrom(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int visibility, Simulation::Diplomacy::Id modifier) const;

    [[nodiscard]] std::int64_t GetId(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key) const;
    Simulation::Diplomacy::Int& GetFixed(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other);
    const Simulation::Diplomacy::Int& GetFixed(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other) const;
    void SetFixed(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int value);
    Simulation::Diplomacy::Id& GetUnsigned(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other);
    const Simulation::Diplomacy::Id& GetUnsigned(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other) const;
    void SetUnsigned(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id value);
    bool& GetBool(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other);
    const bool& GetBool(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other) const;
    void SetBool(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other, bool value);

    [[nodiscard]] Simulation::Diplomacy::Int GetFirstImpression(Simulation::Diplomacy::Int other) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetOneSidedTradeValueTo(Simulation::Diplomacy::Int other) const;
    void ChangeOneSidedTradeValueTo(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int amount, Simulation::Diplomacy::Int max_modifier);
    [[nodiscard]] Simulation::Diplomacy::Int GetBrokenPromiseTurn(Simulation::Diplomacy::Int other) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetBrokenPromisesOn(Simulation::Diplomacy::Int other) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetBrokenPledgesOn(Simulation::Diplomacy::Int other) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetKeptPromisesOn(Simulation::Diplomacy::Int other) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetKeptPledgesOn(Simulation::Diplomacy::Int other) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetNoPromisesOn(Simulation::Diplomacy::Int other) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetNoPledgesOn(Simulation::Diplomacy::Int other) const;
    void ResetBrokenPromisesOn(Simulation::Diplomacy::Int other);
    void ResetBrokenPledgesOn(Simulation::Diplomacy::Int other);
    void ChangeBrokenPromisesOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int delta, Simulation::Diplomacy::Int turn);
    void ChangeBrokenPledgesOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int delta);
    void ChangeKeptPromisesOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int delta);
    void ChangeKeptPledgesOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int delta);
    void ChangeNoPromisesOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int amount);
    void ChangeNoPledgesOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int amount);

    Diplomacy* player = nullptr;
    Records<Simulation::Diplomacy::Int> fixed{};
    Records<Simulation::Diplomacy::Id> numbers{};
    Records<bool> flags{};
    std::vector<Trackers> trackers{};
    // Three serialized scalars, in stream order. Their uses are unresolved.
    Simulation::Diplomacy::Int parameter = -1, parameter_q8 = 0, scale_q8 = 256;
    Slots<Simulation::Diplomacy::Int> broken_promises{}, broken_promise_count{}, broken_pledge_count{};
    Slots<Simulation::Diplomacy::Int> kept_promises{}, kept_pledges{}, no_promises{}, no_pledges{};
    Slots<Simulation::Diplomacy::Int> first_impressions{}, one_sided_trade{};

public:
    // XP2 declaration 0x2ac9b00
    ~DiplomacyBlackboard();
    // XP2 declaration 0x2ac9de0
    DiplomacyBlackboard& operator=(DiplomacyBlackboard&&);
    // XP2 declaration 0x2ada980
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2adb910
    void LogModifierActivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint value, GameCore::FixedPoint max, GameCore::FixedPoint accumulateAmount, int accumulateTurns, int cooldownTurns, GameCore::FixedPoint reduction);
    // XP2 declaration 0x2adbb90
    void LogModifierDeactivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name);
    // XP2 declaration 0x2adbe10
    void LogModifierUpdate(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint newValue);
};

} // namespace GameCore::Player
