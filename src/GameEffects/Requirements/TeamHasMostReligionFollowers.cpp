#include "GameEffects/Requirements/TeamHasMostReligionFollowers.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Requirements/Victory/Functions.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2553410
TeamHasMostReligionFollowers::TeamHasMostReligionFollowers(Simulation::Requirements::ScenarioBindings& data)
    : Simulation::Requirements::ScenarioRequirement(data) {}

// Linux XP2 RVA 0x2394670
void TeamHasMostReligionFollowers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2394680
void TeamHasMostReligionFollowers::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2394680: push   r15
    0x2394682: push   r14
    0x2394684: push   rbx
    0x2394685: sub    rsp,0x30
    0x2394689: mov    r15,rsi
    0x239468c: mov    rbx,rdi
    0x239468f: lea    r14,[rsp+0x10]
    0x2394694: mov    rdi,r14
    0x2394697: call   1e1f2c0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::vector()@plt>
    0x239469c: lea    rsi,[rsp+0xc]
    0x23946a1: mov    rdi,rbx
    0x23946a4: mov    rdx,r14
    0x23946a7: call   1f9ce10 <GameEffects::Requirements::TeamHasMostReligionFollowers::CheckFollowerCount(int&, eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>&) const@plt>
    0x23946ac: xor    edi,edi
    0x23946ae: test   al,al
    0x23946b0: je     23946c7
    0x23946b2: lea    rdi,[rsp+0x10]
    0x23946b7: call   1f6e390 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::size() const@plt>
    0x23946bc: cmp    eax,0x1
    0x23946bf: mov    edi,0x1
    0x23946c4: adc    edi,0x0
    0x23946c7: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x23946cc: mov    r14,rax
    0x23946cf: mov    esi,DWORD PTR [rsp+0xc]
    0x23946d3: mov    rdi,r15
    0x23946d6: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23946db: mov    rdi,r15
    0x23946de: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23946e3: lea    rdx,[rip+0xbe6fbf]        # 2f7b6a9 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICityManager, GameCore::City::Manager>+0x49>
    0x23946ea: mov    rdi,r15
    0x23946ed: mov    esi,eax
    0x23946ef: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23946f4: mov    rdi,r15
    0x23946f7: mov    rsi,r14
    0x23946fa: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x23946ff: mov    rdi,r15
    0x2394702: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2394707: lea    rdx,[rip+0xb08d61]        # 2e9d46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d3f>
    0x239470e: mov    rdi,r15
    0x2394711: mov    esi,eax
    0x2394713: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2394718: lea    rdi,[rsp+0x10]
    0x239471d: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x2394722: add    rsp,0x30
    0x2394726: pop    rbx
    0x2394727: pop    r14
    0x2394729: pop    r15
    0x239472b: ret
    0x239472c: jmp    239472e
    0x239472e: mov    rbx,rax
    0x2394731: lea    rdi,[rsp+0x10]
    0x2394736: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x239473b: mov    rdi,rbx
    0x239473e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2394680);
}

// Linux XP2 RVA 0x2394750
bool TeamHasMostReligionFollowers::CheckFollowerCount(int& count, std::vector<const GameCore::Player::List*>& tied) const {
    return GameEffects::Requirements::Victory::CheckTeamPointsSumLead(
        data_, GetContext(), GetSubject(), count, tied,
        // Linux XP2 RVA 0x2409260
        [](const Simulation::Requirements::ScenarioBindings& data, int player) { return data.Followers(player); });
}

// Linux XP2 RVA 0x23947d0
bool TeamHasMostReligionFollowers::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect(handles_);
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.turn_started.Subscribe(
        // Linux XP2 RVA 0x24091a0
        [this](std::uint32_t) { OnGameTurnStarted(); });
    return true;
}

// Linux XP2 RVA 0x2394880
// Linux XP2 RVA 0x23948f0
TeamHasMostReligionFollowers::~TeamHasMostReligionFollowers() { Disconnect(handles_); }

// Linux XP2 RVA 0x2394910
GameEffects::RequirementState TeamHasMostReligionFollowers::Test() {
    int count;
    std::vector<const GameCore::Player::List*> tied;
    return CheckFollowerCount(count, tied) && tied.empty() ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2394b90
void TeamHasMostReligionFollowers::OnGameTurnStarted() { Invalidate(); }

} // namespace GameEffects::Requirements
