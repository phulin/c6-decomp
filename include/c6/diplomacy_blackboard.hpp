#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace c6 { class Random; }

namespace c6::diplomacy {

using Int = std::int32_t;
using Id = std::uint32_t;
struct PlayerDiplomacy;

struct DiplomaticModifierTracker {
    // Raw signed Q8 values. The active and inactive intervals share one counter.
    bool active = false;
    Int value = 0, elapsed = 0;
    std::string name = "Unknown";
    Int visibility = -1;
    Int initial = 0, maximum = 0, increment = 0, increment_turns = 0, reduction = 0, reduction_turns = 0;

    DiplomaticModifierTracker();
    DiplomaticModifierTracker(const DiplomaticModifierTracker&);
    DiplomaticModifierTracker& operator=(const DiplomaticModifierTracker&) = default;
    bool Initialize(Int start, Int limit, Int step, Int interval, Int decay_interval,
                    Int decay, const std::string& label, Int access);
    void Activate();
    void Deactivate();
    void Update();
    [[nodiscard]] Int Value() const;
    [[nodiscard]] Int Visibility() const;
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] const std::string& GetName() const;

#if 0 // XP2 scaffold
// GameCore::Player::DiplomaticModifierTracker
public:
    // XP2 declaration 0x2ac9cd0
    ~DiplomaticModifierTracker();
    // XP2 declaration 0x2adae60
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct DiplomacyBlackboard {
    using Trackers = std::map<Id, DiplomaticModifierTracker>;
    template<class T> using Slots = std::array<T, 64>;
    template<class T> using Records = std::map<std::int64_t, Slots<T>>;

    DiplomacyBlackboard();
    void Initialize(PlayerDiplomacy& owner, Random& gameplay, bool flag0, bool flag1);
    void Uninitialize();
    [[nodiscard]] const PlayerDiplomacy& GetPlayer() const;
    void Activate(Int other, Id modifier, Int start, Int limit, Int step, Int interval,
                  Int decay_interval, Int decay, const std::string& label, Int access);
    void Deactivate(Int other, Id modifier);
    void Update();
    [[nodiscard]] const Trackers& GetAllDiplomaticModifiersFrom(Int other) const;
    [[nodiscard]] Int GetDiplomaticModifier(Int other, Int visibility) const;
    [[nodiscard]] Int GetDiplomaticModifierFrom(Int other, Int visibility, Id modifier) const;

    [[nodiscard]] std::int64_t GetId(Id modifier, Id key) const;
    Int& GetFixed(Id modifier, Id key, Int other);
    const Int& GetFixed(Id modifier, Id key, Int other) const;
    void SetFixed(Id modifier, Id key, Int other, Int value);
    Id& GetUnsigned(Id modifier, Id key, Int other);
    const Id& GetUnsigned(Id modifier, Id key, Int other) const;
    void SetUnsigned(Id modifier, Id key, Int other, Id value);
    bool& GetBool(Id modifier, Id key, Int other);
    const bool& GetBool(Id modifier, Id key, Int other) const;
    void SetBool(Id modifier, Id key, Int other, bool value);

    [[nodiscard]] Int GetFirstImpression(Int other) const;
    [[nodiscard]] Int GetOneSidedTradeValueTo(Int other) const;
    void ChangeOneSidedTradeValueTo(Int other, Int amount, Int max_modifier);
    [[nodiscard]] Int GetBrokenPromiseTurn(Int other) const;
    [[nodiscard]] Int GetBrokenPromisesOn(Int other) const;
    [[nodiscard]] Int GetBrokenPledgesOn(Int other) const;
    [[nodiscard]] Int GetKeptPromisesOn(Int other) const;
    [[nodiscard]] Int GetKeptPledgesOn(Int other) const;
    [[nodiscard]] Int GetNoPromisesOn(Int other) const;
    [[nodiscard]] Int GetNoPledgesOn(Int other) const;
    void ResetBrokenPromisesOn(Int other);
    void ResetBrokenPledgesOn(Int other);
    void ChangeBrokenPromisesOn(Int other, Int delta, Int turn);
    void ChangeBrokenPledgesOn(Int other, Int delta);
    void ChangeKeptPromisesOn(Int other, Int delta);
    void ChangeKeptPledgesOn(Int other, Int delta);
    void ChangeNoPromisesOn(Int other, Int amount);
    void ChangeNoPledgesOn(Int other, Int amount);

    PlayerDiplomacy* player = nullptr;
    Records<Int> fixed{};
    Records<Id> numbers{};
    Records<bool> flags{};
    std::vector<Trackers> trackers{};
    // Three serialized scalars, in stream order. Their uses are unresolved.
    Int parameter = -1, parameter_q8 = 0, scale_q8 = 256;
    Slots<Int> broken_promises{}, broken_promise_count{}, broken_pledge_count{};
    Slots<Int> kept_promises{}, kept_pledges{}, no_promises{}, no_pledges{};
    Slots<Int> first_impressions{}, one_sided_trade{};

#if 0 // XP2 scaffold
// GameCore::Player::DiplomacyBlackboard
public:
    // XP2 declaration 0x2ac9b00
    ~DiplomacyBlackboard();
    // XP2 declaration 0x2ac9de0
    GameCore::Player::DiplomacyBlackboard & operator=(GameCore::Player::DiplomacyBlackboard &&);
    // No separate body
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2ada980
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x2adb910
    void LogModifierActivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint value, GameCore::FixedPoint max, GameCore::FixedPoint accumulateAmount, int accumulateTurns, int cooldownTurns, GameCore::FixedPoint reduction);
    // XP2 declaration 0x2adbe10
    void LogModifierUpdate(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint newValue);
    // XP2 declaration 0x2adbb90
    void LogModifierDeactivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name);
#endif // XP2 scaffold
};

} // namespace c6::diplomacy
