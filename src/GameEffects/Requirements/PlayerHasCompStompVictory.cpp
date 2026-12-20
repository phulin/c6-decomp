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

// Linux XP2 RVA 0x23805f0
void PlayerHasCompStompVictory::AddStatusIcon(const char* statusName, GameCore::PlayerTypes localPlayerID,
    GameEffects::LocalizedString& str, const GameCore::Player::List& aliveMajorPlayers,
    GetCompStompScoreFunction scoringFunction) const {
    Simulation::Requirements::PlayerStandings points;
    CalculatePoints(points, aliveMajorPlayers, scoringFunction);
    FilterByHighestScore(points);
    Simulation::Requirements::AppendStatusIcon(str, statusName,
        ContainsPlayer(points, int(localPlayerID)), points.size());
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
    const auto majors = AliveMajors();
    if (std::ranges::any_of(majors,
        // Linux XP2 RVA 0x24018b0
        [&](const auto* p) { return p->IsAI(game.config); }))
        return GameEffects::RequirementState::NotMet;
    if (!std::ranges::any_of(majors,
        // Linux XP2 RVA 0x24018c0
        [&owner](const auto* p) { return p->GetID() == *owner; }))
        return GameEffects::RequirementState::NotMet;
    Simulation::Requirements::PlayerStandings points;
    CalculatePoints(points, majors, BindScore<GetAICitiesCaptured>());
    FilterByHighestScore(points);
    if (ContainsPlayer(points, *owner) && points.size() == 1) return GameEffects::RequirementState::Met;
    return ScoreTieBreaker(points, *owner);
}

// Linux XP2 RVA 0x2380a80
void PlayerHasCompStompVictory::CalculatePoints(Simulation::Requirements::PlayerStandings& points,
    const GameCore::Player::List& players, GetCompStompScoreFunction metric) const {
    Simulation::Requirements::PlayerStandings scores;
    scores.reserve(players.size());
    std::ranges::transform(players, std::back_inserter(scores),
        // Linux XP2 RVA 0x2401910
        [&metric](auto* player) { return std::tuple{player, metric(player)}; });
    AwardPoints(points, scores);
}

// Linux XP2 RVA 0x2380b70
void PlayerHasCompStompVictory::FilterByHighestScore(Simulation::Requirements::PlayerStandings& scores) const {
    const auto best = std::ranges::max_element(scores,
        // Linux XP2 RVA 0x23f8f70
        [](const auto& a, const auto& b) { return std::get<1>(a) < std::get<1>(b); });
    if (best == scores.end()) return;
    const int high = std::get<1>(*best);
    std::erase_if(scores,
        // Linux XP2 RVA 0x24018e0
        [&high](const auto& row) { return std::get<1>(row) != high; });
}

// Linux XP2 RVA 0x2380c10
bool PlayerHasCompStompVictory::ContainsPlayer(const Simulation::Requirements::PlayerStandings& scores, int player) const {
    return std::ranges::any_of(scores,
        // Linux XP2 RVA 0x24018f0
        [player](const auto& row) { return std::get<0>(row)->GetID() == player; });
}

// Linux XP2 RVA 0x2380c60
GameEffects::RequirementState PlayerHasCompStompVictory::ScoreTieBreaker(const Simulation::Requirements::PlayerStandings& points, int owner) {
    GameCore::Player::List tied;
    std::ranges::for_each(points,
        // Linux XP2 RVA 0x24019e0
        [&tied](const auto& row) { tied.push_back(std::get<0>(row)); });
    Simulation::Requirements::PlayerStandings scores;
    CalculatePoints(scores, tied, BindScore<GetCivScore>());
    if (!ContainsPlayer(scores, owner)) return GameEffects::RequirementState::NotMet;
    const auto first = std::ranges::min_element(scores,
        // Linux XP2 RVA 0x23f8f80
        [](const auto& a, const auto& b) { return std::get<0>(a)->GetID() < std::get<0>(b)->GetID(); });
    return std::get<0>(*first)->GetID() == owner ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2380dc0
void PlayerHasCompStompVictory::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2380dd0
void PlayerHasCompStompVictory::OnCityConquered() { Invalidate(); }

// Linux XP2 RVA 0x2380e70
void PlayerHasCompStompVictory::AwardPoints(Simulation::Requirements::PlayerStandings& points,
    const Simulation::Requirements::PlayerStandings& scores) const {
    std::ranges::for_each(scores,
        // Linux XP2 RVA 0x2401930
        [&points](const auto& row) {
            const auto it = std::ranges::find_if(points,
                // Linux XP2 RVA 0x24019d0
                [&row](const auto& other) { return std::get<0>(other) == std::get<0>(row); });
            if (it == points.end()) points.push_back(row);
            else std::get<1>(*it) = static_cast<int>(static_cast<unsigned>(std::get<1>(*it)) + std::get<1>(row));
        });
}

// Linux XP2 RVA 0x2380eb0
int PlayerHasCompStompVictory::GetCivScore(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return data.world.GetScore(player);
}

} // namespace GameEffects::Requirements
