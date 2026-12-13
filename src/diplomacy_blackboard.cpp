#include "c6/diplomacy.hpp"
#include "c6/random.hpp"

#include <algorithm>

namespace c6::diplomacy {

// Linux XP2 RVA 0x2aca960
DiplomaticModifierTracker::DiplomaticModifierTracker(const DiplomaticModifierTracker&) = default;

// Linux XP2 RVA 0x2910560
DiplomacyBlackboard& PlayerDiplomacy::GetBlackboard() { return blackboard; }

namespace {
Int Product(Int a, Int b) { return Int((std::int64_t{a} * b) >> 8); }
Int Magnitude(Int n) { return n < 0 ? Int(0u - Id(n)) : n; }

template<class T>
const T& Read(const DiplomacyBlackboard::Records<T>& rows, std::int64_t key, Int other) {
    static constexpr T empty{};
    const auto it = rows.find(key);
    return it == rows.end() ? empty : it->second.at(other);
}
} // namespace

// Linux XP2 RVA 0x2adaef0
DiplomaticModifierTracker::DiplomaticModifierTracker() = default;

// Linux XP2 RVA 0x2adccc0
bool DiplomaticModifierTracker::IsActive() const { return active; }

// Linux XP2 RVA 0x20a0960
Int DiplomaticModifierTracker::Value() const { return value; }

// Linux XP2 RVA 0x2adcd70
Int DiplomaticModifierTracker::Visibility() const { return visibility; }

// Linux XP2 RVA 0x2adcce0
const std::string& DiplomaticModifierTracker::GetName() const { return name; }

// Linux XP2 RVA 0x2adb110
void DiplomaticModifierTracker::Update() {
    elapsed = Int(Id(elapsed) + 1);
    if (active) {
        if (elapsed < increment_turns || value == maximum) return;
        elapsed = 0;
        value = Int(Id(value) + Id(increment));
        if (!increment || !maximum) value = maximum;
        else if (maximum > 0) value = std::min(value, maximum);
        else value = std::max(value, maximum);
    } else if (value && elapsed >= reduction_turns) {
        elapsed = 0;
        const Int old = value;
        if (Product(value, reduction) > 0) value = Int(Id(value) - Id(reduction));
        else value = Int(Id(value) + Id(reduction));
        if (Product(value, old) < 0) value = 0;
    }
}

// Linux XP2 RVA 0x2adaf80
bool DiplomaticModifierTracker::Initialize(Int start, Int limit, Int step, Int interval,
                                            Int decay_interval, Int decay, const std::string& label, Int access) {
    initial = start;
    maximum = limit;
    increment = step;
    increment_turns = interval;
    reduction = decay;
    reduction_turns = decay_interval;
    name = label;
    visibility = access;
    if (Product(increment, maximum) < 0) increment = Int(0u - Id(increment));
    if (Product(reduction, initial) > 0) reduction = Int(0u - Id(reduction));
    if (active && increment_turns <= 1) {
        increment = Int(Id(maximum) - Id(value));
        Update();
    }
    if (Magnitude(value) > Magnitude(maximum)) value = maximum;
    return true;
}

// Linux XP2 RVA 0x2adb2f0
void DiplomaticModifierTracker::Activate() {
    if (active) return;
    active = true;
    elapsed = 0;
    if (initial > 0) value = std::max(value, initial);
    if (initial < 0) value = std::min(value, initial);
}

// Linux XP2 RVA 0x2adb390
void DiplomaticModifierTracker::Deactivate() {
    if (!active) return;
    active = false;
    elapsed = 0;
    if (reduction_turns <= 0) value = 0;
}

// Linux XP2 RVA 0x206da50
const DiplomacyBlackboard& PlayerDiplomacy::GetBlackboard() const { return blackboard; }

// Linux XP2 RVA 0x2423810
DiplomacyBlackboard& PlayerDiplomacy::EditBlackboard() { return blackboard; }

// Linux XP2 RVA 0x2adb3c0
DiplomacyBlackboard::DiplomacyBlackboard() {
    broken_promises.fill(-1); // Also support externally populated players before Initialize.
}

// Linux XP2 RVA 0x2adb4b0
void DiplomacyBlackboard::Initialize(PlayerDiplomacy& owner, Random& gameplay, bool flag0, bool flag1) {
    player = &owner;
    trackers.resize(64);
    parameter = -1;
    parameter_q8 = 0;
    scale_q8 = 256;
    for (Int i = 0; i < 64; ++i) {
        one_sided_trade[i] = 0;
        broken_promise_count[i] = 0;
        kept_promises[i] = 0;
        no_promises[i] = 0;
        if (!flag0 && !flag1) first_impressions[i] = gameplay.Get(100);
        broken_promises[i] = -1;
        broken_pledge_count[i] = 0;
        kept_pledges[i] = 0;
        no_pledges[i] = 0;
    }
    fixed.clear();
    numbers.clear();
    flags.clear();
}

// Linux XP2 RVA 0x2adb730
void DiplomacyBlackboard::Uninitialize() { trackers.clear(); }

// Linux XP2 RVA 0x2adccd0
const PlayerDiplomacy& DiplomacyBlackboard::GetPlayer() const { return *player; }

// Linux XP2 RVA 0x2adb740
void DiplomacyBlackboard::Activate(Int other, Id modifier, Int start, Int limit, Int step, Int interval,
                                   Int decay_interval, Int decay, const std::string& label, Int access) {
    auto& entry = trackers.at(other)[modifier];
    const Int old = entry.Value();
    entry.Initialize(start, limit, step, interval, decay_interval, decay, label, access);
    if (!entry.IsActive() || start != old) entry.Activate();
}

// Linux XP2 RVA 0x2adbab0
void DiplomacyBlackboard::Deactivate(Int other, Id modifier) {
    auto& entry = trackers.at(other)[modifier];
    if (entry.IsActive()) entry.Deactivate();
}

// Linux XP2 RVA 0x2adbcb0
void DiplomacyBlackboard::Update() {
    for (auto& row : trackers)
        for (auto& [id, entry] : row) entry.Update();
}

// Linux XP2 RVA 0x20a08f0
const DiplomacyBlackboard::Trackers& DiplomacyBlackboard::GetAllDiplomaticModifiersFrom(Int other) const {
    return trackers.at(other);
}

// Linux XP2 RVA 0x2adbf40
Int DiplomacyBlackboard::GetDiplomaticModifier(Int other, Int visibility) const {
    Id sum = 0;
    for (const auto& [id, entry] : trackers.at(other))
        if (visibility == -1 || entry.Visibility() <= visibility) sum += Id(entry.Value());
    return Int(sum);
}

// Linux XP2 RVA 0x2adc090
Int DiplomacyBlackboard::GetDiplomaticModifierFrom(Int other, Int visibility, Id modifier) const {
    const auto& row = trackers.at(other);
    auto it = row.find(modifier);
    if (it == row.end() || (visibility != -1 && it->second.Visibility() > visibility)) return 0;
    return it->second.Value();
}

// Linux XP2 RVA 0x2adcf60
std::int64_t DiplomacyBlackboard::GetId(Id modifier, Id key) const {
    return std::int64_t((std::uint64_t{modifier} << 32) | key);
}

// Linux XP2 RVA 0x2adc180
void DiplomacyBlackboard::ChangeBrokenPromisesOn(Int other, Int delta, Int turn) {
    auto& count = broken_promise_count.at(other);
    count = Int(Id(count) + Id(delta));
    broken_promises.at(other) = turn;
}

// Linux XP2 RVA 0x2ab89d0
void DiplomacyBlackboard::ChangeBrokenPledgesOn(Int other, Int delta) {
    auto& count = broken_pledge_count.at(other);
    count = Int(Id(count) + Id(delta));
}

// Linux XP2 RVA 0x2423930
void DiplomacyBlackboard::ChangeKeptPromisesOn(Int other, Int delta) {
    auto& count = kept_promises.at(other);
    count = Int(Id(count) + Id(delta));
}

// Linux XP2 RVA 0x24293d0
void DiplomacyBlackboard::ChangeKeptPledgesOn(Int other, Int delta) {
    auto& count = kept_pledges.at(other);
    count = Int(Id(count) + Id(delta));
}

// Linux XP2 RVA 0x2423980
void DiplomacyBlackboard::ChangeNoPromisesOn(Int other, Int amount) {
    auto& count = no_promises.at(other);
    count = Int(Id(count) + Id(amount));
}

// Linux XP2 RVA 0x2429420
void DiplomacyBlackboard::ChangeNoPledgesOn(Int other, Int amount) {
    auto& count = no_pledges.at(other);
    count = Int(Id(count) + Id(amount));
}

// Linux XP2 RVA 0x2ab6db0
Int DiplomacyBlackboard::GetBrokenPromiseTurn(Int other) const {
    return broken_promises.at(other);
}

// Linux XP2 RVA 0x2423870
Int DiplomacyBlackboard::GetBrokenPromisesOn(Int other) const { return broken_promise_count.at(other); }

// Linux XP2 RVA 0x2423890
void DiplomacyBlackboard::ResetBrokenPromisesOn(Int other) { broken_promise_count.at(other) = 0; }

// Linux XP2 RVA 0x2423910
Int DiplomacyBlackboard::GetKeptPromisesOn(Int other) const { return kept_promises.at(other); }

// Linux XP2 RVA 0x2423960
Int DiplomacyBlackboard::GetNoPromisesOn(Int other) const { return no_promises.at(other); }

// Linux XP2 RVA 0x2429360
Int DiplomacyBlackboard::GetBrokenPledgesOn(Int other) const { return broken_pledge_count.at(other); }

// Linux XP2 RVA 0x2429380
void DiplomacyBlackboard::ResetBrokenPledgesOn(Int other) { broken_pledge_count.at(other) = 0; }

// Linux XP2 RVA 0x24293b0
Int DiplomacyBlackboard::GetKeptPledgesOn(Int other) const { return kept_pledges.at(other); }

// Linux XP2 RVA 0x2429400
Int DiplomacyBlackboard::GetNoPledgesOn(Int other) const { return no_pledges.at(other); }

// Linux XP2 RVA 0x2429450
Int DiplomacyBlackboard::GetFirstImpression(Int other) const { return first_impressions.at(other); }

// Linux XP2 RVA 0x24239b0
Int DiplomacyBlackboard::GetOneSidedTradeValueTo(Int other) const { return one_sided_trade.at(other); }

// Linux XP2 RVA 0x2adc020
void DiplomacyBlackboard::ChangeOneSidedTradeValueTo(Int other, Int amount, Int max_modifier) {
    auto& current = one_sided_trade.at(other);
    current = std::min(Int(Id(current) + Id(amount)), Int(Id(max_modifier) * 10));
}

// Linux XP2 RVA 0x2adc1d0
Int& DiplomacyBlackboard::GetFixed(Id modifier, Id key, Int other) {
    return fixed[GetId(modifier, key)].at(other);
}

// Linux XP2 RVA 0x2adc290
const Int& DiplomacyBlackboard::GetFixed(Id modifier, Id key, Int other) const {
    return Read(fixed, GetId(modifier, key), other);
}

// Linux XP2 RVA 0x2adc300
void DiplomacyBlackboard::SetFixed(Id modifier, Id key, Int other, Int value) {
    fixed[GetId(modifier, key)].at(other) = value;
}

// Linux XP2 RVA 0x2adc3d0
Id& DiplomacyBlackboard::GetUnsigned(Id modifier, Id key, Int other) {
    return numbers[GetId(modifier, key)].at(other);
}

// Linux XP2 RVA 0x2adc490
const Id& DiplomacyBlackboard::GetUnsigned(Id modifier, Id key, Int other) const {
    return Read(numbers, GetId(modifier, key), other);
}

// Linux XP2 RVA 0x2adc500
void DiplomacyBlackboard::SetUnsigned(Id modifier, Id key, Int other, Id value) {
    numbers[GetId(modifier, key)].at(other) = value;
}

// Linux XP2 RVA 0x2adc5d0
bool& DiplomacyBlackboard::GetBool(Id modifier, Id key, Int other) {
    return flags[GetId(modifier, key)].at(other);
}

// Linux XP2 RVA 0x2adc690
const bool& DiplomacyBlackboard::GetBool(Id modifier, Id key, Int other) const {
    return Read(flags, GetId(modifier, key), other);
}

// Linux XP2 RVA 0x2adc700
void DiplomacyBlackboard::SetBool(Id modifier, Id key, Int other, bool value) {
    flags[GetId(modifier, key)].at(other) = value;
}

} // namespace c6::diplomacy

#if 0 // XP2 scaffold
// GameCore::Player::DiplomacyBlackboard
// XP2 pending 0x2ac9b00
c6::diplomacy::DiplomacyBlackboard::~DiplomacyBlackboard() {
    throw "TODO: reconstruct 0x2ac9b00";
}
// XP2 pending 0x2ac9de0
GameCore::Player::DiplomacyBlackboard & c6::diplomacy::DiplomacyBlackboard::operator=(GameCore::Player::DiplomacyBlackboard &&) {
    throw "TODO: reconstruct 0x2ac9de0";
}
// XP2 pending 0x2ada980
AutoVariableString c6::diplomacy::DiplomacyBlackboard::toString() const {
    throw "TODO: reconstruct 0x2ada980";
}
// XP2 pending 0x2adb910
void c6::diplomacy::DiplomacyBlackboard::LogModifierActivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint value, GameCore::FixedPoint max, GameCore::FixedPoint accumulateAmount, int accumulateTurns, int cooldownTurns, GameCore::FixedPoint reduction) {
    throw "TODO: reconstruct 0x2adb910";
}
// XP2 pending 0x2adbe10
void c6::diplomacy::DiplomacyBlackboard::LogModifierUpdate(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint newValue) {
    throw "TODO: reconstruct 0x2adbe10";
}
// XP2 pending 0x2adbb90
void c6::diplomacy::DiplomacyBlackboard::LogModifierDeactivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name) {
    throw "TODO: reconstruct 0x2adbb90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DiplomaticModifierTracker
// XP2 pending 0x2ac9cd0
c6::diplomacy::DiplomaticModifierTracker::~DiplomaticModifierTracker() {
    throw "TODO: reconstruct 0x2ac9cd0";
}
// XP2 pending 0x2adae60
AutoVariableString c6::diplomacy::DiplomaticModifierTracker::toString() const {
    throw "TODO: reconstruct 0x2adae60";
}
#endif // XP2 scaffold
