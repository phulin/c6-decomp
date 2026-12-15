#include "GameEffects/Requirements/PlayerHasCompStompVictory.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2521b80
PlayerHasCompStompVictory::PlayerHasCompStompVictory(Simulation::Requirements::ScenarioBindings& data)
    : Simulation::Requirements::ScenarioRequirement(data) {}

// Linux XP2 RVA 0x2380460
void PlayerHasCompStompVictory::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2380470
void PlayerHasCompStompVictory::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2380470: push   rbp
    0x2380471: push   r15
    0x2380473: push   r14
    0x2380475: push   r12
    0x2380477: push   rbx
    0x2380478: sub    rsp,0x30
    0x238047c: mov    r14,rsi
    0x238047f: mov    r12,rdi
    0x2380482: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2380487: mov    rdi,QWORD PTR [rax]
    0x238048a: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x238048f: mov    rbp,rax
    0x2380492: test   rbp,rbp
    0x2380495: je     23805aa
    0x238049b: mov    rdi,r12
    0x238049e: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x23804a3: mov    r15,rax
    0x23804a6: mov    rdi,QWORD PTR [r15]
    0x23804a9: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23804ae: mov    rbx,rax
    0x23804b1: test   rbx,rbx
    0x23804b4: jne    23804ca
    0x23804b6: mov    rdi,QWORD PTR [r15]
    0x23804b9: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23804be: mov    rbx,rax
    0x23804c1: test   rbx,rbx
    0x23804c4: je     23805aa
    0x23804ca: mov    rax,QWORD PTR [rbx]
    0x23804cd: mov    rdi,rbx
    0x23804d0: call   QWORD PTR [rax+0x10]
    0x23804d3: mov    r15d,eax
    0x23804d6: mov    rax,QWORD PTR [rbp+0x0]
    0x23804da: mov    rdi,rbp
    0x23804dd: call   QWORD PTR [rax+0x8]
    0x23804e0: mov    rbp,rax
    0x23804e3: test   rbp,rbp
    0x23804e6: je     23805aa
    0x23804ec: mov    rax,QWORD PTR [rbx]
    0x23804ef: mov    rdi,rbx
    0x23804f2: call   QWORD PTR [rax]
    0x23804f4: test   rax,rax
    0x23804f7: je     2380524
    0x23804f9: mov    rdi,rax
    0x23804fc: call   1fb9758 <GameEffects::Requirements::PlayerHasCompStompVictory::GetAICitiesCaptured(GameCore::Player::Instance const*)@plt>
    0x2380501: mov    rdi,r14
    0x2380504: mov    esi,eax
    0x2380506: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x238050b: mov    rdi,r14
    0x238050e: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2380513: lea    rdx,[rip+0xb1c166]        # 2e9c680 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6f50>
    0x238051a: mov    rdi,r14
    0x238051d: mov    esi,eax
    0x238051f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2380524: mov    edi,0x1
    0x2380529: call   1ed5e90 <GameCore::City::Manager::GetNumOriginalAICities(bool)@plt>
    0x238052e: mov    rdi,r14
    0x2380531: mov    esi,eax
    0x2380533: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2380538: mov    rdi,r14
    0x238053b: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2380540: lea    rdx,[rip+0xb1c14a]        # 2e9c691 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6f61>
    0x2380547: mov    rdi,r14
    0x238054a: mov    esi,eax
    0x238054c: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2380551: mov    rdi,rbp
    0x2380554: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2380559: mov    rdi,rax
    0x238055c: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2380561: mov    rbx,rax
    0x2380564: xorps  xmm0,xmm0
    0x2380567: movaps XMMWORD PTR [rsp],xmm0
    0x238056b: mov    QWORD PTR [rsp+0x10],0x0
    0x2380574: mov    rsi,QWORD PTR [rip+0x17a0ad5]        # 3b21050 <GameEffects::Requirements::PlayerHasCompStompVictory::GetAICitiesCaptured(GameCore::Player::Instance const*)+0x17a0a80>
    0x238057b: lea    rdi,[rsp+0x18]
    0x2380580: call   1f101c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(int (*)(GameCore::Player::Instance const*))@plt>
    0x2380585: lea    rsi,[rip+0xb1c113]        # 2e9c69f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6f6f>
    0x238058c: lea    r9,[rsp+0x18]
    0x2380591: mov    rdi,r12
    0x2380594: mov    edx,r15d
    0x2380597: mov    rcx,r14
    0x238059a: mov    r8,rbx
    0x238059d: call   1e14530 <GameEffects::Requirements::PlayerHasCompStompVictory::AddStatusIcon(char const*, GameCore::PlayerTypes, Localization::String&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x23805a2: mov    rdi,rsp
    0x23805a5: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23805aa: add    rsp,0x30
    0x23805ae: pop    rbx
    0x23805af: pop    r12
    0x23805b1: pop    r14
    0x23805b3: pop    r15
    0x23805b5: pop    rbp
    0x23805b6: ret
    0x23805b7: mov    rbx,rax
    0x23805ba: mov    rdi,rsp
    0x23805bd: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23805c2: mov    rdi,rbx
    0x23805c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2380470);
}

// Linux XP2 RVA 0x23805d0
int PlayerHasCompStompVictory::GetAICitiesCaptured(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return static_cast<int>(data.GetAICitiesCaptured(player, true));
}

// XP2 pending 0x23805f0
void PlayerHasCompStompVictory::AddStatusIcon(const char * statusName, GameCore::PlayerTypes localPlayerID, GameEffects::LocalizedString & str, const GameCore::Player::List & aliveMajorPlayers, GameEffects::Requirements::GetCompStompScoreFunction scoringFunction) const {
    /* XP2 assembly
    0x23805f0: push   rbp
    0x23805f1: push   r15
    0x23805f3: push   r14
    0x23805f5: push   r12
    0x23805f7: push   rbx
    0x23805f8: sub    rsp,0x30
    0x23805fc: mov    rbp,r8
    0x23805ff: mov    r12,rcx
    0x2380602: mov    r15d,edx
    0x2380605: mov    r14,rsi
    0x2380608: mov    rbx,rdi
    0x238060b: xorps  xmm0,xmm0
    0x238060e: movaps XMMWORD PTR [rsp],xmm0
    0x2380612: mov    QWORD PTR [rsp+0x10],0x0
    0x238061b: lea    rdi,[rsp+0x18]
    0x2380620: mov    rsi,r9
    0x2380623: call   1f187c0 <fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>::FastDelegate1(fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int> const&)@plt>
    0x2380628: mov    rsi,rsp
    0x238062b: lea    rcx,[rsp+0x18]
    0x2380630: mov    rdi,rbx
    0x2380633: mov    rdx,rbp
    0x2380636: call   1e5a1b0 <GameEffects::Requirements::PlayerHasCompStompVictory::CalculatePoints(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const&, fastdelegate::FastDelegate1<GameCore::Player::Instance const*, int>) const@plt>
    0x238063b: mov    rsi,rsp
    0x238063e: call   1f49210 <GameEffects::Requirements::PlayerHasCompStompVictory::FilterByHighestScore(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&) const@plt>
    0x2380643: mov    rsi,rsp
    0x2380646: mov    edx,r15d
    0x2380649: call   1f1e920 <GameEffects::Requirements::PlayerHasCompStompVictory::ContainsPlayer(std::__1::vector<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >&, GameCore::PlayerTypes) const@plt>
    0x238064e: xor    edi,edi
    0x2380650: test   al,al
    0x2380652: je     238066a
    0x2380654: mov    rax,QWORD PTR [rsp+0x8]
    0x2380659: sub    rax,QWORD PTR [rsp]
    0x238065d: xor    edi,edi
    0x238065f: cmp    rax,0x10
    0x2380663: sete   dil
    0x2380667: add    edi,0x1
    0x238066a: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x238066f: mov    rdi,r12
    0x2380672: mov    rsi,rax
    0x2380675: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x238067a: mov    rdi,r12
    0x238067d: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2380682: mov    rdi,r12
    0x2380685: mov    esi,eax
    0x2380687: mov    rdx,r14
    0x238068a: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x238068f: mov    rdi,rsp
    0x2380692: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x2380697: add    rsp,0x30
    0x238069b: pop    rbx
    0x238069c: pop    r12
    0x238069e: pop    r14
    0x23806a0: pop    r15
    0x23806a2: pop    rbp
    0x23806a3: ret
    0x23806a4: jmp    23806a6
    0x23806a6: mov    rbx,rax
    0x23806a9: mov    rdi,rsp
    0x23806ac: call   1f7aaf0 <std::__1::__vector_base<std::__1::tuple<GameCore::Player::Instance*, int>, std::__1::allocator<std::__1::tuple<GameCore::Player::Instance*, int> > >::~__vector_base()@plt>
    0x23806b1: mov    rdi,rbx
    0x23806b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23805f0);
}

// Linux XP2 RVA 0x23806c0
bool PlayerHasCompStompVictory::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect(handles_);
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.turn_started.Subscribe(
        // Linux XP2 RVA 0x24017c0
        [this](std::uint32_t) { OnGameTurnStarted(); });
    handles_[1] = signals.city_conquered.Subscribe(
        // Linux XP2 RVA 0x24018a0
        [this](int, const GameCore::City::Instance*) { OnCityConquered(); });
    return true;
}

// Linux XP2 RVA 0x2380800
// Linux XP2 RVA 0x2380880
PlayerHasCompStompVictory::~PlayerHasCompStompVictory() { Disconnect(handles_); }

// Linux XP2 RVA 0x23808a0
GameEffects::RequirementState PlayerHasCompStompVictory::Test() {
    if (!data_.IsGame(GetContext())) return GameEffects::RequirementState::NotMet;
    const auto owner = data_.Player(GetSubject());
    if (!owner) return GameEffects::RequirementState::NotMet;
    const auto& game = data_.world.game;
    const auto& majors = game.GetAliveMajors();
    if (std::ranges::any_of(majors,
        // Linux XP2 RVA 0x24018b0
        [&](int p) { return game.players.at(p).IsAI(game.config); }))
        return GameEffects::RequirementState::NotMet;
    if (std::ranges::find(majors, *owner) == majors.end()) return GameEffects::RequirementState::NotMet;
    Simulation::Requirements::PlayerStandings points;
    CalculatePoints(points, majors, GetAICitiesCaptured);
    FilterByHighestScore(points);
    if (ContainsPlayer(points, *owner) && points.size() == 1) return GameEffects::RequirementState::Met;
    return ScoreTieBreaker(points, *owner);
}

// Linux XP2 RVA 0x2380a80
void PlayerHasCompStompVictory::CalculatePoints(Simulation::Requirements::PlayerStandings& points,
    std::span<const int> players, Simulation::Requirements::PlayerMetric metric) const {
    const auto scores = Measure(data_, players, metric);
    AwardPoints(points, scores);
}

// Linux XP2 RVA 0x2380b70
void PlayerHasCompStompVictory::FilterByHighestScore(Simulation::Requirements::PlayerStandings& scores) const {
    KeepLeaders(scores);
}

// Linux XP2 RVA 0x2380c10
bool PlayerHasCompStompVictory::ContainsPlayer(const Simulation::Requirements::PlayerStandings& scores, int player) const {
    return Includes(scores, player);
}

// Linux XP2 RVA 0x2380c60
GameEffects::RequirementState PlayerHasCompStompVictory::ScoreTieBreaker(const Simulation::Requirements::PlayerStandings& points, int owner) {
    std::vector<int> tied;
    for (auto row : points) tied.push_back(row.player);
    Simulation::Requirements::PlayerStandings scores;
    CalculatePoints(scores, tied, GetCivScore);
    if (!ContainsPlayer(scores, owner)) return GameEffects::RequirementState::NotMet;
    return scores.size() == 1 || LowestId(scores) == owner ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2380dc0
void PlayerHasCompStompVictory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2380dd0
void PlayerHasCompStompVictory::OnCityConquered() { Invalidate(); }

// Linux XP2 RVA 0x2380e70
void PlayerHasCompStompVictory::AwardPoints(Simulation::Requirements::PlayerStandings& points,
    const Simulation::Requirements::PlayerStandings& scores) const {
    Accumulate(points, scores);
}

// Linux XP2 RVA 0x2380eb0
int PlayerHasCompStompVictory::GetCivScore(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return data.world.GetScore(player);
}

} // namespace GameEffects::Requirements
