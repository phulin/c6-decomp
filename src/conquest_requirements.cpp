#include "c6/conquest_requirements.hpp"
#include "c6/player_events.hpp"
#include "c6/requirement_system.hpp"

namespace c6::city_transfer {

static bool city_state_origin(const World& world, const Record& city) {
    const auto original = GetOriginalOwner(city);
    const auto& game = world.cities.grants.game;
    return !game.IsMajor(original) && !game.IsBarbarian(original);
}

// Linux XP2 RVA 0x2a599e0
Record* Player::EditCapitalCity() {
    auto it = world.cities.players.find(owner);
    if (it != world.cities.players.end())
        for (auto& [id, city] : it->second.cities)
            if (city.IsCapital()) return &city;
    return nullptr;
}

// Linux XP2 RVA 0x2a59cb0
Hash Player::GetNextCapturedCityID() const {
    const auto it = world.cities.players.find(owner);
    if (it != world.cities.players.end())
        for (const auto& [id, city] : it->second.cities)
            if (world.state(city).activation.GetJustConqueredFrom() != -1) return city.GetID();
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2a59d70
Hash Player::GetNextRebelledCityID() const {
    const auto it = world.cities.players.find(owner);
    if (it != world.cities.players.end())
        for (const auto& [id, city] : it->second.cities)
            if (world.state(city).activation.GetJustRebelledFrom() != -1) return city.GetID();
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2a5af60
Int Player::GetNumCapturedCityStates() const {
    Int count = 0;
    const auto it = world.cities.players.find(owner);
    if (it != world.cities.players.end())
        for (const auto& [id, city] : it->second.cities)
            if (city.GetOwner() != GetOriginalOwner(city) && city_state_origin(world, city)) ++count;
    return count;
}

// Linux XP2 RVA 0x2a5b040
Int Player::GetNumOriginalCities() const {
    Int count = 0;
    const auto it = world.cities.players.find(owner);
    if (it != world.cities.players.end())
        for (const auto& [id, city] : it->second.cities)
            if (city.GetOwner() == GetOriginalOwner(city)) ++count;
    return count;
}

} // namespace c6::city_transfer

namespace c6::requirements {

using City = found_city::Record;

bool ConquestQueries::Register(modifiers::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    if (name == PlayerConqueredXCityStates::GetTypeName())
        system.leaf_types[type].create = [this] { return std::make_shared<PlayerConqueredXCityStates>(*this); };
    else if (name == TeamConqueredXCityStates::GetTypeName())
        system.leaf_types[type].create = [this] { return std::make_shared<TeamConqueredXCityStates>(*this); };
    else return false;
    return true;
}

// Linux XP2 RVA 0x2518d40
PlayerConqueredXCityStates::PlayerConqueredXCityStates(ConquestQueries& queries) : queries_(queries) {}

// Linux XP2 RVA 0x237cec0
PlayerConqueredXCityStates::~PlayerConqueredXCityStates() {
    if (handle_) handle_();
}

// Linux XP2 RVA 0x237cc50
std::string_view PlayerConqueredXCityStates::GetTypeName() {
    return "REQUIREMENT_PLAYER_CONQUERED_X_CITY_STATES";
}

// Linux XP2 RVA 0x237cd90
bool PlayerConqueredXCityStates::OnInitialize(const Parameters& parameters) {
    threshold_q8_ = queries_.arguments(parameters).GetNumericValue("CityStatesConquered", 0);
    if (handle_) handle_();
    handle_ = queries_.world.cities.grants.game.GetSignals().city_conquered.Subscribe(
        // Linux XP2 RVA 0x2400350
        [this](Id old, const City* city) { OnCityConquered(old, city); });
    return true;
}

// Linux XP2 RVA 0x237cf50
State PlayerConqueredXCityStates::Test() {
    if (!queries_.game_context(GetContext())) return NotMet;
    const auto owner = queries_.player(GetSubject());
    const auto& game = queries_.world.cities.grants.game;
    if (!owner) return NotMet;
    if (!game.GetWasEverAliveMinorsCount()) return NeverMet;
    const auto captured = city_transfer::Player{queries_.world, *owner}.GetNumCapturedCityStates();
    return captured >= (threshold_q8_ >> 8) ? Met : NotMet;
}

// Linux XP2 RVA 0x237d020
void PlayerConqueredXCityStates::OnCityConquered(Id old, const City* city) {
    const auto owner = queries_.player(GetSubject());
    if (owner && city && (*owner == city->GetOwner() || *owner == old) &&
        city_transfer::city_state_origin(queries_.world, *city)) Invalidate();
}

// Linux XP2 RVA 0x2550710
TeamConqueredXCityStates::TeamConqueredXCityStates(ConquestQueries& queries) : queries_(queries) {}

// Linux XP2 RVA 0x2391e50
TeamConqueredXCityStates::~TeamConqueredXCityStates() {
    for (auto it = handles_.rbegin(); it != handles_.rend(); ++it)
        if (*it) (*it)();
}

// Linux XP2 RVA 0x2391a60
std::string_view TeamConqueredXCityStates::GetTypeName() {
    return "REQUIREMENT_TEAM_CONQUERED_X_CITY_STATES";
}

// Linux XP2 RVA 0x2391bf0
bool TeamConqueredXCityStates::OnInitialize(const Parameters& parameters) {
    threshold_q8_ = queries_.arguments(parameters).GetNumericValue("CityStatesConquered", 0);
    for (auto& off : handles_) if (off) off();
    auto& signals = queries_.world.cities.grants.game.GetSignals();
    handles_[0] = signals.city_conquered.Subscribe(
        // Linux XP2 RVA 0x2407f80
        [this](Id old, const City* city) { OnCityConquered(old, city); });
    handles_[1] = signals.city_ceded.Subscribe(
        // Linux XP2 RVA 0x2408060
        [this](Id old, const City* city) { OnCityCeded(old, city); });
    handles_[2] = signals.city_returned.Subscribe(
        // Linux XP2 RVA 0x2408140
        [this](Id old, const City* city) { OnCityReturned(old, city); });
    return true;
}

// Linux XP2 RVA 0x2391f40
State TeamConqueredXCityStates::Test() {
    if (!queries_.game_context(GetContext())) return NotMet;
    const auto team = queries_.team(GetSubject());
    const auto& game = queries_.world.cities.grants.game;
    if (!team) return NotMet;
    if (!game.GetWasEverAliveMinorsCount()) return NeverMet;
    const auto* members = game.GetTeamPlayers(*team);
    if (!members) return NotMet;
    std::uint32_t count = 0;
    std::ranges::for_each(*members,
        // Linux XP2 RVA 0x2408150
        [&](Id member) { count += city_transfer::Player{queries_.world, member}.GetNumCapturedCityStates(); });
    return Id(count) >= (threshold_q8_ >> 8) ? Met : NotMet;
}

void TeamConqueredXCityStates::changed(Id old, const City* city) {
    const auto team = queries_.team(GetSubject());
    if (!team || !city || !city_transfer::city_state_origin(queries_.world, *city)) return;
    const auto& game = queries_.world.cities.grants.game;
    if (*team == game.GetTeam(city->GetOwner()) || *team == game.GetTeam(old)) Invalidate();
}

// Linux XP2 RVA 0x2392060
void TeamConqueredXCityStates::OnCityConquered(Id old, const City* city) { changed(old, city); }

// Linux XP2 RVA 0x2392120
void TeamConqueredXCityStates::OnCityCeded(Id old, const City* city) { changed(old, city); }

// Linux XP2 RVA 0x23921e0
void TeamConqueredXCityStates::OnCityReturned(Id old, const City* city) { changed(old, city); }

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerConqueredXCityStates
// XP2 pending 0x237cf30
c6::requirements::PlayerConqueredXCityStates::~PlayerConqueredXCityStates() {
    /* XP2 assembly
    0x237cf30: push   rbx
    0x237cf31: mov    rbx,rdi
    0x237cf34: call   1eb5530 <GameEffects::Requirements::PlayerConqueredXCityStates::~PlayerConqueredXCityStates()@plt>
    0x237cf39: mov    rdi,rbx
    0x237cf3c: pop    rbx
    0x237cf3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237cf30";
}
// XP2 pending 0x237cc60
void c6::requirements::PlayerConqueredXCityStates::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237cc60: ret
    */
    throw "TODO: reconstruct 0x237cc60";
}
// XP2 pending 0x237cc70
void c6::requirements::PlayerConqueredXCityStates::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x237cc70: push   rbp
    0x237cc71: push   r15
    0x237cc73: push   r14
    0x237cc75: push   r12
    0x237cc77: push   rbx
    0x237cc78: mov    r14,rsi
    0x237cc7b: mov    r15,rdi
    0x237cc7e: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x237cc83: mov    rbp,rax
    0x237cc86: mov    rdi,QWORD PTR [rbp+0x0]
    0x237cc8a: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x237cc8f: mov    rbx,rax
    0x237cc92: test   rbx,rbx
    0x237cc95: je     237cd4b
    0x237cc9b: mov    rdi,QWORD PTR [rbp+0x0]
    0x237cc9f: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x237cca4: mov    r12,rax
    0x237cca7: test   r12,r12
    0x237ccaa: jne    237ccc1
    0x237ccac: mov    rdi,QWORD PTR [rbp+0x0]
    0x237ccb0: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x237ccb5: mov    r12,rax
    0x237ccb8: test   r12,r12
    0x237ccbb: je     237cd4b
    0x237ccc1: mov    rax,QWORD PTR [rbx]
    0x237ccc4: mov    rdi,rbx
    0x237ccc7: call   QWORD PTR [rax+0x8]
    0x237ccca: mov    rbx,rax
    0x237cccd: test   rbx,rbx
    0x237ccd0: je     237cd4b
    0x237ccd2: mov    rax,QWORD PTR [r12]
    0x237ccd6: mov    rdi,r12
    0x237ccd9: call   QWORD PTR [rax+0x8]
    0x237ccdc: mov    rbp,rax
    0x237ccdf: mov    rdi,rbp
    0x237cce2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x237cce7: mov    rdi,rbp
    0x237ccea: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x237ccef: mov    rdi,rax
    0x237ccf2: call   1e26c90 <GameCore::Player::Cities::GetNumCapturedCityStates() const@plt>
    0x237ccf7: mov    ebp,eax
    0x237ccf9: mov    rdi,r14
    0x237ccfc: mov    esi,ebp
    0x237ccfe: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x237cd03: mov    rdi,r14
    0x237cd06: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237cd0b: lea    rdx,[rip+0xb1f47a]        # 2e9c18c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6a5c>
    0x237cd12: mov    rdi,r14
    0x237cd15: mov    esi,eax
    0x237cd17: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x237cd1c: mov    rdi,rbx
    0x237cd1f: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x237cd24: mov    rdi,rax
    0x237cd27: call   1e3f420 <GameCore::Player::Manager::GetWasEverAliveMinorsCount() const@plt>
    0x237cd2c: test   eax,eax
    0x237cd2e: jle    237cd54
    0x237cd30: add    r15,0x88
    0x237cd37: mov    rdi,r15
    0x237cd3a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x237cd3f: xor    edi,edi
    0x237cd41: cmp    ebp,eax
    0x237cd43: setge  dil
    0x237cd47: add    edi,edi
    0x237cd49: jmp    237cd59
    0x237cd4b: pop    rbx
    0x237cd4c: pop    r12
    0x237cd4e: pop    r14
    0x237cd50: pop    r15
    0x237cd52: pop    rbp
    0x237cd53: ret
    0x237cd54: mov    edi,0x3
    0x237cd59: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x237cd5e: mov    rdi,r14
    0x237cd61: mov    rsi,rax
    0x237cd64: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x237cd69: mov    rdi,r14
    0x237cd6c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237cd71: lea    rdx,[rip+0xb206f7]        # 2e9d46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d3f>
    0x237cd78: mov    rdi,r14
    0x237cd7b: mov    esi,eax
    0x237cd7d: pop    rbx
    0x237cd7e: pop    r12
    0x237cd80: pop    r14
    0x237cd82: pop    r15
    0x237cd84: pop    rbp
    0x237cd85: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    */
    throw "TODO: reconstruct 0x237cc70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamConqueredXCityStates
// XP2 pending 0x2391f20
c6::requirements::TeamConqueredXCityStates::~TeamConqueredXCityStates() {
    /* XP2 assembly
    0x2391f20: push   rbx
    0x2391f21: mov    rbx,rdi
    0x2391f24: call   1fb65a0 <GameEffects::Requirements::TeamConqueredXCityStates::~TeamConqueredXCityStates()@plt>
    0x2391f29: mov    rdi,rbx
    0x2391f2c: pop    rbx
    0x2391f2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2391f20";
}
// XP2 pending 0x2391a70
void c6::requirements::TeamConqueredXCityStates::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2391a70: ret
    */
    throw "TODO: reconstruct 0x2391a70";
}
// XP2 pending 0x2391a80
void c6::requirements::TeamConqueredXCityStates::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2391a80: push   rbp
    0x2391a81: push   r15
    0x2391a83: push   r14
    0x2391a85: push   r13
    0x2391a87: push   r12
    0x2391a89: push   rbx
    0x2391a8a: sub    rsp,0x18
    0x2391a8e: mov    r14,rsi
    0x2391a91: mov    r12,rdi
    0x2391a94: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x2391a99: mov    rbx,rax
    0x2391a9c: mov    rdi,QWORD PTR [rbx]
    0x2391a9f: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x2391aa4: mov    r15,rax
    0x2391aa7: test   r15,r15
    0x2391aaa: je     2391bda
    0x2391ab0: mov    rdi,QWORD PTR [rbx]
    0x2391ab3: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2391ab8: mov    r13,rax
    0x2391abb: test   r13,r13
    0x2391abe: jne    2391ad4
    0x2391ac0: mov    rdi,QWORD PTR [rbx]
    0x2391ac3: call   1eeba10 <GameEffects::ITeamInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::ITeamInterface>()@plt>
    0x2391ac8: mov    r13,rax
    0x2391acb: test   r13,r13
    0x2391ace: je     2391bda
    0x2391ad4: mov    rax,QWORD PTR [r15]
    0x2391ad7: mov    rdi,r15
    0x2391ada: call   QWORD PTR [rax+0x8]
    0x2391add: mov    r15,rax
    0x2391ae0: test   r15,r15
    0x2391ae3: je     2391bda
    0x2391ae9: mov    rax,QWORD PTR [r13+0x0]
    0x2391aed: mov    rdi,r13
    0x2391af0: call   QWORD PTR [rax+0x8]
    0x2391af3: mov    rbp,rax
    0x2391af6: test   rbp,rbp
    0x2391af9: je     2391bda
    0x2391aff: mov    DWORD PTR [rsp+0xc],0x0
    0x2391b07: mov    rdi,rbp
    0x2391b0a: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2391b0f: mov    rbx,rax
    0x2391b12: mov    rdi,rbp
    0x2391b15: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2391b1a: mov    r13,rax
    0x2391b1d: lea    rax,[rsp+0xc]
    0x2391b22: mov    QWORD PTR [rsp+0x10],rax
    0x2391b27: cmp    rbx,r13
    0x2391b2a: je     2391b54
    0x2391b2c: lea    rbp,[rsp+0x10]
    0x2391b31: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2391b40: mov    rsi,QWORD PTR [rbx]
    0x2391b43: mov    rdi,rbp
    0x2391b46: call   2407e90 <GameEffects::Requirements::TeamConqueredXCityStates::PushTextArguments(Localization::String&) const::$_276::operator()(GameCore::Player::Instance const*) const>
    0x2391b4b: add    rbx,0x8
    0x2391b4f: cmp    r13,rbx
    0x2391b52: jne    2391b40
    0x2391b54: mov    esi,DWORD PTR [rsp+0xc]
    0x2391b58: mov    rdi,r14
    0x2391b5b: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2391b60: mov    rdi,r14
    0x2391b63: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2391b68: lea    rdx,[rip+0xb0a61d]        # 2e9c18c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6a5c>
    0x2391b6f: mov    rdi,r14
    0x2391b72: mov    esi,eax
    0x2391b74: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2391b79: mov    rdi,r15
    0x2391b7c: call   1e18990 <GameCore::Game::Instance::GetPlayerManager() const@plt>
    0x2391b81: mov    rdi,rax
    0x2391b84: call   1e3f420 <GameCore::Player::Manager::GetWasEverAliveMinorsCount() const@plt>
    0x2391b89: test   eax,eax
    0x2391b8b: jle    2391bac
    0x2391b8d: mov    ebx,DWORD PTR [rsp+0xc]
    0x2391b91: add    r12,0x88
    0x2391b98: mov    rdi,r12
    0x2391b9b: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2391ba0: xor    edi,edi
    0x2391ba2: cmp    ebx,eax
    0x2391ba4: setge  dil
    0x2391ba8: add    edi,edi
    0x2391baa: jmp    2391bb1
    0x2391bac: mov    edi,0x3
    0x2391bb1: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x2391bb6: mov    rdi,r14
    0x2391bb9: mov    rsi,rax
    0x2391bbc: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x2391bc1: mov    rdi,r14
    0x2391bc4: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2391bc9: lea    rdx,[rip+0xb0b89f]        # 2e9d46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d3f>
    0x2391bd0: mov    rdi,r14
    0x2391bd3: mov    esi,eax
    0x2391bd5: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2391bda: add    rsp,0x18
    0x2391bde: pop    rbx
    0x2391bdf: pop    r12
    0x2391be1: pop    r13
    0x2391be3: pop    r14
    0x2391be5: pop    r15
    0x2391be7: pop    rbp
    0x2391be8: ret
    */
    throw "TODO: reconstruct 0x2391a80";
}
#endif // XP2 scaffold
