#include "GameEffects/Requirements/TeamHasMostPromotionClass.hpp"

#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/TeamVictory.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2552710
TeamHasMostPromotionClass::TeamHasMostPromotionClass(Simulation::Requirements::ScenarioBindings& data)
    : Simulation::Requirements::ScenarioRequirement(data) {}

// Linux XP2 RVA 0x2393b80
void TeamHasMostPromotionClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2393b90
void TeamHasMostPromotionClass::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2393b90: push   rbp
    0x2393b91: push   r15
    0x2393b93: push   r14
    0x2393b95: push   r12
    0x2393b97: push   rbx
    0x2393b98: sub    rsp,0x30
    0x2393b9c: mov    r15,rsi
    0x2393b9f: mov    r12,rdi
    0x2393ba2: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2393ba7: mov    rbx,rax
    0x2393baa: mov    rdi,QWORD PTR [rbx]
    0x2393bad: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2393bb2: mov    r14,rax
    0x2393bb5: test   r14,r14
    0x2393bb8: je     2393d1c
    0x2393bbe: mov    rdi,QWORD PTR [rbx]
    0x2393bc1: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2393bc6: test   rax,rax
    0x2393bc9: jne    2393bdc
    0x2393bcb: mov    rdi,QWORD PTR [rbx]
    0x2393bce: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2393bd3: test   rax,rax
    0x2393bd6: je     2393d1c
    0x2393bdc: mov    rax,QWORD PTR [r14]
    0x2393bdf: mov    rdi,r14
    0x2393be2: call   QWORD PTR [rax+0x8]
    0x2393be5: mov    r14,rax
    0x2393be8: test   r14,r14
    0x2393beb: je     2393d1c
    0x2393bf1: lea    rbx,[rsp+0x10]
    0x2393bf6: mov    rdi,rbx
    0x2393bf9: call   1e1f2c0 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::vector()@plt>
    0x2393bfe: lea    rsi,[rsp+0xc]
    0x2393c03: mov    rdi,r12
    0x2393c06: mov    rdx,rbx
    0x2393c09: call   1f25100 <GameEffects::Requirements::TeamHasMostPromotionClass::CheckUnitCount(int&, eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>&) const@plt>
    0x2393c0e: xor    edi,edi
    0x2393c10: test   al,al
    0x2393c12: je     2393c29
    0x2393c14: lea    rdi,[rsp+0x10]
    0x2393c19: call   1f6e390 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::size() const@plt>
    0x2393c1e: cmp    eax,0x1
    0x2393c21: mov    edi,0x1
    0x2393c26: adc    edi,0x0
    0x2393c29: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x2393c2e: mov    rdi,r15
    0x2393c31: mov    rsi,rax
    0x2393c34: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x2393c39: mov    rdi,r15
    0x2393c3c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2393c41: lea    rdx,[rip+0xb08c04]        # 2e9c84c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x711c>
    0x2393c48: mov    rdi,r15
    0x2393c4b: mov    esi,eax
    0x2393c4d: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2393c52: mov    esi,DWORD PTR [rsp+0xc]
    0x2393c56: mov    rdi,r15
    0x2393c59: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2393c5e: mov    rdi,r15
    0x2393c61: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2393c66: lea    rdx,[rip+0xb08bf3]        # 2e9c860 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7130>
    0x2393c6d: mov    rdi,r15
    0x2393c70: mov    esi,eax
    0x2393c72: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2393c77: mov    rdi,r14
    0x2393c7a: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2393c7f: mov    rdi,rax
    0x2393c82: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2393c87: mov    r14,rax
    0x2393c8a: mov    rdi,r14
    0x2393c8d: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2393c92: mov    rbx,rax
    0x2393c95: mov    rdi,r14
    0x2393c98: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2393c9d: mov    r14,rax
    0x2393ca0: cmp    rbx,r14
    0x2393ca3: je     2393ce4
    0x2393ca5: add    rbx,0x8
    0x2393ca9: xor    ebp,ebp
    0x2393cab: nop    DWORD PTR [rax+rax*1+0x0]
    0x2393cb0: mov    rdi,QWORD PTR [rbx-0x8]
    0x2393cb4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2393cb9: mov    rdi,rax
    0x2393cbc: call   1efea20 <GameCore::Player::Stats::GetWMDCityHits() const@plt>
    0x2393cc1: lea    rdx,[rbx+0x8]
    0x2393cc5: mov    cl,0x1
    0x2393cc7: test   eax,eax
    0x2393cc9: jg     2393ccd
    0x2393ccb: mov    ecx,ebp
    0x2393ccd: jg     2393cd9
    0x2393ccf: cmp    r14,rbx
    0x2393cd2: mov    rbx,rdx
    0x2393cd5: mov    ebp,ecx
    0x2393cd7: jne    2393cb0
    0x2393cd9: and    cl,0x1
    0x2393cdc: or     cl,0x2
    0x2393cdf: movzx  edi,cl
    0x2393ce2: jmp    2393ce9
    0x2393ce4: mov    edi,0x2
    0x2393ce9: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x2393cee: mov    rdi,r15
    0x2393cf1: mov    rsi,rax
    0x2393cf4: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x2393cf9: mov    rdi,r15
    0x2393cfc: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2393d01: lea    rdx,[rip+0xb08b6a]        # 2e9c872 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7142>
    0x2393d08: mov    rdi,r15
    0x2393d0b: mov    esi,eax
    0x2393d0d: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2393d12: lea    rdi,[rsp+0x10]
    0x2393d17: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x2393d1c: add    rsp,0x30
    0x2393d20: pop    rbx
    0x2393d21: pop    r12
    0x2393d23: pop    r14
    0x2393d25: pop    r15
    0x2393d27: pop    rbp
    0x2393d28: ret
    0x2393d29: jmp    2393d2d
    0x2393d2b: jmp    2393d2d
    0x2393d2d: mov    rbx,rax
    0x2393d30: lea    rdi,[rsp+0x10]
    0x2393d35: call   1f33600 <eastl::vector<eastl::fixed_vector<GameCore::Player::Instance*, 64ul, true, eastl::allocator> const*, eastl::allocator>::~vector()@plt>
    0x2393d3a: mov    rdi,rbx
    0x2393d3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2393b90);
}

// Linux XP2 RVA 0x2393d50
bool TeamHasMostPromotionClass::CheckUnitCount(int& count, std::vector<const GameCore::Player::List*>& tied) const {
    if (!data_.IsGame(GetContext())) return false;
    const auto* members = data_.TeamPlayers(GetSubject());
    if (!members) return false;
    count = static_cast<int>(CountPromotionClass(members));
    // Unlike the follower check, XP2 includes the subject's own list.
    for (const auto& [id, other] : data_.world.game.GetTeamPlayersMap()) {
        const int value = static_cast<int>(CountPromotionClass(&other));
        if (value > count) return false;
        if (value == count) tied.push_back(&other);
    }
    return true;
}

// Linux XP2 RVA 0x2393ec0
bool TeamHasMostPromotionClass::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    Disconnect(handles_);
    const auto args = data_.Arguments(parameters);
    m_promotionClass = args.GetStringValue("PromotionClass", "");
    m_team = data_.Team(GetSubject()).value_or(-1);
    auto& signals = data_.world.game.GetSignals();
    handles_[0] = signals.turn_started.Subscribe(
        // Linux XP2 RVA 0x2408e50
        [this](std::uint32_t) { OnGameTurnStarted(); });
    handles_[1] = signals.unit_created.Subscribe(
        // Linux XP2 RVA 0x2408f30
        [this](const auto* unit, const auto*) { OnUnitCreatedOrDestroyed(unit); });
    handles_[2] = signals.unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x2409010
        [this](const auto* unit) { OnUnitCreatedOrDestroyed(unit); });
    return true;
}

// Linux XP2 RVA 0x23941c0
// Linux XP2 RVA 0x2394290
TeamHasMostPromotionClass::~TeamHasMostPromotionClass() { Disconnect(handles_); }

// Linux XP2 RVA 0x23942b0
GameEffects::RequirementState TeamHasMostPromotionClass::Test() {
    int count;
    std::vector<const GameCore::Player::List*> tied;
    if (!CheckUnitCount(count, tied)) return GameEffects::RequirementState::NotMet;
    if (tied.empty()) return GameEffects::RequirementState::Met;
    const auto subject = data_.TeamPlayers(GetSubject());
    const int score = static_cast<int>(CountTeamScore(subject));
    for (auto it = tied.begin(); it != tied.end();) {
        const int other = static_cast<int>(CountTeamScore(*it));
        if (other > score) return GameEffects::RequirementState::NotMet;
        if (other < score) it = tied.erase(it);
        else ++it;
    }
    const int lowest = FindLowestPlayerID(subject);
    for (auto* team : tied) if (FindLowestPlayerID(team) < lowest) return GameEffects::RequirementState::NotMet;
    return GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x2394480
unsigned TeamHasMostPromotionClass::CountTeamScore(const GameCore::Player::List* members) const {
    unsigned result = 0;
    if (members) std::ranges::for_each(*members,
        // Linux XP2 RVA 0x2409070
        [&](const auto* player) { result += data_.world.GetScore(player->GetID()); });
    return result;
}

// Linux XP2 RVA 0x2394500
int TeamHasMostPromotionClass::FindLowestPlayerID(const GameCore::Player::List* members) const {
    int result = -1;
    if (members) std::ranges::for_each(*members,
        // Linux XP2 RVA 0x2409090
        [&](const auto* player) {
            const int id = player->GetID();
            if (result == -1 || id < result) result = id;
        });
    return result;
}

// Linux XP2 RVA 0x2394580
unsigned TeamHasMostPromotionClass::CountPromotionClass(const GameCore::Player::List* members) const {
    unsigned result = 0;
    if (members) std::ranges::for_each(*members,
        // Linux XP2 RVA 0x2409020
        [&](const auto* player) { result += data_.GetNumUnitsOfPromotionClass(player->GetID(), m_promotionClass); });
    return result;
}

// Linux XP2 RVA 0x2394600
void TeamHasMostPromotionClass::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2394610
void TeamHasMostPromotionClass::OnUnitCreatedOrDestroyed(const GameCore::Unit::Instance* unit) {
    const auto* promotion = data_.PromotionClass(unit);
    if (promotion && m_promotionClass == promotion) Invalidate();
}

} // namespace GameEffects::Requirements
