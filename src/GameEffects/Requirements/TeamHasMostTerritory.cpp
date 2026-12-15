#include "GameEffects/Requirements/TeamHasMostTerritory.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Requirements/Victory/Functions.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2553c40
TeamHasMostTerritory::TeamHasMostTerritory(Simulation::Requirements::ScenarioBindings& data)
    : Simulation::Requirements::ScenarioRequirement(data) {}

// Linux XP2 RVA 0x2394bb0
void TeamHasMostTerritory::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2394bc0
void TeamHasMostTerritory::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2394bc0: push   rbp
    0x2394bc1: push   r15
    0x2394bc3: push   r14
    0x2394bc5: push   r12
    0x2394bc7: push   rbx
    0x2394bc8: sub    rsp,0x80
    0x2394bcf: mov    r15,rsi
    0x2394bd2: mov    rbx,rdi
    0x2394bd5: call   1e0c690 <GameEffects::Requirements::SimpleRequirement::GetContext() const@plt>
    0x2394bda: mov    rdi,QWORD PTR [rax]
    0x2394bdd: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2394be2: mov    rbp,rax
    0x2394be5: mov    rdi,rbx
    0x2394be8: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2394bed: mov    rdi,QWORD PTR [rax]
    0x2394bf0: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2394bf5: mov    rbx,rax
    0x2394bf8: test   rbp,rbp
    0x2394bfb: je     2394cf5
    0x2394c01: test   rbx,rbx
    0x2394c04: je     2394cf5
    0x2394c0a: mov    rax,QWORD PTR [rbx]
    0x2394c0d: mov    rdi,rbx
    0x2394c10: call   QWORD PTR [rax]
    0x2394c12: mov    r14d,eax
    0x2394c15: mov    rax,QWORD PTR [rbp+0x0]
    0x2394c19: mov    rdi,rbp
    0x2394c1c: call   QWORD PTR [rax+0x8]
    0x2394c1f: mov    rbp,rax
    0x2394c22: test   rbp,rbp
    0x2394c25: je     2394cf5
    0x2394c2b: mov    rax,QWORD PTR [rbx]
    0x2394c2e: mov    rdi,rbx
    0x2394c31: call   QWORD PTR [rax+0x8]
    0x2394c34: mov    rbx,rax
    0x2394c37: mov    rsi,QWORD PTR [rip+0x17868a2]        # 3b1b4e0 <GameEffects::Requirements::TeamHasMostTerritory::GetTerritorySize(GameCore::Player::Instance const*)+0x17867a0>
    0x2394c3e: lea    r12,[rsp+0x50]
    0x2394c43: mov    rdi,r12
    0x2394c46: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2394c4b: mov    rdi,rbx
    0x2394c4e: mov    rsi,r12
    0x2394c51: call   1f35690 <GameEffects::Requirements::Victory::CalcTeamPointsSum(eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2394c56: mov    ebx,eax
    0x2394c58: lea    rdi,[rsp+0x50]
    0x2394c5d: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2394c62: mov    rdi,r15
    0x2394c65: mov    esi,ebx
    0x2394c67: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2394c6c: mov    rdi,r15
    0x2394c6f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2394c74: lea    rdx,[rip+0xb088c0]        # 2e9d53b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7e0b>
    0x2394c7b: mov    rdi,r15
    0x2394c7e: mov    esi,eax
    0x2394c80: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2394c85: mov    rdi,rbp
    0x2394c88: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2394c8d: mov    rdi,rax
    0x2394c90: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2394c95: xorps  xmm0,xmm0
    0x2394c98: movaps XMMWORD PTR [rsp],xmm0
    0x2394c9c: mov    QWORD PTR [rsp+0x10],0x0
    0x2394ca5: mov    rdi,rbp
    0x2394ca8: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2394cad: mov    rdi,rax
    0x2394cb0: call   1ea7980 <GameCore::Player::Manager::GetTeamPlayersMap() const@plt>
    0x2394cb5: mov    rbx,rax
    0x2394cb8: mov    rsi,QWORD PTR [rip+0x1786821]        # 3b1b4e0 <GameEffects::Requirements::TeamHasMostTerritory::GetTerritorySize(GameCore::Player::Instance const*)+0x17867a0>
    0x2394cbf: lea    rdi,[rsp+0x20]
    0x2394cc4: call   1e852e0 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::function<int (*)(GameCore::Player::Instance const*), void>(int (*)(GameCore::Player::Instance const*))@plt>
    0x2394cc9: lea    rdi,[rip+0xb08879]        # 2e9d549 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7e19>
    0x2394cd0: lea    r8,[rsp+0x20]
    0x2394cd5: mov    esi,r14d
    0x2394cd8: mov    rdx,r15
    0x2394cdb: mov    rcx,rbx
    0x2394cde: call   1f6c220 <GameEffects::Requirements::Victory::AddStatusIcon(char const*, GameCore::TeamTypes, Localization::String&, eastl::hash_map<GameCore::TeamTypes, eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator>, eastl::hash<GameCore::TeamTypes>, eastl::equal_to<GameCore::TeamTypes>, eastl::allocator, false> const&, std::__1::function<unsigned int (GameCore::Player::Instance*)>)@plt>
    0x2394ce3: lea    rdi,[rsp+0x20]
    0x2394ce8: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2394ced: mov    rdi,rsp
    0x2394cf0: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2394cf5: add    rsp,0x80
    0x2394cfc: pop    rbx
    0x2394cfd: pop    r12
    0x2394cff: pop    r14
    0x2394d01: pop    r15
    0x2394d03: pop    rbp
    0x2394d04: ret
    0x2394d05: mov    rbx,rax
    0x2394d08: lea    rdi,[rsp+0x20]
    0x2394d0d: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2394d12: jmp    2394d17
    0x2394d14: mov    rbx,rax
    0x2394d17: mov    rdi,rsp
    0x2394d1a: call   1e5e6a0 <std::__1::__vector_base<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int>, std::__1::allocator<std::__1::tuple<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, int> > >::~__vector_base()@plt>
    0x2394d1f: mov    rdi,rbx
    0x2394d22: call   1f76d40 <_Unwind_Resume@plt>
    0x2394d27: mov    rbx,rax
    0x2394d2a: lea    rdi,[rsp+0x50]
    0x2394d2f: call   1e35560 <std::__1::function<unsigned int (GameCore::Player::Instance*)>::~function()@plt>
    0x2394d34: mov    rdi,rbx
    0x2394d37: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2394bc0);
}

// Linux XP2 RVA 0x2394d40
int TeamHasMostTerritory::GetTerritorySize(const Simulation::Requirements::ScenarioBindings& data, int player) {
    return data.Stats(player).GetNumOwnedTiles(data.objects.plots);
}

// Linux XP2 RVA 0x2394d50
bool TeamHasMostTerritory::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect(handles_);
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.turn_started.Subscribe(
        // Linux XP2 RVA 0x2409350
        [this](std::uint32_t) { OnGameTurnStarted(); });
    return true;
}

// Linux XP2 RVA 0x2394e00
// Linux XP2 RVA 0x2394e60
TeamHasMostTerritory::~TeamHasMostTerritory() { Disconnect(handles_); }

// Linux XP2 RVA 0x2394e80
GameEffects::RequirementState TeamHasMostTerritory::Test() {
    namespace v = GameEffects::Requirements::Victory;
    const auto team = data_.Team(GetSubject());
    if (!team || !data_.IsGame(GetContext())) return GameEffects::RequirementState::NotMet;
    const auto& game = data_.world.game;
    v::TeamScoreVec points;
    v::CalculatePoints(points, game.GetTeamPlayersMap(), data_, GetTerritorySize);
    if (!v::ContainsTeam(points, game, *team)) return GameEffects::RequirementState::NotMet;
    return points.size() == 1 || v::ScoreTieBreaker(points, data_.world, *team) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2395240
void TeamHasMostTerritory::OnGameTurnStarted() { Invalidate(); }

} // namespace GameEffects::Requirements
