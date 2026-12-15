#include "GameEffects/Requirements/Victory.hpp"

#include "GameCore/Player/Culture.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Game/VictoryManager.hpp"

#include <limits>

namespace Simulation::Requirements {

VictoryRequirement::VictoryRequirement(VictorySignals& events)
    : RelationRequirement(events.players, events.relations), events_(events) {}

bool VictorySignals::Register(GameEffects::RequirementSystem& system, std::uint32_t type,
                              std::string_view name) {
    GameEffects::RequirementSystem::Factory factory;
    if (name == GameEffects::Requirements::TouristsExceedStaycationers::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::TouristsExceedStaycationers>(*this); };
    else if (name == GameEffects::Requirements::PlayerHasScienceVP::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlayerHasScienceVP>(*this); };
    else if (name == GameEffects::Requirements::PlayerHasHighestRankInAnyVictory::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlayerHasHighestRankInAnyVictory>(*this); };
    else if (name == GameEffects::Requirements::PlayerIsCloseToVictory::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlayerIsCloseToVictory>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2554c80
TouristsExceedStaycationers::TouristsExceedStaycationers(Simulation::Requirements::VictorySignals& events)
    : Simulation::Requirements::VictoryRequirement(events) {}

// Linux XP2 RVA 0x2631c80
PlayerHasScienceVP::PlayerHasScienceVP(Simulation::Requirements::VictorySignals& events)
    : Simulation::Requirements::VictoryRequirement(events) {}

// Linux XP2 RVA 0x25c64b0
PlayerHasHighestRankInAnyVictory::PlayerHasHighestRankInAnyVictory(Simulation::Requirements::VictorySignals& events)
    : Simulation::Requirements::VictoryRequirement(events) {}

// Linux XP2 RVA 0x252d500
PlayerIsCloseToVictory::PlayerIsCloseToVictory(Simulation::Requirements::VictorySignals& events)
    : Simulation::Requirements::VictoryRequirement(events) {}

// Linux XP2 RVA 0x2395b90
std::string_view TouristsExceedStaycationers::GetTypeName() {
    return "REQUIREMENT_TOURISTS_EXCEED_STAYCATIONERS";
}

// Linux XP2 RVA 0x2395bb0
bool TouristsExceedStaycationers::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2409670
        [this](const Simulation::Requirements::PlayerView* player) { OnPlayerTurnStarted(player); });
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
GameEffects::RequirementState TouristsExceedStaycationers::Test() {
    Int current, total;
    bool automatic;
    return Counts(current, total, automatic) && (automatic || current > total) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2395db0
bool TouristsExceedStaycationers::GetProgress(Int& current, Int& total) const {
    bool automatic;
    if (!Counts(current, total, automatic)) return false;
    current = std::min(current, total);
    return true;
}

// Linux XP2 RVA 0x2395ea0
void TouristsExceedStaycationers::OnPlayerTurnStarted(const Simulation::Requirements::PlayerView* player) {
    if (!queries_.interface_id(GetSubject()) || !player) return;
    const auto* active = events_.roster.GetValidPlayer(player->player.id);
    if (active && active->major) Invalidate();
}

// Linux XP2 RVA 0x23f3380
std::string_view PlayerHasScienceVP::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_SCIENCE_VICTORY_POINTS";
}

// Linux XP2 RVA 0x23f3520
bool PlayerHasScienceVP::OnInitialize(const Simulation::Requirements::Parameters&) {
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

const GameCore::Player::Stats* PlayerHasScienceVP::Stats() const {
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
GameEffects::RequirementState PlayerHasScienceVP::Test() {
    const auto* stats = Stats();
    return stats && stats->GetScienceVictoryPoints() >=
        stats->GetScienceVictoryPointsTotalNeeded(events_.science_points, events_.economic)
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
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
bool PlayerHasHighestRankInAnyVictory::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x24146a0
        [this](const Simulation::Requirements::PlayerView*) { OnGameTurnIncremented(); });
    return true;
}

// Linux XP2 RVA 0x23bde80
GameEffects::RequirementState PlayerHasHighestRankInAnyVictory::Test() {
    const auto* manager = events_.game(GetContext());
    const auto subject = queries_.interface_id(GetSubject());
    if (!manager || !subject) return GameEffects::RequirementState::NotMet;
    const auto& roster = events_.roster;
    const auto majors = roster.GetAliveMajors();
    for (std::size_t index = 0; index < roster.victories.size(); ++index) {
        const auto* player = roster.GetValidPlayer(*subject);
        if (!player) return GameEffects::RequirementState::NotMet;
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
        if (ahead) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23be0f0
void PlayerHasHighestRankInAnyVictory::OnGameTurnIncremented() { Invalidate(); }

// Linux XP2 RVA 0x2386040
std::string_view PlayerIsCloseToVictory::GetTypeName() {
    return "REQUIREMENT_PLAYER_IS_CLOSE_TO_VICTORY";
}

// Linux XP2 RVA 0x2385f90
bool PlayerIsCloseToVictory::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2404180
        [this](const Simulation::Requirements::PlayerView* player) { OnTurnStart(player); });
    return true;
}

// Linux XP2 RVA 0x2386060
GameEffects::RequirementState PlayerIsCloseToVictory::Test() {
    const auto* observer = ResolvePlayer(GetContext());
    const auto subject = queries_.interface_id(GetSubject());
    return observer && subject && events_.major_threat &&
        events_.major_threat(observer->player.id, *subject) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23860d0
void PlayerIsCloseToVictory::OnTurnStart(const Simulation::Requirements::PlayerView* player) {
    if (player && queries_.interface_id(GetContext()) == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23bdd40
void PlayerHasHighestRankInAnyVictory::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23f3390
void PlayerHasScienceVP::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23f3440
void PlayerHasScienceVP::PushTextArguments(GameEffects::LocalizedString & str) const {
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
    ::xp2::unimplemented(0x23f3440);
}

// Linux XP2 RVA 0x2386050
void PlayerIsCloseToVictory::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2395ba0
void TouristsExceedStaycationers::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
