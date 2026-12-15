#include "GameEffects/Requirements/PlayerHasMostPromotionClass.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2526dc0
PlayerHasMostPromotionClass::PlayerHasMostPromotionClass(Simulation::Requirements::ScenarioBindings& data)
    : Simulation::Requirements::ScenarioRequirement(data) {}

// Linux XP2 RVA 0x23837e0
void PlayerHasMostPromotionClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23837f0
void PlayerHasMostPromotionClass::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23837f0: push   rbp
    0x23837f1: push   r15
    0x23837f3: push   r14
    0x23837f5: push   r12
    0x23837f7: push   rbx
    0x23837f8: sub    rsp,0x30
    0x23837fc: mov    r15,rsi
    0x23837ff: mov    r12,rdi
    0x2383802: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2383807: mov    rbx,rax
    0x238380a: mov    rdi,QWORD PTR [rbx]
    0x238380d: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2383812: mov    r14,rax
    0x2383815: test   r14,r14
    0x2383818: je     238397c
    0x238381e: mov    rdi,QWORD PTR [rbx]
    0x2383821: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2383826: test   rax,rax
    0x2383829: jne    238383c
    0x238382b: mov    rdi,QWORD PTR [rbx]
    0x238382e: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x2383833: test   rax,rax
    0x2383836: je     238397c
    0x238383c: mov    rax,QWORD PTR [r14]
    0x238383f: mov    rdi,r14
    0x2383842: call   QWORD PTR [rax+0x8]
    0x2383845: mov    r14,rax
    0x2383848: test   r14,r14
    0x238384b: je     238397c
    0x2383851: lea    rbx,[rsp+0x10]
    0x2383856: mov    rdi,rbx
    0x2383859: call   1fa45d0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::vector()@plt>
    0x238385e: lea    rsi,[rsp+0xc]
    0x2383863: mov    rdi,r12
    0x2383866: mov    rdx,rbx
    0x2383869: call   1e6af30 <GameEffects::Requirements::PlayerHasMostPromotionClass::CheckUnitCount(int&, eastl::vector<GameCore::Player::Instance const*, eastl::allocator>&) const@plt>
    0x238386e: xor    edi,edi
    0x2383870: test   al,al
    0x2383872: je     2383889
    0x2383874: lea    rdi,[rsp+0x10]
    0x2383879: call   1f55e10 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::size() const@plt>
    0x238387e: cmp    eax,0x1
    0x2383881: mov    edi,0x1
    0x2383886: adc    edi,0x0
    0x2383889: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x238388e: mov    rdi,r15
    0x2383891: mov    rsi,rax
    0x2383894: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x2383899: mov    rdi,r15
    0x238389c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23838a1: lea    rdx,[rip+0xb18fa4]        # 2e9c84c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x711c>
    0x23838a8: mov    rdi,r15
    0x23838ab: mov    esi,eax
    0x23838ad: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23838b2: mov    esi,DWORD PTR [rsp+0xc]
    0x23838b6: mov    rdi,r15
    0x23838b9: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23838be: mov    rdi,r15
    0x23838c1: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23838c6: lea    rdx,[rip+0xb18f93]        # 2e9c860 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7130>
    0x23838cd: mov    rdi,r15
    0x23838d0: mov    esi,eax
    0x23838d2: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23838d7: mov    rdi,r14
    0x23838da: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x23838df: mov    rdi,rax
    0x23838e2: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x23838e7: mov    r14,rax
    0x23838ea: mov    rdi,r14
    0x23838ed: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23838f2: mov    rbx,rax
    0x23838f5: mov    rdi,r14
    0x23838f8: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23838fd: mov    r14,rax
    0x2383900: cmp    rbx,r14
    0x2383903: je     2383944
    0x2383905: add    rbx,0x8
    0x2383909: xor    ebp,ebp
    0x238390b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2383910: mov    rdi,QWORD PTR [rbx-0x8]
    0x2383914: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2383919: mov    rdi,rax
    0x238391c: call   1efea20 <GameCore::Player::Stats::GetWMDCityHits() const@plt>
    0x2383921: lea    rdx,[rbx+0x8]
    0x2383925: mov    cl,0x1
    0x2383927: test   eax,eax
    0x2383929: jg     238392d
    0x238392b: mov    ecx,ebp
    0x238392d: jg     2383939
    0x238392f: cmp    r14,rbx
    0x2383932: mov    rbx,rdx
    0x2383935: mov    ebp,ecx
    0x2383937: jne    2383910
    0x2383939: and    cl,0x1
    0x238393c: or     cl,0x2
    0x238393f: movzx  edi,cl
    0x2383942: jmp    2383949
    0x2383944: mov    edi,0x2
    0x2383949: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x238394e: mov    rdi,r15
    0x2383951: mov    rsi,rax
    0x2383954: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x2383959: mov    rdi,r15
    0x238395c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2383961: lea    rdx,[rip+0xb18f0a]        # 2e9c872 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7142>
    0x2383968: mov    rdi,r15
    0x238396b: mov    esi,eax
    0x238396d: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2383972: lea    rdi,[rsp+0x10]
    0x2383977: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x238397c: add    rsp,0x30
    0x2383980: pop    rbx
    0x2383981: pop    r12
    0x2383983: pop    r14
    0x2383985: pop    r15
    0x2383987: pop    rbp
    0x2383988: ret
    0x2383989: jmp    238398d
    0x238398b: jmp    238398d
    0x238398d: mov    rbx,rax
    0x2383990: lea    rdi,[rsp+0x10]
    0x2383995: call   1e79db0 <eastl::vector<GameCore::Player::Instance const*, eastl::allocator>::~vector()@plt>
    0x238399a: mov    rdi,rbx
    0x238399d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23837f0);
}

// Linux XP2 RVA 0x23839b0
bool PlayerHasMostPromotionClass::CheckUnitCount(int& count, std::vector<int>& tied) const {
    if (!data_.IsGame(GetContext())) return false;
    const auto subject = data_.Player(GetSubject());
    if (!subject) return false;
    count = data_.GetNumUnitsOfPromotionClass(*subject, m_promotionClass);
    for (int player : data_.world.game.GetAliveMajors()) {
        if (player == *subject) continue;
        const int value = data_.GetNumUnitsOfPromotionClass(player, m_promotionClass);
        if (value > count) return false;
        if (value == count) tied.push_back(player);
    }
    return true;
}

// Linux XP2 RVA 0x2383b20
bool PlayerHasMostPromotionClass::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    Disconnect(handles_);
    const auto args = data_.Arguments(parameters);
    m_promotionClass = args.GetStringValue("PromotionClass", "");
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.turn_started.Subscribe(
        // Linux XP2 RVA 0x2403410
        [this](std::uint32_t) { OnGameTurnStarted(); });
    handles_[1] = signals.unit_created.Subscribe(
        // Linux XP2 RVA 0x24034f0
        [this](const auto* unit, const auto*) { OnUnitCreatedOrDestroyed(unit); });
    handles_[2] = signals.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x24035d0
        [this](const auto* unit) { OnUnitCreatedOrDestroyed(unit); });
    return true;
}

// Linux XP2 RVA 0x2383df0
// Linux XP2 RVA 0x2383ec0
PlayerHasMostPromotionClass::~PlayerHasMostPromotionClass() { Disconnect(handles_); }

// Linux XP2 RVA 0x2383ee0
GameEffects::RequirementState PlayerHasMostPromotionClass::Test() {
    int count;
    std::vector<int> tied;
    if (!CheckUnitCount(count, tied)) return GameEffects::RequirementState::NotMet;
    if (tied.empty()) return GameEffects::RequirementState::Met;
    const auto subject = *data_.Player(GetSubject());
    const int score = data_.world.GetScore(subject);
    for (auto it = tied.begin(); it != tied.end();) {
        const int other = data_.world.GetScore(*it);
        if (other > score) return GameEffects::RequirementState::NotMet;
        if (other < score) it = tied.erase(it);
        else ++it;
    }
    for (int player : tied) if (player < subject) return GameEffects::RequirementState::NotMet;
    return GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x2384090
void PlayerHasMostPromotionClass::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x23840a0
void PlayerHasMostPromotionClass::OnUnitCreatedOrDestroyed(const GameCore::Unit::Instance* unit) {
    const auto* promotion = data_.PromotionClass(unit);
    if (promotion && m_promotionClass == promotion) Invalidate();
}

} // namespace GameEffects::Requirements
