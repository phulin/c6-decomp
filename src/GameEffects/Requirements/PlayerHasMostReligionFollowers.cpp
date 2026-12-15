#include "GameEffects/Requirements/PlayerHasMostReligionFollowers.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2527a30
PlayerHasMostReligionFollowers::PlayerHasMostReligionFollowers(Simulation::Requirements::ScenarioBindings& data)
    : Simulation::Requirements::ScenarioRequirement(data) {}

// Linux XP2 RVA 0x2384100
void PlayerHasMostReligionFollowers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2384110
void PlayerHasMostReligionFollowers::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2384110: push   r15
    0x2384112: push   r14
    0x2384114: push   rbx
    0x2384115: sub    rsp,0x30
    0x2384119: mov    r15,rsi
    0x238411c: mov    rbx,rdi
    0x238411f: lea    r14,[rsp+0x10]
    0x2384124: mov    rdi,r14
    0x2384127: call   1fa45d0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::vector()@plt>
    0x238412c: lea    rsi,[rsp+0xc]
    0x2384131: mov    rdi,rbx
    0x2384134: mov    rdx,r14
    0x2384137: call   1facfb0 <GameEffects::Requirements::PlayerHasMostReligionFollowers::CheckFollowerCount(int&, eastl::vector<GameCore::Player::Instance const*, eastl::allocator>&) const@plt>
    0x238413c: xor    edi,edi
    0x238413e: test   al,al
    0x2384140: je     2384157
    0x2384142: lea    rdi,[rsp+0x10]
    0x2384147: call   1f55e10 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::size() const@plt>
    0x238414c: cmp    eax,0x1
    0x238414f: mov    edi,0x1
    0x2384154: adc    edi,0x0
    0x2384157: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x238415c: mov    r14,rax
    0x238415f: mov    esi,DWORD PTR [rsp+0xc]
    0x2384163: mov    rdi,r15
    0x2384166: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x238416b: mov    rdi,r15
    0x238416e: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2384173: lea    rdx,[rip+0xbf752f]        # 2f7b6a9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x49>
    0x238417a: mov    rdi,r15
    0x238417d: mov    esi,eax
    0x238417f: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2384184: mov    rdi,r15
    0x2384187: mov    rsi,r14
    0x238418a: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x238418f: mov    rdi,r15
    0x2384192: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2384197: lea    rdx,[rip+0xb192d1]        # 2e9d46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d3f>
    0x238419e: mov    rdi,r15
    0x23841a1: mov    esi,eax
    0x23841a3: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23841a8: lea    rdi,[rsp+0x10]
    0x23841ad: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x23841b2: add    rsp,0x30
    0x23841b6: pop    rbx
    0x23841b7: pop    r14
    0x23841b9: pop    r15
    0x23841bb: ret
    0x23841bc: jmp    23841be
    0x23841be: mov    rbx,rax
    0x23841c1: lea    rdi,[rsp+0x10]
    0x23841c6: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x23841cb: mov    rdi,rbx
    0x23841ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2384110);
}

// Linux XP2 RVA 0x23841e0
bool PlayerHasMostReligionFollowers::CheckFollowerCount(int& count, std::vector<int>& tied) const {
    if (!data_.IsGame(GetContext())) return false;
    const auto subject = data_.Player(GetSubject());
    if (!subject) return false;
    count = data_.Followers(*subject);
    for (int player : data_.world.game.GetAliveMajors()) {
        if (player == *subject) continue;
        const int value = data_.Followers(player);
        if (value > count) return false;
        if (value == count) tied.push_back(player);
    }
    return true;
}

// Linux XP2 RVA 0x2384320
bool PlayerHasMostReligionFollowers::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect(handles_);
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.turn_started.Subscribe(
        // Linux XP2 RVA 0x24036b0
        [this](std::uint32_t) { OnGameTurnStarted(); });
    return true;
}

// Linux XP2 RVA 0x23843d0
// Linux XP2 RVA 0x2384440
PlayerHasMostReligionFollowers::~PlayerHasMostReligionFollowers() { Disconnect(handles_); }

// Linux XP2 RVA 0x2384460
GameEffects::RequirementState PlayerHasMostReligionFollowers::Test() {
    int count;
    std::vector<int> tied;
    return CheckFollowerCount(count, tied) && tied.empty() ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23844d0
void PlayerHasMostReligionFollowers::OnGameTurnStarted() { Invalidate(); }

} // namespace GameEffects::Requirements
