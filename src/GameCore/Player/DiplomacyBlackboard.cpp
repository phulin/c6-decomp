#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Random.hpp"

#include <algorithm>

namespace GameCore::Player {

// Linux XP2 RVA 0x2aca960
DiplomaticModifierTracker::DiplomaticModifierTracker(const DiplomaticModifierTracker&) = default;

// Linux XP2 RVA 0x2910560
DiplomacyBlackboard& Diplomacy::GetBlackboard() { return blackboard; }

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

namespace {
Int Product(Int a, Int b) { return Int((std::int64_t{a} * b) >> 8); }
Int Magnitude(Int n) { return n < 0 ? Int(0u - Id(n)) : n; }

template<class T>
const T& Read(const GameCore::Player::DiplomacyBlackboard::Records<T>& rows, std::int64_t key, Int other) {
    static constexpr T empty{};
    const auto it = rows.find(key);
    return it == rows.end() ? empty : it->second.at(other);
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2adaef0
DiplomaticModifierTracker::DiplomaticModifierTracker() = default;

// Linux XP2 RVA 0x2adccc0
bool DiplomaticModifierTracker::IsActive() const { return active; }

// Linux XP2 RVA 0x20a0960
Simulation::Diplomacy::Int DiplomaticModifierTracker::Value() const { return value; }

// Linux XP2 RVA 0x2adcd70
Simulation::Diplomacy::Int DiplomaticModifierTracker::Visibility() const { return visibility; }

// Linux XP2 RVA 0x2adcce0
const std::string& DiplomaticModifierTracker::GetName() const { return name; }

// Linux XP2 RVA 0x2adb110
void DiplomaticModifierTracker::Update() {
    elapsed = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(elapsed) + 1);
    if (active) {
        if (elapsed < increment_turns || value == maximum) return;
        elapsed = 0;
        value = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(value) + Simulation::Diplomacy::Id(increment));
        if (!increment || !maximum) value = maximum;
        else if (maximum > 0) value = std::min(value, maximum);
        else value = std::max(value, maximum);
    } else if (value && elapsed >= reduction_turns) {
        elapsed = 0;
        const Simulation::Diplomacy::Int old = value;
        if (Simulation::Diplomacy::Product(value, reduction) > 0) value = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(value) - Simulation::Diplomacy::Id(reduction));
        else value = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(value) + Simulation::Diplomacy::Id(reduction));
        if (Simulation::Diplomacy::Product(value, old) < 0) value = 0;
    }
}

// Linux XP2 RVA 0x2adaf80
bool DiplomaticModifierTracker::Initialize(Simulation::Diplomacy::Int start, Simulation::Diplomacy::Int limit, Simulation::Diplomacy::Int step, Simulation::Diplomacy::Int interval,
                                            Simulation::Diplomacy::Int decay_interval, Simulation::Diplomacy::Int decay, const std::string& label, Simulation::Diplomacy::Int access) {
    initial = start;
    maximum = limit;
    increment = step;
    increment_turns = interval;
    reduction = decay;
    reduction_turns = decay_interval;
    name = label;
    visibility = access;
    if (Simulation::Diplomacy::Product(increment, maximum) < 0) increment = Simulation::Diplomacy::Int(0u - Simulation::Diplomacy::Id(increment));
    if (Simulation::Diplomacy::Product(reduction, initial) > 0) reduction = Simulation::Diplomacy::Int(0u - Simulation::Diplomacy::Id(reduction));
    if (active && increment_turns <= 1) {
        increment = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(maximum) - Simulation::Diplomacy::Id(value));
        Update();
    }
    if (Simulation::Diplomacy::Magnitude(value) > Simulation::Diplomacy::Magnitude(maximum)) value = maximum;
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
const DiplomacyBlackboard& Diplomacy::GetBlackboard() const { return blackboard; }

// Linux XP2 RVA 0x2423810
DiplomacyBlackboard& Diplomacy::EditBlackboard() { return blackboard; }

// Linux XP2 RVA 0x2adb3c0
DiplomacyBlackboard::DiplomacyBlackboard() {
    broken_promises.fill(-1); // Also support externally populated players before Initialize.
}

// Linux XP2 RVA 0x2adb4b0
void DiplomacyBlackboard::Initialize(Diplomacy& owner, GameCore::Random& gameplay, bool flag0, bool flag1) {
    player = &owner;
    trackers.resize(64);
    parameter = -1;
    parameter_q8 = 0;
    scale_q8 = 256;
    for (Simulation::Diplomacy::Int i = 0; i < 64; ++i) {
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
const Diplomacy& DiplomacyBlackboard::GetPlayer() const { return *player; }

// Linux XP2 RVA 0x2adb740
void DiplomacyBlackboard::Activate(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Int start, Simulation::Diplomacy::Int limit, Simulation::Diplomacy::Int step, Simulation::Diplomacy::Int interval,
                                   Simulation::Diplomacy::Int decay_interval, Simulation::Diplomacy::Int decay, const std::string& label, Simulation::Diplomacy::Int access) {
    auto& entry = trackers.at(other)[modifier];
    const Simulation::Diplomacy::Int old = entry.Value();
    entry.Initialize(start, limit, step, interval, decay_interval, decay, label, access);
    if (!entry.IsActive() || start != old) entry.Activate();
}

// Linux XP2 RVA 0x2adbab0
void DiplomacyBlackboard::Deactivate(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id modifier) {
    auto& entry = trackers.at(other)[modifier];
    if (entry.IsActive()) entry.Deactivate();
}

// Linux XP2 RVA 0x2adbcb0
void DiplomacyBlackboard::Update() {
    for (auto& row : trackers)
        for (auto& [id, entry] : row) entry.Update();
}

// Linux XP2 RVA 0x20a08f0
const DiplomacyBlackboard::Trackers& DiplomacyBlackboard::GetAllDiplomaticModifiersFrom(Simulation::Diplomacy::Int other) const {
    return trackers.at(other);
}

// Linux XP2 RVA 0x2adbf40
Simulation::Diplomacy::Int DiplomacyBlackboard::GetDiplomaticModifier(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int visibility) const {
    Simulation::Diplomacy::Id sum = 0;
    for (const auto& [id, entry] : trackers.at(other))
        if (visibility == -1 || entry.Visibility() <= visibility) sum += Simulation::Diplomacy::Id(entry.Value());
    return Simulation::Diplomacy::Int(sum);
}

// Linux XP2 RVA 0x2adc090
Simulation::Diplomacy::Int DiplomacyBlackboard::GetDiplomaticModifierFrom(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int visibility, Simulation::Diplomacy::Id modifier) const {
    const auto& row = trackers.at(other);
    auto it = row.find(modifier);
    if (it == row.end() || (visibility != -1 && it->second.Visibility() > visibility)) return 0;
    return it->second.Value();
}

// Linux XP2 RVA 0x2adcf60
std::int64_t DiplomacyBlackboard::GetId(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key) const {
    return std::int64_t((std::uint64_t{modifier} << 32) | key);
}

// Linux XP2 RVA 0x2adc180
void DiplomacyBlackboard::ChangeBrokenPromisesOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int delta, Simulation::Diplomacy::Int turn) {
    auto& count = broken_promise_count.at(other);
    count = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(count) + Simulation::Diplomacy::Id(delta));
    broken_promises.at(other) = turn;
}

// Linux XP2 RVA 0x2ab89d0
void DiplomacyBlackboard::ChangeBrokenPledgesOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int delta) {
    auto& count = broken_pledge_count.at(other);
    count = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(count) + Simulation::Diplomacy::Id(delta));
}

// Linux XP2 RVA 0x2423930
void DiplomacyBlackboard::ChangeKeptPromisesOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int delta) {
    auto& count = kept_promises.at(other);
    count = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(count) + Simulation::Diplomacy::Id(delta));
}

// Linux XP2 RVA 0x24293d0
void DiplomacyBlackboard::ChangeKeptPledgesOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int delta) {
    auto& count = kept_pledges.at(other);
    count = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(count) + Simulation::Diplomacy::Id(delta));
}

// Linux XP2 RVA 0x2423980
void DiplomacyBlackboard::ChangeNoPromisesOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int amount) {
    auto& count = no_promises.at(other);
    count = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(count) + Simulation::Diplomacy::Id(amount));
}

// Linux XP2 RVA 0x2429420
void DiplomacyBlackboard::ChangeNoPledgesOn(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int amount) {
    auto& count = no_pledges.at(other);
    count = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(count) + Simulation::Diplomacy::Id(amount));
}

// Linux XP2 RVA 0x2ab6db0
Simulation::Diplomacy::Int DiplomacyBlackboard::GetBrokenPromiseTurn(Simulation::Diplomacy::Int other) const {
    return broken_promises.at(other);
}

// Linux XP2 RVA 0x2423870
Simulation::Diplomacy::Int DiplomacyBlackboard::GetBrokenPromisesOn(Simulation::Diplomacy::Int other) const { return broken_promise_count.at(other); }

// Linux XP2 RVA 0x2423890
void DiplomacyBlackboard::ResetBrokenPromisesOn(Simulation::Diplomacy::Int other) { broken_promise_count.at(other) = 0; }

// Linux XP2 RVA 0x2423910
Simulation::Diplomacy::Int DiplomacyBlackboard::GetKeptPromisesOn(Simulation::Diplomacy::Int other) const { return kept_promises.at(other); }

// Linux XP2 RVA 0x2423960
Simulation::Diplomacy::Int DiplomacyBlackboard::GetNoPromisesOn(Simulation::Diplomacy::Int other) const { return no_promises.at(other); }

// Linux XP2 RVA 0x2429360
Simulation::Diplomacy::Int DiplomacyBlackboard::GetBrokenPledgesOn(Simulation::Diplomacy::Int other) const { return broken_pledge_count.at(other); }

// Linux XP2 RVA 0x2429380
void DiplomacyBlackboard::ResetBrokenPledgesOn(Simulation::Diplomacy::Int other) { broken_pledge_count.at(other) = 0; }

// Linux XP2 RVA 0x24293b0
Simulation::Diplomacy::Int DiplomacyBlackboard::GetKeptPledgesOn(Simulation::Diplomacy::Int other) const { return kept_pledges.at(other); }

// Linux XP2 RVA 0x2429400
Simulation::Diplomacy::Int DiplomacyBlackboard::GetNoPledgesOn(Simulation::Diplomacy::Int other) const { return no_pledges.at(other); }

// Linux XP2 RVA 0x2429450
Simulation::Diplomacy::Int DiplomacyBlackboard::GetFirstImpression(Simulation::Diplomacy::Int other) const { return first_impressions.at(other); }

// Linux XP2 RVA 0x24239b0
Simulation::Diplomacy::Int DiplomacyBlackboard::GetOneSidedTradeValueTo(Simulation::Diplomacy::Int other) const { return one_sided_trade.at(other); }

// Linux XP2 RVA 0x2adc020
void DiplomacyBlackboard::ChangeOneSidedTradeValueTo(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int amount, Simulation::Diplomacy::Int max_modifier) {
    auto& current = one_sided_trade.at(other);
    current = std::min(Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(current) + Simulation::Diplomacy::Id(amount)), Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(max_modifier) * 10));
}

// Linux XP2 RVA 0x2adc1d0
Simulation::Diplomacy::Int& DiplomacyBlackboard::GetFixed(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other) {
    return fixed[GetId(modifier, key)].at(other);
}

// Linux XP2 RVA 0x2adc290
const Simulation::Diplomacy::Int& DiplomacyBlackboard::GetFixed(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other) const {
    return Simulation::Diplomacy::Read(fixed, GetId(modifier, key), other);
}

// Linux XP2 RVA 0x2adc300
void DiplomacyBlackboard::SetFixed(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int value) {
    fixed[GetId(modifier, key)].at(other) = value;
}

// Linux XP2 RVA 0x2adc3d0
Simulation::Diplomacy::Id& DiplomacyBlackboard::GetUnsigned(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other) {
    return numbers[GetId(modifier, key)].at(other);
}

// Linux XP2 RVA 0x2adc490
const Simulation::Diplomacy::Id& DiplomacyBlackboard::GetUnsigned(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other) const {
    return Simulation::Diplomacy::Read(numbers, GetId(modifier, key), other);
}

// Linux XP2 RVA 0x2adc500
void DiplomacyBlackboard::SetUnsigned(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id value) {
    numbers[GetId(modifier, key)].at(other) = value;
}

// Linux XP2 RVA 0x2adc5d0
bool& DiplomacyBlackboard::GetBool(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other) {
    return flags[GetId(modifier, key)].at(other);
}

// Linux XP2 RVA 0x2adc690
const bool& DiplomacyBlackboard::GetBool(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other) const {
    return Simulation::Diplomacy::Read(flags, GetId(modifier, key), other);
}

// Linux XP2 RVA 0x2adc700
void DiplomacyBlackboard::SetBool(Simulation::Diplomacy::Id modifier, Simulation::Diplomacy::Id key, Simulation::Diplomacy::Int other, bool value) {
    flags[GetId(modifier, key)].at(other) = value;
}

// XP2 pending 0x2ac9b00
void DiplomacyBlackboard::Destruct() {
    /* XP2 assembly
    0x2ac9b00: push   rbx
    0x2ac9b01: mov    rbx,rdi
    0x2ac9b04: lea    rdi,[rbx+0x98]
    0x2ac9b0b: call   1e32920 <Types::Vector<eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2ac9b10: lea    rdi,[rbx+0x68]
    0x2ac9b14: call   1e1c220 <eastl::rbtree<long, eastl::pair<long const, Types::StaticArray<bool, 64ul> >, eastl::less<long>, eastl::allocator, eastl::use_first<eastl::pair<long const, Types::StaticArray<bool, 64ul> > >, true, true>::~rbtree()@plt>
    0x2ac9b19: lea    rdi,[rbx+0x38]
    0x2ac9b1d: call   1fae560 <eastl::rbtree<long, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> >, eastl::less<long>, eastl::allocator, eastl::use_first<eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > >, true, true>::~rbtree()@plt>
    0x2ac9b22: lea    rdi,[rbx+0x8]
    0x2ac9b26: call   1f3e920 <eastl::rbtree<long, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> >, eastl::less<long>, eastl::allocator, eastl::use_first<eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > >, true, true>::~rbtree()@plt>
    0x2ac9b2b: mov    rdi,rbx
    0x2ac9b2e: pop    rbx
    0x2ac9b2f: jmp    1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    */
    ::xp2::unimplemented(0x2ac9b00);
}

// XP2 pending 0x2ac9de0
GameCore::Player::DiplomacyBlackboard & DiplomacyBlackboard::Assign(GameCore::Player::DiplomacyBlackboard &&) {
    /* XP2 assembly
    0x2ac9de0: push   r14
    0x2ac9de2: push   rbx
    0x2ac9de3: push   rax
    0x2ac9de4: mov    rbx,rsi
    0x2ac9de7: mov    r14,rdi
    0x2ac9dea: call   1efe620 <GameCore::ParentPtr<GameCore::Player::Instance>::operator=(GameCore::ParentPtr<GameCore::Player::Instance> const&)@plt>
    0x2ac9def: lea    rdi,[r14+0x8]
    0x2ac9df3: lea    rsi,[rbx+0x8]
    0x2ac9df7: call   1ed2ee0 <eastl::map<long, Types::StaticArray<FixedPointT<8u>, 64ul>, eastl::less<long>, eastl::allocator>::operator=(eastl::map<long, Types::StaticArray<FixedPointT<8u>, 64ul>, eastl::less<long>, eastl::allocator> const&)@plt>
    0x2ac9dfc: lea    rdi,[r14+0x38]
    0x2ac9e00: lea    rsi,[rbx+0x38]
    0x2ac9e04: call   1e65a50 <eastl::map<long, Types::StaticArray<unsigned int, 64ul>, eastl::less<long>, eastl::allocator>::operator=(eastl::map<long, Types::StaticArray<unsigned int, 64ul>, eastl::less<long>, eastl::allocator> const&)@plt>
    0x2ac9e09: lea    rdi,[r14+0x68]
    0x2ac9e0d: lea    rsi,[rbx+0x68]
    0x2ac9e11: call   1ed4710 <eastl::map<long, Types::StaticArray<bool, 64ul>, eastl::less<long>, eastl::allocator>::operator=(eastl::map<long, Types::StaticArray<bool, 64ul>, eastl::less<long>, eastl::allocator> const&)@plt>
    0x2ac9e16: lea    rdi,[r14+0x98]
    0x2ac9e1d: lea    rsi,[rbx+0x98]
    0x2ac9e24: call   1f0f6a0 <Types::Vector<eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2ac9e29: mov    eax,DWORD PTR [rbx+0xb0]
    0x2ac9e2f: mov    DWORD PTR [r14+0xb0],eax
    0x2ac9e36: lea    rdi,[r14+0xb4]
    0x2ac9e3d: lea    rsi,[rbx+0xb4]
    0x2ac9e44: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2ac9e49: lea    rdi,[r14+0xb8]
    0x2ac9e50: lea    rsi,[rbx+0xb8]
    0x2ac9e57: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2ac9e5c: lea    rdi,[r14+0xbc]
    0x2ac9e63: add    rbx,0xbc
    0x2ac9e6a: mov    edx,0x900
    0x2ac9e6f: mov    rsi,rbx
    0x2ac9e72: call   1e25e30 <memcpy@plt>
    0x2ac9e77: mov    rax,r14
    0x2ac9e7a: add    rsp,0x8
    0x2ac9e7e: pop    rbx
    0x2ac9e7f: pop    r14
    0x2ac9e81: ret
    */
    ::xp2::unimplemented(0x2ac9de0);
}

// XP2 pending 0x2ada980
AutoVariableString DiplomacyBlackboard::toString() const {
    /* XP2 assembly
    0x2ada980: push   rbp
    0x2ada981: push   r15
    0x2ada983: push   r14
    0x2ada985: push   r13
    0x2ada987: push   r12
    0x2ada989: push   rbx
    0x2ada98a: sub    rsp,0x78
    0x2ada98e: mov    rbp,rsi
    0x2ada991: mov    r13,rdi
    0x2ada994: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ada999: mov    esi,0x2000
    0x2ada99e: mov    rdi,r13
    0x2ada9a1: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ada9a6: mov    ebx,DWORD PTR [rbp+0xb0]
    0x2ada9ac: lea    rdi,[rbp+0xb8]
    0x2ada9b3: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ada9b8: cvtss2sd xmm0,xmm0
    0x2ada9bc: movsd  QWORD PTR [rsp+0x10],xmm0
    0x2ada9c2: lea    rdi,[rbp+0xb4]
    0x2ada9c9: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2ada9ce: cvtss2sd xmm1,xmm0
    0x2ada9d2: lea    rsi,[rip+0x482c38]        # 2f5d611 <Serialization::CurrentVersion+0x115>
    0x2ada9d9: mov    al,0x2
    0x2ada9db: mov    rdi,r13
    0x2ada9de: mov    edx,ebx
    0x2ada9e0: movsd  xmm0,QWORD PTR [rsp+0x10]
    0x2ada9e6: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ada9eb: mov    QWORD PTR [rsp+0x18],rbp
    0x2ada9f0: lea    rbx,[rbp+0x98]
    0x2ada9f7: mov    rdi,rbx
    0x2ada9fa: call   1f91c10 <Types::Vector<eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2ada9ff: mov    rbp,rax
    0x2adaa02: mov    rdi,rbx
    0x2adaa05: call   1f3b490 <Types::Vector<eastl::map<unsigned int, GameCore::Player::DiplomaticModifierTracker, eastl::less<unsigned int>, eastl::allocator>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2adaa0a: mov    QWORD PTR [rsp+0x10],rax
    0x2adaa0f: cmp    rbp,rax
    0x2adaa12: je     2adaacf
    0x2adaa18: lea    rbx,[rip+0x482c1b]        # 2f5d63a <Serialization::CurrentVersion+0x13e>
    0x2adaa1f: lea    r12,[rsp+0x8]
    0x2adaa24: lea    r14,[rsp+0x28]
    0x2adaa29: xor    edx,edx
    0x2adaa2b: xor    eax,eax
    0x2adaa2d: mov    rdi,r13
    0x2adaa30: mov    rsi,rbx
    0x2adaa33: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2adaa38: mov    rdi,rbp
    0x2adaa3b: call   1ed9090 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> >, true, true>::begin() const@plt>
    0x2adaa40: mov    QWORD PTR [rsp+0x8],rax
    0x2adaa45: mov    rdi,rbp
    0x2adaa48: call   1f3f9c0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> >, true, true>::end() const@plt>
    0x2adaa4d: mov    QWORD PTR [rsp+0x20],rax
    0x2adaa52: jmp    2adaa60
    0x2adaa54: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2adaa60: mov    rdi,r12
    0x2adaa63: lea    rsi,[rsp+0x20]
    0x2adaa68: call   1f107e0 <bool eastl::operator!=<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const*, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const&>(eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const*, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const&> const&, eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const*, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const&> const&)@plt>
    0x2adaa6d: test   al,al
    0x2adaa6f: je     2adaac0
    0x2adaa71: mov    rdi,r12
    0x2adaa74: call   1f83b00 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const*, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const&>::operator*() const@plt>
    0x2adaa79: mov    r15d,DWORD PTR [rax]
    0x2adaa7c: lea    rsi,[rax+0x8]
    0x2adaa80: mov    rdi,r14
    0x2adaa83: call   1f52290 <GameCore::Player::DiplomaticModifierTracker::toString() const@plt>
    0x2adaa88: mov    rdi,r14
    0x2adaa8b: call   1f1d630 <eastl::basic_string<char, eastl::allocator>::c_str() const@plt>
    0x2adaa90: mov    rcx,rax
    0x2adaa93: xor    eax,eax
    0x2adaa95: mov    rdi,r13
    0x2adaa98: lea    rsi,[rip+0x482bac]        # 2f5d64b <Serialization::CurrentVersion+0x14f>
    0x2adaa9f: mov    edx,r15d
    0x2adaaa2: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2adaaa7: mov    rdi,r14
    0x2adaaaa: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2adaaaf: mov    rdi,r12
    0x2adaab2: call   1e6c450 <eastl::rbtree_iterator<eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker>, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const*, eastl::pair<unsigned int const, GameCore::Player::DiplomaticModifierTracker> const&>::operator++()@plt>
    0x2adaab7: jmp    2adaa60
    0x2adaab9: nop    DWORD PTR [rax+0x0]
    0x2adaac0: add    rbp,0x30
    0x2adaac4: cmp    rbp,QWORD PTR [rsp+0x10]
    0x2adaac9: jne    2adaa29
    0x2adaacf: mov    r12,QWORD PTR [rsp+0x18]
    0x2adaad4: lea    rbx,[r12+0x8]
    0x2adaad9: mov    rdi,rbx
    0x2adaadc: call   1eaa8f0 <eastl::rbtree<long, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> >, eastl::less<long>, eastl::allocator, eastl::use_first<eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > >, true, true>::begin() const@plt>
    0x2adaae1: mov    QWORD PTR [rsp+0x28],rax
    0x2adaae6: mov    rdi,rbx
    0x2adaae9: call   1f978b0 <eastl::rbtree<long, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> >, eastl::less<long>, eastl::allocator, eastl::use_first<eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > >, true, true>::end() const@plt>
    0x2adaaee: mov    QWORD PTR [rsp+0x8],rax
    0x2adaaf3: lea    rdi,[rsp+0x28]
    0x2adaaf8: lea    rsi,[rsp+0x8]
    0x2adaafd: call   1f58440 <bool eastl::operator!=<eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> >, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const*, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const&>(eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> >, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const*, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const&> const&, eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> >, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const*, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const&> const&)@plt>
    0x2adab02: test   al,al
    0x2adab04: je     2adab62
    0x2adab06: lea    rbx,[rsp+0x28]
    0x2adab0b: lea    r15,[rip+0x482b43]        # 2f5d655 <Serialization::CurrentVersion+0x159>
    0x2adab12: lea    r14,[rsp+0x8]
    0x2adab17: nop    WORD PTR [rax+rax*1+0x0]
    0x2adab20: mov    rdi,rbx
    0x2adab23: call   1ece3c0 <eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> >, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const*, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const&>::operator*() const@plt>
    0x2adab28: mov    rbp,rax
    0x2adab2b: mov    rdx,QWORD PTR [rbp+0x0]
    0x2adab2f: xor    eax,eax
    0x2adab31: mov    rdi,r13
    0x2adab34: mov    rsi,r15
    0x2adab37: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2adab3c: add    rbp,0x8
    0x2adab40: mov    rdi,r13
    0x2adab43: mov    rsi,rbp
    0x2adab46: call   1e0fd10 <AutoVariableString& operator<< <FixedPointT<8u>, 64ul>(AutoVariableString&, Types::StaticArray<FixedPointT<8u>, 64ul> const&)@plt>
    0x2adab4b: mov    rdi,rbx
    0x2adab4e: call   1ee2c10 <eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> >, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const*, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const&>::operator++()@plt>
    0x2adab53: mov    rdi,rbx
    0x2adab56: mov    rsi,r14
    0x2adab59: call   1f58440 <bool eastl::operator!=<eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> >, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const*, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const&>(eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> >, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const*, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const&> const&, eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> >, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const*, eastl::pair<long const, Types::StaticArray<FixedPointT<8u>, 64ul> > const&> const&)@plt>
    0x2adab5e: test   al,al
    0x2adab60: jne    2adab20
    0x2adab62: lea    rbx,[r12+0x38]
    0x2adab67: mov    rdi,rbx
    0x2adab6a: call   1e05c00 <eastl::rbtree<long, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> >, eastl::less<long>, eastl::allocator, eastl::use_first<eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > >, true, true>::begin() const@plt>
    0x2adab6f: mov    QWORD PTR [rsp+0x28],rax
    0x2adab74: mov    rdi,rbx
    0x2adab77: call   1e64820 <eastl::rbtree<long, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> >, eastl::less<long>, eastl::allocator, eastl::use_first<eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > >, true, true>::end() const@plt>
    0x2adab7c: mov    QWORD PTR [rsp+0x8],rax
    0x2adab81: lea    rdi,[rsp+0x28]
    0x2adab86: lea    rsi,[rsp+0x8]
    0x2adab8b: call   1e74fb0 <bool eastl::operator!=<eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> >, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const*, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const&>(eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> >, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const*, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const&> const&, eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> >, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const*, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const&> const&)@plt>
    0x2adab90: test   al,al
    0x2adab92: je     2adabf2
    0x2adab94: lea    rbx,[rsp+0x28]
    0x2adab99: lea    r15,[rip+0x482abd]        # 2f5d65d <Serialization::CurrentVersion+0x161>
    0x2adaba0: lea    r14,[rsp+0x8]
    0x2adaba5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2adabb0: mov    rdi,rbx
    0x2adabb3: call   1f06340 <eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> >, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const*, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const&>::operator*() const@plt>
    0x2adabb8: mov    rbp,rax
    0x2adabbb: mov    rdx,QWORD PTR [rbp+0x0]
    0x2adabbf: xor    eax,eax
    0x2adabc1: mov    rdi,r13
    0x2adabc4: mov    rsi,r15
    0x2adabc7: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2adabcc: add    rbp,0x8
    0x2adabd0: mov    rdi,r13
    0x2adabd3: mov    rsi,rbp
    0x2adabd6: call   1e48450 <AutoVariableString& operator<< <unsigned int, 64ul>(AutoVariableString&, Types::StaticArray<unsigned int, 64ul> const&)@plt>
    0x2adabdb: mov    rdi,rbx
    0x2adabde: call   1e3ae40 <eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> >, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const*, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const&>::operator++()@plt>
    0x2adabe3: mov    rdi,rbx
    0x2adabe6: mov    rsi,r14
    0x2adabe9: call   1e74fb0 <bool eastl::operator!=<eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> >, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const*, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const&>(eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> >, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const*, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const&> const&, eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> >, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const*, eastl::pair<long const, Types::StaticArray<unsigned int, 64ul> > const&> const&)@plt>
    0x2adabee: test   al,al
    0x2adabf0: jne    2adabb0
    0x2adabf2: lea    rbx,[r12+0x68]
    0x2adabf7: mov    rdi,rbx
    0x2adabfa: call   1f56cc0 <eastl::rbtree<long, eastl::pair<long const, Types::StaticArray<bool, 64ul> >, eastl::less<long>, eastl::allocator, eastl::use_first<eastl::pair<long const, Types::StaticArray<bool, 64ul> > >, true, true>::begin() const@plt>
    0x2adabff: mov    QWORD PTR [rsp+0x28],rax
    0x2adac04: mov    rdi,rbx
    0x2adac07: call   1edde20 <eastl::rbtree<long, eastl::pair<long const, Types::StaticArray<bool, 64ul> >, eastl::less<long>, eastl::allocator, eastl::use_first<eastl::pair<long const, Types::StaticArray<bool, 64ul> > >, true, true>::end() const@plt>
    0x2adac0c: mov    QWORD PTR [rsp+0x8],rax
    0x2adac11: lea    rdi,[rsp+0x28]
    0x2adac16: lea    rsi,[rsp+0x8]
    0x2adac1b: call   1e2d030 <bool eastl::operator!=<eastl::pair<long const, Types::StaticArray<bool, 64ul> >, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const*, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const&>(eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<bool, 64ul> >, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const*, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const&> const&, eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<bool, 64ul> >, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const*, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const&> const&)@plt>
    0x2adac20: test   al,al
    0x2adac22: je     2adac82
    0x2adac24: lea    rbx,[rsp+0x28]
    0x2adac29: lea    r15,[rip+0x482a36]        # 2f5d666 <Serialization::CurrentVersion+0x16a>
    0x2adac30: lea    r14,[rsp+0x8]
    0x2adac35: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2adac40: mov    rdi,rbx
    0x2adac43: call   1e5e580 <eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<bool, 64ul> >, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const*, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const&>::operator*() const@plt>
    0x2adac48: mov    rbp,rax
    0x2adac4b: mov    rdx,QWORD PTR [rbp+0x0]
    0x2adac4f: xor    eax,eax
    0x2adac51: mov    rdi,r13
    0x2adac54: mov    rsi,r15
    0x2adac57: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2adac5c: add    rbp,0x8
    0x2adac60: mov    rdi,r13
    0x2adac63: mov    rsi,rbp
    0x2adac66: call   1e309f0 <AutoVariableString& operator<< <bool, 64ul>(AutoVariableString&, Types::StaticArray<bool, 64ul> const&)@plt>
    0x2adac6b: mov    rdi,rbx
    0x2adac6e: call   1f73970 <eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<bool, 64ul> >, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const*, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const&>::operator++()@plt>
    0x2adac73: mov    rdi,rbx
    0x2adac76: mov    rsi,r14
    0x2adac79: call   1e2d030 <bool eastl::operator!=<eastl::pair<long const, Types::StaticArray<bool, 64ul> >, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const*, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const&>(eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<bool, 64ul> >, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const*, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const&> const&, eastl::rbtree_iterator<eastl::pair<long const, Types::StaticArray<bool, 64ul> >, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const*, eastl::pair<long const, Types::StaticArray<bool, 64ul> > const&> const&)@plt>
    0x2adac7e: test   al,al
    0x2adac80: jne    2adac40
    0x2adac82: lea    rax,[r12+0xbc]
    0x2adac8a: mov    QWORD PTR [rsp+0x10],rax
    0x2adac8f: lea    rax,[r12+0x1bc]
    0x2adac97: mov    QWORD PTR [rsp+0x70],rax
    0x2adac9c: lea    rax,[r12+0x2bc]
    0x2adaca4: mov    QWORD PTR [rsp+0x68],rax
    0x2adaca9: lea    rax,[r12+0x3bc]
    0x2adacb1: mov    QWORD PTR [rsp+0x60],rax
    0x2adacb6: lea    rax,[r12+0x8bc]
    0x2adacbe: mov    QWORD PTR [rsp+0x58],rax
    0x2adacc3: lea    rax,[r12+0x4bc]
    0x2adaccb: mov    QWORD PTR [rsp+0x50],rax
    0x2adacd0: lea    rax,[r12+0x5bc]
    0x2adacd8: mov    QWORD PTR [rsp+0x48],rax
    0x2adacdd: lea    rax,[r12+0x6bc]
    0x2adace5: mov    QWORD PTR [rsp+0x18],rax
    0x2adacea: xor    r14d,r14d
    0x2adaced: mov    rdi,QWORD PTR [rsp+0x10]
    0x2adacf2: mov    rsi,r14
    0x2adacf5: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x2adacfa: mov    ebp,DWORD PTR [rax]
    0x2adacfc: mov    rdi,QWORD PTR [rsp+0x70]
    0x2adad01: mov    rsi,r14
    0x2adad04: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x2adad09: mov    ebx,DWORD PTR [rax]
    0x2adad0b: mov    rdi,QWORD PTR [rsp+0x68]
    0x2adad10: mov    rsi,r14
    0x2adad13: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x2adad18: mov    r12d,DWORD PTR [rax]
    0x2adad1b: mov    rdi,QWORD PTR [rsp+0x60]
    0x2adad20: mov    rsi,r14
    0x2adad23: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x2adad28: mov    r15d,DWORD PTR [rax]
    0x2adad2b: mov    rdi,QWORD PTR [rsp+0x58]
    0x2adad30: mov    rsi,r14
    0x2adad33: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x2adad38: mov    r10d,DWORD PTR [rax]
    0x2adad3b: mov    eax,0x0
    0x2adad40: mov    rdi,r13
    0x2adad43: lea    rsi,[rip+0x482926]        # 2f5d670 <Serialization::CurrentVersion+0x174>
    0x2adad4a: mov    edx,r14d
    0x2adad4d: mov    ecx,ebp
    0x2adad4f: mov    r8d,ebx
    0x2adad52: mov    r9d,r12d
    0x2adad55: push   r10
    0x2adad57: push   r15
    0x2adad59: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2adad5e: add    rsp,0x10
    0x2adad62: mov    rdi,QWORD PTR [rsp+0x50]
    0x2adad67: mov    rsi,r14
    0x2adad6a: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x2adad6f: mov    ebx,DWORD PTR [rax]
    0x2adad71: mov    rdi,QWORD PTR [rsp+0x48]
    0x2adad76: mov    rsi,r14
    0x2adad79: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x2adad7e: mov    ebp,DWORD PTR [rax]
    0x2adad80: mov    rdi,QWORD PTR [rsp+0x18]
    0x2adad85: mov    rsi,r14
    0x2adad88: call   1fad260 <Types::StaticArray<int, 64ul>::operator[](unsigned long) const@plt>
    0x2adad8d: mov    r9d,DWORD PTR [rax]
    0x2adad90: xor    eax,eax
    0x2adad92: mov    rdi,r13
    0x2adad95: lea    rsi,[rip+0x482928]        # 2f5d6c4 <Serialization::CurrentVersion+0x1c8>
    0x2adad9c: mov    edx,r14d
    0x2adad9f: mov    ecx,ebx
    0x2adada1: mov    r8d,ebp
    0x2adada4: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2adada9: add    r14,0x1
    0x2adadad: cmp    r14,0x40
    0x2adadb1: jb     2adaced
    0x2adadb7: mov    rax,r13
    0x2adadba: add    rsp,0x78
    0x2adadbe: pop    rbx
    0x2adadbf: pop    r12
    0x2adadc1: pop    r13
    0x2adadc3: pop    r14
    0x2adadc5: pop    r15
    0x2adadc7: pop    rbp
    0x2adadc8: ret
    0x2adadc9: jmp    2adadfc
    0x2adadcb: jmp    2adadfc
    0x2adadcd: jmp    2adadfc
    0x2adadcf: jmp    2adadfc
    0x2adadd1: jmp    2adadfc
    0x2adadd3: jmp    2adadfc
    0x2adadd5: jmp    2adadfc
    0x2adadd7: jmp    2adadfc
    0x2adadd9: jmp    2adadfc
    0x2adaddb: jmp    2adadfc
    0x2adaddd: jmp    2adadfc
    0x2adaddf: jmp    2adadfc
    0x2adade1: jmp    2adadfc
    0x2adade3: jmp    2adadfc
    0x2adade5: jmp    2adadfc
    0x2adade7: jmp    2adadfc
    0x2adade9: jmp    2adadfc
    0x2adadeb: jmp    2adadfc
    0x2adaded: mov    rbx,rax
    0x2adadf0: lea    rdi,[rsp+0x28]
    0x2adadf5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2adadfa: jmp    2adadff
    0x2adadfc: mov    rbx,rax
    0x2adadff: mov    rdi,r13
    0x2adae02: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2adae07: mov    rdi,rbx
    0x2adae0a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2ada980);
}

// XP2 pending 0x2adb910
void DiplomacyBlackboard::LogModifierActivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint value, GameCore::FixedPoint max, GameCore::FixedPoint accumulateAmount, int accumulateTurns, int cooldownTurns, GameCore::FixedPoint reduction) {
    /* XP2 assembly
    0x2adb910: push   rbp
    0x2adb911: push   r15
    0x2adb913: push   r14
    0x2adb915: push   r13
    0x2adb917: push   r12
    0x2adb919: push   rbx
    0x2adb91a: sub    rsp,0xa8
    0x2adb921: mov    r13,r9
    0x2adb924: mov    r12,r8
    0x2adb927: mov    rbp,rcx
    0x2adb92a: mov    r14d,edx
    0x2adb92d: mov    r15d,esi
    0x2adb930: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2adb935: mov    rcx,QWORD PTR [rax]
    0x2adb938: mov    esi,0x17fd77bc
    0x2adb93d: mov    rdi,rax
    0x2adb940: call   QWORD PTR [rcx+0x48]
    0x2adb943: mov    rbx,rax
    0x2adb946: test   rbx,rbx
    0x2adb949: je     2adba6f
    0x2adb94f: mov    rax,QWORD PTR [rbx]
    0x2adb952: mov    rdi,rbx
    0x2adb955: call   QWORD PTR [rax+0x38]
    0x2adb958: test   al,al
    0x2adb95a: je     2adba6f
    0x2adb960: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2adb965: mov    rdi,rax
    0x2adb968: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2adb96d: mov    DWORD PTR [rsp+0xc],eax
    0x2adb971: lea    rsi,[rip+0x3213da]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2adb978: mov    rdi,rsp
    0x2adb97b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2adb980: mov    rdi,rbp
    0x2adb983: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2adb988: lea    rdi,[rsp+0x28]
    0x2adb98d: mov    rsi,rax
    0x2adb990: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2adb995: lea    rdi,[rsp+0x28]
    0x2adb99a: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2adb99f: mov    rbp,rax
    0x2adb9a2: mov    rdi,r12
    0x2adb9a5: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2adb9aa: cvtss2sd xmm0,xmm0
    0x2adb9ae: movsd  QWORD PTR [rsp+0x20],xmm0
    0x2adb9b4: mov    rdi,r13
    0x2adb9b7: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2adb9bc: cvtss2sd xmm0,xmm0
    0x2adb9c0: movsd  QWORD PTR [rsp+0x18],xmm0
    0x2adb9c6: mov    rdi,QWORD PTR [rsp+0xe0]
    0x2adb9ce: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2adb9d3: cvtss2sd xmm0,xmm0
    0x2adb9d7: movsd  QWORD PTR [rsp+0x10],xmm0
    0x2adb9dd: mov    rdi,QWORD PTR [rsp+0xf8]
    0x2adb9e5: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2adb9ea: cvtss2sd xmm3,xmm0
    0x2adb9ee: sub    rsp,0x8
    0x2adb9f2: lea    r10,[rip+0x4a5c95]        # 2f8168e <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xece>
    0x2adb9f9: lea    rsi,[rip+0x481ba1]        # 2f5d5a1 <Serialization::CurrentVersion+0xa5>
    0x2adba00: lea    rdi,[rsp+0x8]
    0x2adba05: mov    al,0x4
    0x2adba07: mov    edx,DWORD PTR [rsp+0x14]
    0x2adba0b: mov    ecx,r15d
    0x2adba0e: mov    r8d,r14d
    0x2adba11: mov    r9,rbp
    0x2adba14: movsd  xmm0,QWORD PTR [rsp+0x28]
    0x2adba1a: movsd  xmm1,QWORD PTR [rsp+0x20]
    0x2adba20: movsd  xmm2,QWORD PTR [rsp+0x18]
    0x2adba26: mov    ebp,DWORD PTR [rsp+0xf8]
    0x2adba2d: push   rbp
    0x2adba2e: mov    ebp,DWORD PTR [rsp+0xf8]
    0x2adba35: push   rbp
    0x2adba36: push   r10
    0x2adba38: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2adba3d: add    rsp,0x20
    0x2adba41: lea    rdi,[rsp+0x28]
    0x2adba46: call   1e2f960 <Localization::String::~String()@plt>
    0x2adba4b: mov    rax,QWORD PTR [rbx]
    0x2adba4e: mov    rbp,QWORD PTR [rax+0x10]
    0x2adba52: mov    rdi,rsp
    0x2adba55: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2adba5a: mov    rcx,rax
    0x2adba5d: xor    eax,eax
    0x2adba5f: mov    rdi,rbx
    0x2adba62: mov    rsi,rcx
    0x2adba65: call   rbp
    0x2adba67: mov    rdi,rsp
    0x2adba6a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2adba6f: add    rsp,0xa8
    0x2adba76: pop    rbx
    0x2adba77: pop    r12
    0x2adba79: pop    r13
    0x2adba7b: pop    r14
    0x2adba7d: pop    r15
    0x2adba7f: pop    rbp
    0x2adba80: ret
    0x2adba81: jmp    2adba92
    0x2adba83: mov    rbx,rax
    0x2adba86: lea    rdi,[rsp+0x28]
    0x2adba8b: call   1e2f960 <Localization::String::~String()@plt>
    0x2adba90: jmp    2adba95
    0x2adba92: mov    rbx,rax
    0x2adba95: mov    rdi,rsp
    0x2adba98: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2adba9d: mov    rdi,rbx
    0x2adbaa0: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2adb910);
}

// XP2 pending 0x2adbb90
void DiplomacyBlackboard::LogModifierDeactivation(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name) {
    /* XP2 assembly
    0x2adbb90: push   rbp
    0x2adbb91: push   r15
    0x2adbb93: push   r14
    0x2adbb95: push   r12
    0x2adbb97: push   rbx
    0x2adbb98: sub    rsp,0x90
    0x2adbb9f: mov    rbp,rcx
    0x2adbba2: mov    r14d,edx
    0x2adbba5: mov    r12d,esi
    0x2adbba8: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2adbbad: mov    rcx,QWORD PTR [rax]
    0x2adbbb0: mov    esi,0x17fd77bc
    0x2adbbb5: mov    rdi,rax
    0x2adbbb8: call   QWORD PTR [rcx+0x48]
    0x2adbbbb: mov    rbx,rax
    0x2adbbbe: test   rbx,rbx
    0x2adbbc1: je     2adbc77
    0x2adbbc7: mov    rax,QWORD PTR [rbx]
    0x2adbbca: mov    rdi,rbx
    0x2adbbcd: call   QWORD PTR [rax+0x38]
    0x2adbbd0: test   al,al
    0x2adbbd2: je     2adbc77
    0x2adbbd8: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2adbbdd: mov    rdi,rax
    0x2adbbe0: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2adbbe5: mov    r15d,eax
    0x2adbbe8: lea    rsi,[rip+0x321163]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2adbbef: lea    rdi,[rsp+0x8]
    0x2adbbf4: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2adbbf9: mov    rdi,rbp
    0x2adbbfc: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2adbc01: lea    rdi,[rsp+0x10]
    0x2adbc06: mov    rsi,rax
    0x2adbc09: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2adbc0e: lea    rdi,[rsp+0x10]
    0x2adbc13: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2adbc18: mov    rbp,rax
    0x2adbc1b: lea    rax,[rip+0x4819e4]        # 2f5d606 <Serialization::CurrentVersion+0x10a>
    0x2adbc22: mov    QWORD PTR [rsp],rax
    0x2adbc26: lea    rsi,[rip+0x4819c5]        # 2f5d5f2 <Serialization::CurrentVersion+0xf6>
    0x2adbc2d: lea    rdi,[rsp+0x8]
    0x2adbc32: xor    eax,eax
    0x2adbc34: mov    edx,r15d
    0x2adbc37: mov    ecx,r12d
    0x2adbc3a: mov    r8d,r14d
    0x2adbc3d: mov    r9,rbp
    0x2adbc40: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2adbc45: lea    rdi,[rsp+0x10]
    0x2adbc4a: call   1e2f960 <Localization::String::~String()@plt>
    0x2adbc4f: mov    rax,QWORD PTR [rbx]
    0x2adbc52: mov    rbp,QWORD PTR [rax+0x10]
    0x2adbc56: lea    rdi,[rsp+0x8]
    0x2adbc5b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2adbc60: mov    rcx,rax
    0x2adbc63: xor    eax,eax
    0x2adbc65: mov    rdi,rbx
    0x2adbc68: mov    rsi,rcx
    0x2adbc6b: call   rbp
    0x2adbc6d: lea    rdi,[rsp+0x8]
    0x2adbc72: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2adbc77: add    rsp,0x90
    0x2adbc7e: pop    rbx
    0x2adbc7f: pop    r12
    0x2adbc81: pop    r14
    0x2adbc83: pop    r15
    0x2adbc85: pop    rbp
    0x2adbc86: ret
    0x2adbc87: jmp    2adbc98
    0x2adbc89: mov    rbx,rax
    0x2adbc8c: lea    rdi,[rsp+0x10]
    0x2adbc91: call   1e2f960 <Localization::String::~String()@plt>
    0x2adbc96: jmp    2adbc9b
    0x2adbc98: mov    rbx,rax
    0x2adbc9b: lea    rdi,[rsp+0x8]
    0x2adbca0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2adbca5: mov    rdi,rbx
    0x2adbca8: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2adbb90);
}

// XP2 pending 0x2adbe10
void DiplomacyBlackboard::LogModifierUpdate(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOpponent, String::Basic name, GameCore::FixedPoint newValue) {
    /* XP2 assembly
    0x2adbe10: push   rbp
    0x2adbe11: push   r15
    0x2adbe13: push   r14
    0x2adbe15: push   r13
    0x2adbe17: push   r12
    0x2adbe19: push   rbx
    0x2adbe1a: sub    rsp,0x98
    0x2adbe21: mov    r13,r8
    0x2adbe24: mov    rbp,rcx
    0x2adbe27: mov    r14d,edx
    0x2adbe2a: mov    r15d,esi
    0x2adbe2d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2adbe32: mov    rcx,QWORD PTR [rax]
    0x2adbe35: mov    esi,0x17fd77bc
    0x2adbe3a: mov    rdi,rax
    0x2adbe3d: call   QWORD PTR [rcx+0x48]
    0x2adbe40: mov    rbx,rax
    0x2adbe43: test   rbx,rbx
    0x2adbe46: je     2adbf08
    0x2adbe4c: mov    rax,QWORD PTR [rbx]
    0x2adbe4f: mov    rdi,rbx
    0x2adbe52: call   QWORD PTR [rax+0x38]
    0x2adbe55: test   al,al
    0x2adbe57: je     2adbf08
    0x2adbe5d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2adbe62: mov    rdi,rax
    0x2adbe65: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2adbe6a: mov    r12d,eax
    0x2adbe6d: lea    rsi,[rip+0x320ede]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2adbe74: lea    rdi,[rsp+0x10]
    0x2adbe79: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2adbe7e: mov    rdi,rbp
    0x2adbe81: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2adbe86: lea    rdi,[rsp+0x18]
    0x2adbe8b: mov    rsi,rax
    0x2adbe8e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2adbe93: lea    rdi,[rsp+0x18]
    0x2adbe98: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2adbe9d: mov    rbp,rax
    0x2adbea0: mov    rdi,r13
    0x2adbea3: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2adbea8: cvtss2sd xmm0,xmm0
    0x2adbeac: lea    rax,[rip+0x493183]        # 2f6f036 <typeinfo name for GameCore::Trade::PathfinderCachingJob+0x1a6>
    0x2adbeb3: mov    QWORD PTR [rsp],rax
    0x2adbeb7: lea    rsi,[rip+0x48171a]        # 2f5d5d8 <Serialization::CurrentVersion+0xdc>
    0x2adbebe: lea    rdi,[rsp+0x10]
    0x2adbec3: mov    al,0x1
    0x2adbec5: mov    edx,r12d
    0x2adbec8: mov    ecx,r15d
    0x2adbecb: mov    r8d,r14d
    0x2adbece: mov    r9,rbp
    0x2adbed1: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2adbed6: lea    rdi,[rsp+0x18]
    0x2adbedb: call   1e2f960 <Localization::String::~String()@plt>
    0x2adbee0: mov    rax,QWORD PTR [rbx]
    0x2adbee3: mov    rbp,QWORD PTR [rax+0x10]
    0x2adbee7: lea    rdi,[rsp+0x10]
    0x2adbeec: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2adbef1: mov    rcx,rax
    0x2adbef4: xor    eax,eax
    0x2adbef6: mov    rdi,rbx
    0x2adbef9: mov    rsi,rcx
    0x2adbefc: call   rbp
    0x2adbefe: lea    rdi,[rsp+0x10]
    0x2adbf03: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2adbf08: add    rsp,0x98
    0x2adbf0f: pop    rbx
    0x2adbf10: pop    r12
    0x2adbf12: pop    r13
    0x2adbf14: pop    r14
    0x2adbf16: pop    r15
    0x2adbf18: pop    rbp
    0x2adbf19: ret
    0x2adbf1a: jmp    2adbf2b
    0x2adbf1c: mov    rbx,rax
    0x2adbf1f: lea    rdi,[rsp+0x18]
    0x2adbf24: call   1e2f960 <Localization::String::~String()@plt>
    0x2adbf29: jmp    2adbf2e
    0x2adbf2b: mov    rbx,rax
    0x2adbf2e: lea    rdi,[rsp+0x10]
    0x2adbf33: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2adbf38: mov    rdi,rbx
    0x2adbf3b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2adbe10);
}

// XP2 pending 0x2ac9cd0
void DiplomaticModifierTracker::Destruct() {
    /* XP2 assembly
    0x2ac9cd0: add    rdi,0x10
    0x2ac9cd4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    ::xp2::unimplemented(0x2ac9cd0);
}

// XP2 pending 0x2adae60
AutoVariableString DiplomaticModifierTracker::toString() const {
    /* XP2 assembly
    0x2adae60: push   r15
    0x2adae62: push   r14
    0x2adae64: push   r12
    0x2adae66: push   rbx
    0x2adae67: push   rax
    0x2adae68: mov    rbx,rsi
    0x2adae6b: mov    r14,rdi
    0x2adae6e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2adae73: mov    esi,0x100
    0x2adae78: mov    rdi,r14
    0x2adae7b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2adae80: lea    rdi,[rbx+0x10]
    0x2adae84: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2adae89: mov    r15,rax
    0x2adae8c: cmp    BYTE PTR [rbx],0x0
    0x2adae8f: lea    rax,[rip+0x322d50]        # 2dfdbe6 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb6>
    0x2adae96: lea    r12,[rip+0x33be44]        # 2e16ce1 <typeinfo name for GameCore::AI::UnitTypeRequirement::UnitTypeData+0x271>
    0x2adae9d: cmove  r12,rax
    0x2adaea1: add    rbx,0x4
    0x2adaea5: mov    rdi,rbx
    0x2adaea8: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2adaead: cvtss2sd xmm0,xmm0
    0x2adaeb1: lea    rsi,[rip+0x482660]        # 2f5d518 <Serialization::CurrentVersion+0x1c>
    0x2adaeb8: mov    al,0x1
    0x2adaeba: mov    rdi,r14
    0x2adaebd: mov    rdx,r15
    0x2adaec0: mov    rcx,r12
    0x2adaec3: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2adaec8: mov    rax,r14
    0x2adaecb: add    rsp,0x8
    0x2adaecf: pop    rbx
    0x2adaed0: pop    r12
    0x2adaed2: pop    r14
    0x2adaed4: pop    r15
    0x2adaed6: ret
    0x2adaed7: mov    rbx,rax
    0x2adaeda: mov    rdi,r14
    0x2adaedd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2adaee2: mov    rdi,rbx
    0x2adaee5: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2adae60);
}

} // namespace GameCore::Player
