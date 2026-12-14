#include "c6/victory_requirements.hpp"

#include "c6/civics.hpp"
#include "c6/initialization.hpp"
#include "c6/requirement_system.hpp"
#include "c6/stats.hpp"
#include "c6/victory.hpp"

#include <limits>

namespace c6::requirements {

bool VictorySignals::Register(modifiers::RequirementSystem& system, std::uint32_t type,
                              std::string_view name) {
    modifiers::RequirementSystem::Factory factory;
    if (name == TouristsExceedStaycationers::GetTypeName())
        factory.create = [this] { return std::make_shared<TouristsExceedStaycationers>(*this); };
    else if (name == PlayerHasScienceVP::GetTypeName())
        factory.create = [this] { return std::make_shared<PlayerHasScienceVP>(*this); };
    else if (name == PlayerHasHighestRankInAnyVictory::GetTypeName())
        factory.create = [this] { return std::make_shared<PlayerHasHighestRankInAnyVictory>(*this); };
    else if (name == PlayerIsCloseToVictory::GetTypeName())
        factory.create = [this] { return std::make_shared<PlayerIsCloseToVictory>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

// Linux XP2 RVA 0x2395b90
std::string_view TouristsExceedStaycationers::GetTypeName() {
    return "REQUIREMENT_TOURISTS_EXCEED_STAYCATIONERS";
}

// Linux XP2 RVA 0x2395bb0
bool TouristsExceedStaycationers::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2409670
        [this](const PlayerView* player) { OnPlayerTurnStarted(player); });
    return true;
}

bool TouristsExceedStaycationers::Counts(Int& current, Int& total, bool& automatic) const {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return false;
    const auto* target = events_.roster.GetValidPlayer(subject->player.id);
    if (!target) return false;
    automatic = !target->major || context->player.id == subject->player.id;
    if (automatic) {
        current = total = 1;
        return true;
    }
    const auto* world = events_.tourism(context->player.id);
    if (!world || !context->culture || !subject->culture) return false;
    current = context->culture->GetTouristsTo(*world);
    total = subject->culture->GetStaycationers();
    return true;
}

// Linux XP2 RVA 0x2395ce0
State TouristsExceedStaycationers::Test() {
    Int current, total;
    bool automatic;
    return Counts(current, total, automatic) && (automatic || current > total) ? Met : NotMet;
}

// Linux XP2 RVA 0x2395db0
bool TouristsExceedStaycationers::GetProgress(Int& current, Int& total) const {
    bool automatic;
    if (!Counts(current, total, automatic)) return false;
    current = std::min(current, total);
    return true;
}

// Linux XP2 RVA 0x2395ea0
void TouristsExceedStaycationers::OnPlayerTurnStarted(const PlayerView* player) {
    if (!queries_.interface_id(GetSubject()) || !player) return;
    const auto* active = events_.roster.GetValidPlayer(player->player.id);
    if (active && active->major) Invalidate();
}

// Linux XP2 RVA 0x23f3380
std::string_view PlayerHasScienceVP::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_SCIENCE_VICTORY_POINTS";
}

// Linux XP2 RVA 0x23f3520
bool PlayerHasScienceVP::OnInitialize(const Parameters&) {
    Disconnect();
    const auto* subject = ResolvePlayer(GetSubject());
    if (!subject) return false;
    owner_ = subject->player.id;
    if (owner_ != -1)
        handles_[0] = events_.science_changed.Subscribe(
            // Linux XP2 RVA 0x241a7c0
            [this](Int player) { OnScienceVPEarned(player); });
    return true;
}

const stats::Stats* PlayerHasScienceVP::Stats() const {
    const auto* subject = ResolvePlayer(GetSubject());
    return subject ? events_.stats(subject->player.id) : nullptr;
}

// Linux XP2 RVA 0x23f33a0
bool PlayerHasScienceVP::GetProgress(Int& current, Int& total) const {
    const auto* stats = Stats();
    if (!stats) return false;
    current = stats->GetScienceVictoryPoints() >> 8;
    total = stats->GetScienceVictoryPointsTotalNeeded(events_.science_points, events_.economic) >> 8;
    return true;
}

// Linux XP2 RVA 0x23f3680
State PlayerHasScienceVP::Test() {
    const auto* stats = Stats();
    return stats && stats->GetScienceVictoryPoints() >=
        stats->GetScienceVictoryPointsTotalNeeded(events_.science_points, events_.economic)
        ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x23f3700
void PlayerHasScienceVP::OnScienceVPEarned(Int player) {
    if (owner_ == player) Invalidate();
}

// Linux XP2 RVA 0x23bdd30
std::string_view PlayerHasHighestRankInAnyVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_WINNING_ANY_VICTORY";
}

// Linux XP2 RVA 0x23bdd50
bool PlayerHasHighestRankInAnyVictory::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x24146a0
        [this](const PlayerView*) { OnGameTurnIncremented(); });
    return true;
}

// Linux XP2 RVA 0x23bde80
State PlayerHasHighestRankInAnyVictory::Test() {
    const auto* manager = events_.game(GetContext());
    const auto subject = queries_.interface_id(GetSubject());
    if (!manager || !subject) return NotMet;
    const auto& roster = events_.roster;
    const auto majors = roster.GetAliveMajors();
    for (std::size_t index = 0; index < roster.victories.size(); ++index) {
        const auto* player = roster.GetValidPlayer(*subject);
        if (!player) return NotMet;
        const auto fraction = [&](Int team) {
            Int current = 0, total = std::numeric_limits<Int>::max();
            (void)manager->GetVictoryProgress(team, static_cast<Int>(index), current, total);
            // An unavailable row yields 0/0. The native ordered comparison then fails.
            return static_cast<float>(current) / static_cast<float>(total);
        };
        const float progress = fraction(player->team);
        bool ahead = true;
        for (const auto* major : majors) {
            if (major->team != player->team && fraction(major->team) >= progress) {
                ahead = false;
                break;
            }
        }
        if (ahead) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23be0f0
void PlayerHasHighestRankInAnyVictory::OnGameTurnIncremented() { Invalidate(); }

// Linux XP2 RVA 0x2386040
std::string_view PlayerIsCloseToVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_CLOSE_TO_VICTORY";
}

// Linux XP2 RVA 0x2385f90
bool PlayerIsCloseToVictory::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2404180
        [this](const PlayerView* player) { OnTurnStart(player); });
    return true;
}

// Linux XP2 RVA 0x2386060
State PlayerIsCloseToVictory::Test() {
    const auto* observer = ResolvePlayer(GetContext());
    const auto subject = queries_.interface_id(GetSubject());
    return observer && subject && events_.major_threat &&
        events_.major_threat(observer->player.id, *subject) ? Met : NotMet;
}

// Linux XP2 RVA 0x23860d0
void PlayerIsCloseToVictory::OnTurnStart(const PlayerView* player) {
    if (player && queries_.interface_id(GetContext()) == player->player.id) Invalidate();
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasHighestRankInAnyVictory
// XP2 pending 0x23bde00
c6::requirements::PlayerHasHighestRankInAnyVictory::~PlayerHasHighestRankInAnyVictory() {
    /* XP2 assembly
    0x23bde00: push   r15
    0x23bde02: push   r14
    0x23bde04: push   rbx
    0x23bde05: mov    rbx,rdi
    0x23bde08: mov    rax,QWORD PTR [rip+0x175e2c1]        # 3b1c0d0 <vtable for GameEffects::Requirements::PlayerHasHighestRankInAnyVictory+0xe81c0>
    0x23bde0f: add    rax,0x10
    0x23bde13: mov    QWORD PTR [rbx],rax
    0x23bde16: lea    r14,[rbx+0x88]
    0x23bde1d: mov    rdi,r14
    0x23bde20: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bde25: mov    rdi,r14
    0x23bde28: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bde2d: mov    rdi,rbx
    0x23bde30: pop    rbx
    0x23bde31: pop    r14
    0x23bde33: pop    r15
    0x23bde35: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bde3a: mov    r15,rax
    0x23bde3d: mov    rdi,r14
    0x23bde40: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bde45: mov    rdi,rbx
    0x23bde48: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bde4d: mov    rdi,r15
    0x23bde50: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bde00";
}
// XP2 pending 0x23bde60
c6::requirements::PlayerHasHighestRankInAnyVictory::~PlayerHasHighestRankInAnyVictory() {
    /* XP2 assembly
    0x23bde60: push   rbx
    0x23bde61: mov    rbx,rdi
    0x23bde64: call   1ee1f30 <GameEffects::Requirements::PlayerHasHighestRankInAnyVictory::~PlayerHasHighestRankInAnyVictory()@plt>
    0x23bde69: mov    rdi,rbx
    0x23bde6c: pop    rbx
    0x23bde6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bde60";
}
// XP2 pending 0x23bdd40
void c6::requirements::PlayerHasHighestRankInAnyVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bdd40: ret
    */
    throw "TODO: reconstruct 0x23bdd40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasScienceVP
// XP2 pending 0x23f3600
c6::requirements::PlayerHasScienceVP::~PlayerHasScienceVP() {
    /* XP2 assembly
    0x23f3600: push   r15
    0x23f3602: push   r14
    0x23f3604: push   rbx
    0x23f3605: mov    rbx,rdi
    0x23f3608: mov    rax,QWORD PTR [rip+0x171cf59]        # 3b10568 <vtable for GameEffects::Requirements::PlayerHasScienceVP+0xd8498>
    0x23f360f: add    rax,0x10
    0x23f3613: mov    QWORD PTR [rbx],rax
    0x23f3616: lea    r14,[rbx+0x88]
    0x23f361d: mov    rdi,r14
    0x23f3620: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f3625: mov    rdi,r14
    0x23f3628: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f362d: mov    rdi,rbx
    0x23f3630: pop    rbx
    0x23f3631: pop    r14
    0x23f3633: pop    r15
    0x23f3635: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f363a: mov    r15,rax
    0x23f363d: mov    rdi,r14
    0x23f3640: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f3645: mov    rdi,rbx
    0x23f3648: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f364d: mov    rdi,r15
    0x23f3650: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23f3600";
}
// XP2 pending 0x23f3660
c6::requirements::PlayerHasScienceVP::~PlayerHasScienceVP() {
    /* XP2 assembly
    0x23f3660: push   rbx
    0x23f3661: mov    rbx,rdi
    0x23f3664: call   1f63450 <GameEffects::Requirements::PlayerHasScienceVP::~PlayerHasScienceVP()@plt>
    0x23f3669: mov    rdi,rbx
    0x23f366c: pop    rbx
    0x23f366d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23f3660";
}
// XP2 pending 0x23f3390
void c6::requirements::PlayerHasScienceVP::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f3390: ret
    */
    throw "TODO: reconstruct 0x23f3390";
}
// XP2 pending 0x23f3440
void c6::requirements::PlayerHasScienceVP::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23f3440: push   rbp
    0x23f3441: push   r15
    0x23f3443: push   r14
    0x23f3445: push   rbx
    0x23f3446: sub    rsp,0x18
    0x23f344a: mov    r14,rsi
    0x23f344d: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23f3452: mov    rdi,QWORD PTR [rax]
    0x23f3455: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23f345a: mov    rbx,rax
    0x23f345d: test   rbx,rbx
    0x23f3460: je     23f3514
    0x23f3466: mov    rax,QWORD PTR [rbx]
    0x23f3469: mov    rdi,rbx
    0x23f346c: call   QWORD PTR [rax+0x8]
    0x23f346f: test   rax,rax
    0x23f3472: je     23f3514
    0x23f3478: mov    rax,QWORD PTR [rbx]
    0x23f347b: mov    rdi,rbx
    0x23f347e: call   QWORD PTR [rax+0x8]
    0x23f3481: mov    rdi,rax
    0x23f3484: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23f3489: lea    r15,[rsp+0x10]
    0x23f348e: mov    rdi,r15
    0x23f3491: mov    rsi,rax
    0x23f3494: call   1e01440 <GameCore::Player::Stats::GetScienceVictoryPoints() const@plt>
    0x23f3499: mov    rdi,r15
    0x23f349c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23f34a1: mov    ebp,eax
    0x23f34a3: mov    rax,QWORD PTR [rbx]
    0x23f34a6: mov    rdi,rbx
    0x23f34a9: call   QWORD PTR [rax+0x8]
    0x23f34ac: mov    rdi,rax
    0x23f34af: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23f34b4: lea    rbx,[rsp+0x8]
    0x23f34b9: mov    rdi,rbx
    0x23f34bc: mov    rsi,rax
    0x23f34bf: call   1e1c6a0 <GameCore::Player::Stats::GetScienceVictoryPointsTotalNeeded() const@plt>
    0x23f34c4: mov    rdi,rbx
    0x23f34c7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23f34cc: mov    ebx,eax
    0x23f34ce: mov    rdi,r14
    0x23f34d1: mov    esi,ebp
    0x23f34d3: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23f34d8: mov    rdi,r14
    0x23f34db: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23f34e0: lea    rdx,[rip+0xab2064]        # 2ea554b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfe1b>
    0x23f34e7: mov    rdi,r14
    0x23f34ea: mov    esi,eax
    0x23f34ec: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23f34f1: mov    rdi,r14
    0x23f34f4: mov    esi,ebx
    0x23f34f6: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23f34fb: mov    rdi,r14
    0x23f34fe: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23f3503: lea    rdx,[rip+0xab2052]        # 2ea555c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfe2c>
    0x23f350a: mov    rdi,r14
    0x23f350d: mov    esi,eax
    0x23f350f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23f3514: add    rsp,0x18
    0x23f3518: pop    rbx
    0x23f3519: pop    r14
    0x23f351b: pop    r15
    0x23f351d: pop    rbp
    0x23f351e: ret
    */
    throw "TODO: reconstruct 0x23f3440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsCloseToVictory
// XP2 pending 0x2385f10
c6::requirements::PlayerIsCloseToVictory::~PlayerIsCloseToVictory() {
    /* XP2 assembly
    0x2385f10: push   r15
    0x2385f12: push   r14
    0x2385f14: push   rbx
    0x2385f15: mov    rbx,rdi
    0x2385f18: mov    rax,QWORD PTR [rip+0x1791f01]        # 3b17e20 <vtable for GameEffects::Requirements::PlayerIsCloseToVictory+0xeaab0>
    0x2385f1f: add    rax,0x10
    0x2385f23: mov    QWORD PTR [rbx],rax
    0x2385f26: lea    r14,[rbx+0x88]
    0x2385f2d: mov    rdi,r14
    0x2385f30: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2385f35: mov    rdi,r14
    0x2385f38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385f3d: mov    rdi,rbx
    0x2385f40: pop    rbx
    0x2385f41: pop    r14
    0x2385f43: pop    r15
    0x2385f45: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2385f4a: mov    r15,rax
    0x2385f4d: mov    rdi,r14
    0x2385f50: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385f55: mov    rdi,rbx
    0x2385f58: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2385f5d: mov    rdi,r15
    0x2385f60: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2385f10";
}
// XP2 pending 0x2385f70
c6::requirements::PlayerIsCloseToVictory::~PlayerIsCloseToVictory() {
    /* XP2 assembly
    0x2385f70: push   rbx
    0x2385f71: mov    rbx,rdi
    0x2385f74: call   1f4c7b0 <GameEffects::Requirements::PlayerIsCloseToVictory::~PlayerIsCloseToVictory()@plt>
    0x2385f79: mov    rdi,rbx
    0x2385f7c: pop    rbx
    0x2385f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2385f70";
}
// XP2 pending 0x2386050
void c6::requirements::PlayerIsCloseToVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386050: ret
    */
    throw "TODO: reconstruct 0x2386050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TouristsExceedStaycationers
// XP2 pending 0x2395c60
c6::requirements::TouristsExceedStaycationers::~TouristsExceedStaycationers() {
    /* XP2 assembly
    0x2395c60: push   r15
    0x2395c62: push   r14
    0x2395c64: push   rbx
    0x2395c65: mov    rbx,rdi
    0x2395c68: mov    rax,QWORD PTR [rip+0x177a711]        # 3b10380 <vtable for GameEffects::Requirements::TouristsExceedStaycationers+0xe0540>
    0x2395c6f: add    rax,0x10
    0x2395c73: mov    QWORD PTR [rbx],rax
    0x2395c76: lea    r14,[rbx+0x88]
    0x2395c7d: mov    rdi,r14
    0x2395c80: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2395c85: mov    rdi,r14
    0x2395c88: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2395c8d: mov    rdi,rbx
    0x2395c90: pop    rbx
    0x2395c91: pop    r14
    0x2395c93: pop    r15
    0x2395c95: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2395c9a: mov    r15,rax
    0x2395c9d: mov    rdi,r14
    0x2395ca0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2395ca5: mov    rdi,rbx
    0x2395ca8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2395cad: mov    rdi,r15
    0x2395cb0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2395c60";
}
// XP2 pending 0x2395cc0
c6::requirements::TouristsExceedStaycationers::~TouristsExceedStaycationers() {
    /* XP2 assembly
    0x2395cc0: push   rbx
    0x2395cc1: mov    rbx,rdi
    0x2395cc4: call   1eb2470 <GameEffects::Requirements::TouristsExceedStaycationers::~TouristsExceedStaycationers()@plt>
    0x2395cc9: mov    rdi,rbx
    0x2395ccc: pop    rbx
    0x2395ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2395cc0";
}
// XP2 pending 0x2395ba0
void c6::requirements::TouristsExceedStaycationers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2395ba0: ret
    */
    throw "TODO: reconstruct 0x2395ba0";
}
#endif // XP2 scaffold
