#include "c6/religion_requirements.hpp"
#include "c6/turn.hpp"

namespace c6::requirements {
namespace {
using religion::Id;
using religion::none;

bool owns(const ReligionCity* city, std::optional<Id> player) {
    return city && city->faith && player && city->faith->parent->owner.id == *player;
}

bool received(const religion::GameReligion& game, Id player, Id type) {
    for (const auto* city : game.ever_alive_cities) {
        if (city->parent->owner.id == player && city->GetMajorityReligion() == type) return true;
    }
    return false;
}
} // namespace

ReligionRequirement::~ReligionRequirement() {
    if (stop_) stop_();
}

void ReligionRequirement::Listen(Unsubscribe next) {
    if (stop_) stop_();
    stop_ = std::move(next);
}

const religion::PlayerReligion* ReligionRequirement::Player(const Object& object) const {
    const auto id = queries_.player_id(object);
    return id ? queries_.player(*id) : nullptr;
}

// Linux XP2 RVA 0x2384cc0
bool PlayerHasPantheon::OnInitialize(const Parameters&) {
    Listen(queries_.signals.pantheon.Subscribe(
        // Linux XP2 RVA 0x2403950
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangedPantheon(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x2384df0
State PlayerHasPantheon::Test() {
    const auto belief = queries_.belief(GetContext());
    const auto* player = Player(GetSubject());
    return belief && player && queries_.world.players.at(player->id).GetPantheon() == *belief
        ? Met : NotMet;
}

// Linux XP2 RVA 0x2384e70
void PlayerHasPantheon::OnCityChangedPantheon(const ReligionCity* city, Id, Id) {
    if (owns(city, queries_.player_id(GetSubject()))) Invalidate();
}

// Linux XP2 RVA 0x2374b60
bool CityFollowsPantheon::OnInitialize(const Parameters&) {
    Listen(queries_.signals.pantheon.Subscribe(
        // Linux XP2 RVA 0x23fd840
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangedPantheon(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x2374c90
State CityFollowsPantheon::Test() {
    const auto belief = queries_.belief(GetContext());
    const auto* city = queries_.city(GetSubject());
    return belief && city && city->faith && city->faith->GetActivePantheon(queries_.world) == *belief
        ? Met : NotMet;
}

// Linux XP2 RVA 0x2374d10
void CityFollowsPantheon::OnCityChangedPantheon(const ReligionCity* city, Id, Id) {
    const auto* subject = queries_.city(GetSubject());
    if (subject && subject->faith && city && subject->id == city->id) Invalidate();
}

// Linux XP2 RVA 0x2374d90
bool CityFollowsReligion::OnInitialize(const Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x23fd920
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangedReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x2374ec0
State CityFollowsReligion::Test() {
    const auto* city = queries_.city(GetSubject());
    if (!city || !city->faith) return NotMet;
    const auto& faith = *city->faith;
    if (const auto key = queries_.religion(GetContext())) {
        if (faith.GetMajorityReligion() == key->type) return Met;
        return faith.parent->owner.GainsAllFollowerBeliefs() && faith.GetNumFollowers(key->type) > 0
            ? Met : NotMet;
    }
    const auto* player = Player(GetContext());
    if (!player || !queries_.game) return NotMet;
    const auto* row = queries_.game->GetReligionCreatedByPlayer(player->id);
    return row && faith.GetMajorityReligion() == row->type ? Met : NotMet;
}

// Linux XP2 RVA 0x2374fd0
void CityFollowsReligion::OnCityChangedReligion(const ReligionCity* city, Id, Id) {
    const auto* subject = queries_.city(GetSubject());
    if (subject && subject->faith && city && subject->id == city->id) Invalidate();
}

// Linux XP2 RVA 0x2379c30
bool FoundedNoReligion::OnInitialize(const Parameters&) {
    Listen(queries_.signals.founded.Subscribe(
        // Linux XP2 RVA 0x23ff910
        [this](Id player, Id type) {
            OnReligionFounded(player, type);
        }));
    return true;
}

// Linux XP2 RVA 0x2379d60
State FoundedNoReligion::Test() {
    const auto* player = Player(GetContext());
    return player && queries_.game && player->GetReligionTypeCreated(*queries_.game) != none
        ? NeverMet : Met;
}

// Linux XP2 RVA 0x2379db0
void FoundedNoReligion::OnReligionFounded(Id, Id) {
    Invalidate();
}

// Linux XP2 RVA 0x23baf10
bool PlayerFoundedNoReligion::OnInitialize(const Parameters&) {
    Listen(queries_.signals.founded.Subscribe(
        // Linux XP2 RVA 0x24131f0
        [this](Id player, Id type) {
            OnReligionFounded(player, type);
        }));
    return true;
}

// Linux XP2 RVA 0x23bb040
State PlayerFoundedNoReligion::Test() {
    const auto* player = Player(GetSubject());
    return player && queries_.game && player->GetReligionTypeCreated(*queries_.game) != none
        ? NeverMet : Met;
}

// Linux XP2 RVA 0x23bb090
void PlayerFoundedNoReligion::OnReligionFounded(Id, Id) {
    Invalidate();
}

// Linux XP2 RVA 0x237f1f0
bool PlayerFoundedReligionWithBelief::OnInitialize(const Parameters&) {
    Listen(queries_.signals.belief_added.Subscribe(
        // Linux XP2 RVA 0x2400dd0
        [this](Id player, Id type, Id belief) {
            OnBeliefAddedToReligion(player, type, belief);
        }));
    return true;
}

// Linux XP2 RVA 0x237f380
State PlayerFoundedReligionWithBelief::Test() {
    const auto* player = Player(GetSubject());
    if (!queries_.game || !player) return NotMet;
    const auto* row = queries_.game->GetReligionCreatedByPlayer(player->id);
    return row && std::ranges::find(row->beliefs, belief_) != row->beliefs.end() ? Met : NotMet;
}

// Linux XP2 RVA 0x237f440
void PlayerFoundedReligionWithBelief::OnBeliefAddedToReligion(Id, Id, Id belief) {
    if (belief == belief_) Invalidate();
}

// Linux XP2 RVA 0x237ef30
bool PlayerFoundedOurReligion::OnInitialize(const Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x2400cf0
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangesReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x237f060
State PlayerFoundedOurReligion::Test() {
    const auto* context = Player(GetContext());
    const auto* subject = Player(GetSubject());
    if (!context || !subject || !queries_.game) return NotMet;
    const auto type = subject->GetReligionTypeCreated(*queries_.game);
    return type != none && context->GetReligionInMajorityOfCities(*queries_.game) == type
        ? Met : NotMet;
}

// Linux XP2 RVA 0x237f100
void PlayerFoundedOurReligion::OnCityChangesReligion(const ReligionCity* city, Id previous, Id current) {
    const auto* context = Player(GetContext());
    const auto* subject = Player(GetSubject());
    if (!context || !subject || !queries_.game || !owns(city, context->id)) return;
    const auto type = subject->GetReligionTypeCreated(*queries_.game);
    if (previous == type || current == type) Invalidate();
}

// Linux XP2 RVA 0x2387400
bool PlayerMajorityReligionIsOwner::OnInitialize(const Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x2404880
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangedReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x2387530
State PlayerMajorityReligionIsOwner::Test() {
    const auto members = queries_.team(GetContext());
    if (members.empty() || !queries_.game) return NotMet;
    const auto* subject = Player(GetSubject());
    if (!subject) return NotMet;
    const auto type = subject->GetReligionInMajorityOfCities(*queries_.game);
    const auto* row = type == none ? nullptr : queries_.game->GetReligion(type);
    if (!row || row->founder == none) return NotMet;
    return std::ranges::find(members, row->founder) != members.end() ? Met : NotMet;
}

// Linux XP2 RVA 0x2387620
void PlayerMajorityReligionIsOwner::OnCityChangedReligion(const ReligionCity* city, Id, Id) {
    if (city && owns(city, queries_.player_id(GetSubject()))) Invalidate();
}

// Linux XP2 RVA 0x2388b70
bool PlayerReligionReceived::OnInitialize(const Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x2404ec0
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangedReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x2388ca0
State PlayerReligionReceived::Test() {
    const auto context = queries_.player_id(GetContext());
    const auto* subject = Player(GetSubject());
    if (!context || !subject || !queries_.game) return NotMet;
    const auto type = subject->GetReligionTypeCreated(*queries_.game);
    if (type <= 0) return NotMet;
    return received(*queries_.game, *context, type) ? Met : NotMet;
}

// Linux XP2 RVA 0x2388db0
void PlayerReligionReceived::OnCityChangedReligion(const ReligionCity* city, Id, Id) {
    if (owns(city, queries_.player_id(GetContext()))) Invalidate();
}

// Linux XP2 RVA 0x2388800
bool PlayerReligionNotReceived::OnInitialize(const Parameters&) {
    Listen(queries_.signals.conversion.Subscribe(
        // Linux XP2 RVA 0x2404de0
        [this](const ReligionCity* city, Id previous, Id current) {
            OnCityChangedReligion(city, previous, current);
        }));
    return true;
}

// Linux XP2 RVA 0x23889b0
State PlayerReligionNotReceived::Test() {
    const auto context = queries_.player_id(GetContext());
    const auto* subject = Player(GetSubject());
    if (!context || !subject || !queries_.game) return NotMet;
    const auto type = subject->GetReligionTypeCreated(*queries_.game);
    if (type <= 0) return NotMet;
    const auto* row = queries_.game->GetReligion(type);
    if (!row) return Met;
    const auto age = Id(std::uint32_t(queries_.turn) - std::uint32_t(row->founded_turn));
    if (age < delay_) return NotMet;
    return received(*queries_.game, *context, type) ? NotMet : Met;
}

// Linux XP2 RVA 0x2388b00
void PlayerReligionNotReceived::OnCityChangedReligion(const ReligionCity* city, Id, Id) {
    if (owns(city, queries_.player_id(GetContext()))) Invalidate();
}

// Linux XP2 RVA 0x2386c00
State PlayerIsReligionFounder::Test() {
    const auto key = queries_.religion(GetContext());
    const auto* player = Player(GetSubject());
    if (!key || !player || !queries_.game) return NeverMet;
    if (player->IsReligionCreatedBy(key->type, key->founder, *queries_.game)) return AlwaysMet;
    return player->GetReligionInMajorityOfCities(*queries_.game) == key->type &&
           player->GainsFounderBeliefOfMajorityReligion() ? AlwaysMet : NeverMet;
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityFollowsPantheon
// XP2 pending 0x2374c10
c6::requirements::CityFollowsPantheon::~CityFollowsPantheon() {
    /* XP2 assembly
    0x2374c10: push   r15
    0x2374c12: push   r14
    0x2374c14: push   rbx
    0x2374c15: mov    rbx,rdi
    0x2374c18: mov    rax,QWORD PTR [rip+0x17a8101]        # 3b1cd20 <vtable for GameEffects::Requirements::CityFollowsPantheon+0xf28d0>
    0x2374c1f: add    rax,0x10
    0x2374c23: mov    QWORD PTR [rbx],rax
    0x2374c26: lea    r14,[rbx+0x88]
    0x2374c2d: mov    rdi,r14
    0x2374c30: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374c35: mov    rdi,r14
    0x2374c38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374c3d: mov    rdi,rbx
    0x2374c40: pop    rbx
    0x2374c41: pop    r14
    0x2374c43: pop    r15
    0x2374c45: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2374c4a: mov    r15,rax
    0x2374c4d: mov    rdi,r14
    0x2374c50: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374c55: mov    rdi,rbx
    0x2374c58: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2374c5d: mov    rdi,r15
    0x2374c60: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2374c10";
}
// XP2 pending 0x2374c70
c6::requirements::CityFollowsPantheon::~CityFollowsPantheon() {
    /* XP2 assembly
    0x2374c70: push   rbx
    0x2374c71: mov    rbx,rdi
    0x2374c74: call   1f1f630 <GameEffects::Requirements::CityFollowsPantheon::~CityFollowsPantheon()@plt>
    0x2374c79: mov    rdi,rbx
    0x2374c7c: pop    rbx
    0x2374c7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2374c70";
}
// XP2 pending 0x2374b40
const char * c6::requirements::CityFollowsPantheon::GetTypeName() {
    /* XP2 assembly
    0x2374b40: lea    rax,[rip+0xa9f36c]        # 2e13eb3 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2403>
    0x2374b47: ret
    */
    throw "TODO: reconstruct 0x2374b40";
}
// XP2 pending 0x2374b50
void c6::requirements::CityFollowsPantheon::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2374b50: ret
    */
    throw "TODO: reconstruct 0x2374b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityFollowsReligion
// XP2 pending 0x2374e40
c6::requirements::CityFollowsReligion::~CityFollowsReligion() {
    /* XP2 assembly
    0x2374e40: push   r15
    0x2374e42: push   r14
    0x2374e44: push   rbx
    0x2374e45: mov    rbx,rdi
    0x2374e48: mov    rax,QWORD PTR [rip+0x17ab5d1]        # 3b20420 <vtable for GameEffects::Requirements::CityFollowsReligion+0xf5f00>
    0x2374e4f: add    rax,0x10
    0x2374e53: mov    QWORD PTR [rbx],rax
    0x2374e56: lea    r14,[rbx+0x88]
    0x2374e5d: mov    rdi,r14
    0x2374e60: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2374e65: mov    rdi,r14
    0x2374e68: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374e6d: mov    rdi,rbx
    0x2374e70: pop    rbx
    0x2374e71: pop    r14
    0x2374e73: pop    r15
    0x2374e75: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2374e7a: mov    r15,rax
    0x2374e7d: mov    rdi,r14
    0x2374e80: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2374e85: mov    rdi,rbx
    0x2374e88: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2374e8d: mov    rdi,r15
    0x2374e90: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2374e40";
}
// XP2 pending 0x2374ea0
c6::requirements::CityFollowsReligion::~CityFollowsReligion() {
    /* XP2 assembly
    0x2374ea0: push   rbx
    0x2374ea1: mov    rbx,rdi
    0x2374ea4: call   1e36340 <GameEffects::Requirements::CityFollowsReligion::~CityFollowsReligion()@plt>
    0x2374ea9: mov    rdi,rbx
    0x2374eac: pop    rbx
    0x2374ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2374ea0";
}
// XP2 pending 0x2374d70
const char * c6::requirements::CityFollowsReligion::GetTypeName() {
    /* XP2 assembly
    0x2374d70: lea    rax,[rip+0xa9f15e]        # 2e13ed5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2425>
    0x2374d77: ret
    */
    throw "TODO: reconstruct 0x2374d70";
}
// XP2 pending 0x2374d80
void c6::requirements::CityFollowsReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2374d80: ret
    */
    throw "TODO: reconstruct 0x2374d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::FoundedNoReligion
// XP2 pending 0x2379ce0
c6::requirements::FoundedNoReligion::~FoundedNoReligion() {
    /* XP2 assembly
    0x2379ce0: push   r15
    0x2379ce2: push   r14
    0x2379ce4: push   rbx
    0x2379ce5: mov    rbx,rdi
    0x2379ce8: mov    rax,QWORD PTR [rip+0x17905a9]        # 3b0a298 <vtable for GameEffects::Requirements::FoundedNoReligion+0xdeed8>
    0x2379cef: add    rax,0x10
    0x2379cf3: mov    QWORD PTR [rbx],rax
    0x2379cf6: lea    r14,[rbx+0x88]
    0x2379cfd: mov    rdi,r14
    0x2379d00: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2379d05: mov    rdi,r14
    0x2379d08: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379d0d: mov    rdi,rbx
    0x2379d10: pop    rbx
    0x2379d11: pop    r14
    0x2379d13: pop    r15
    0x2379d15: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2379d1a: mov    r15,rax
    0x2379d1d: mov    rdi,r14
    0x2379d20: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379d25: mov    rdi,rbx
    0x2379d28: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2379d2d: mov    rdi,r15
    0x2379d30: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2379ce0";
}
// XP2 pending 0x2379d40
c6::requirements::FoundedNoReligion::~FoundedNoReligion() {
    /* XP2 assembly
    0x2379d40: push   rbx
    0x2379d41: mov    rbx,rdi
    0x2379d44: call   1f47b00 <GameEffects::Requirements::FoundedNoReligion::~FoundedNoReligion()@plt>
    0x2379d49: mov    rdi,rbx
    0x2379d4c: pop    rbx
    0x2379d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2379d40";
}
// XP2 pending 0x2379c10
const char * c6::requirements::FoundedNoReligion::GetTypeName() {
    /* XP2 assembly
    0x2379c10: lea    rax,[rip+0xb2226a]        # 2e9be81 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6751>
    0x2379c17: ret
    */
    throw "TODO: reconstruct 0x2379c10";
}
// XP2 pending 0x2379c20
void c6::requirements::FoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2379c20: ret
    */
    throw "TODO: reconstruct 0x2379c20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFoundedNoReligion
// XP2 pending 0x23bafc0
c6::requirements::PlayerFoundedNoReligion::~PlayerFoundedNoReligion() {
    /* XP2 assembly
    0x23bafc0: push   r15
    0x23bafc2: push   r14
    0x23bafc4: push   rbx
    0x23bafc5: mov    rbx,rdi
    0x23bafc8: mov    rax,QWORD PTR [rip+0x1766c91]        # 3b21c60 <vtable for GameEffects::Requirements::PlayerFoundedNoReligion+0xee7e0>
    0x23bafcf: add    rax,0x10
    0x23bafd3: mov    QWORD PTR [rbx],rax
    0x23bafd6: lea    r14,[rbx+0x88]
    0x23bafdd: mov    rdi,r14
    0x23bafe0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bafe5: mov    rdi,r14
    0x23bafe8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bafed: mov    rdi,rbx
    0x23baff0: pop    rbx
    0x23baff1: pop    r14
    0x23baff3: pop    r15
    0x23baff5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23baffa: mov    r15,rax
    0x23baffd: mov    rdi,r14
    0x23bb000: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bb005: mov    rdi,rbx
    0x23bb008: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bb00d: mov    rdi,r15
    0x23bb010: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bafc0";
}
// XP2 pending 0x23bb020
c6::requirements::PlayerFoundedNoReligion::~PlayerFoundedNoReligion() {
    /* XP2 assembly
    0x23bb020: push   rbx
    0x23bb021: mov    rbx,rdi
    0x23bb024: call   1f10680 <GameEffects::Requirements::PlayerFoundedNoReligion::~PlayerFoundedNoReligion()@plt>
    0x23bb029: mov    rdi,rbx
    0x23bb02c: pop    rbx
    0x23bb02d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bb020";
}
// XP2 pending 0x23baef0
const char * c6::requirements::PlayerFoundedNoReligion::GetTypeName() {
    /* XP2 assembly
    0x23baef0: lea    rax,[rip+0xae51d9]        # 2ea00d0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa9a0>
    0x23baef7: ret
    */
    throw "TODO: reconstruct 0x23baef0";
}
// XP2 pending 0x23baf00
void c6::requirements::PlayerFoundedNoReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23baf00: ret
    */
    throw "TODO: reconstruct 0x23baf00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFoundedOurReligion
// XP2 pending 0x237efe0
c6::requirements::PlayerFoundedOurReligion::~PlayerFoundedOurReligion() {
    /* XP2 assembly
    0x237efe0: push   r15
    0x237efe2: push   r14
    0x237efe4: push   rbx
    0x237efe5: mov    rbx,rdi
    0x237efe8: mov    rax,QWORD PTR [rip+0x1794919]        # 3b13908 <vtable for GameEffects::Requirements::PlayerFoundedOurReligion+0xe76a8>
    0x237efef: add    rax,0x10
    0x237eff3: mov    QWORD PTR [rbx],rax
    0x237eff6: lea    r14,[rbx+0x88]
    0x237effd: mov    rdi,r14
    0x237f000: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237f005: mov    rdi,r14
    0x237f008: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f00d: mov    rdi,rbx
    0x237f010: pop    rbx
    0x237f011: pop    r14
    0x237f013: pop    r15
    0x237f015: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237f01a: mov    r15,rax
    0x237f01d: mov    rdi,r14
    0x237f020: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f025: mov    rdi,rbx
    0x237f028: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237f02d: mov    rdi,r15
    0x237f030: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237efe0";
}
// XP2 pending 0x237f040
c6::requirements::PlayerFoundedOurReligion::~PlayerFoundedOurReligion() {
    /* XP2 assembly
    0x237f040: push   rbx
    0x237f041: mov    rbx,rdi
    0x237f044: call   1ef3820 <GameEffects::Requirements::PlayerFoundedOurReligion::~PlayerFoundedOurReligion()@plt>
    0x237f049: mov    rdi,rbx
    0x237f04c: pop    rbx
    0x237f04d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237f040";
}
// XP2 pending 0x237ef10
const char * c6::requirements::PlayerFoundedOurReligion::GetTypeName() {
    /* XP2 assembly
    0x237ef10: lea    rax,[rip+0xb1d5d3]        # 2e9c4ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6dba>
    0x237ef17: ret
    */
    throw "TODO: reconstruct 0x237ef10";
}
// XP2 pending 0x237ef20
void c6::requirements::PlayerFoundedOurReligion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237ef20: ret
    */
    throw "TODO: reconstruct 0x237ef20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFoundedReligionWithBelief
// XP2 pending 0x237f300
c6::requirements::PlayerFoundedReligionWithBelief::~PlayerFoundedReligionWithBelief() {
    /* XP2 assembly
    0x237f300: push   r15
    0x237f302: push   r14
    0x237f304: push   rbx
    0x237f305: mov    rbx,rdi
    0x237f308: mov    rax,QWORD PTR [rip+0x17873d9]        # 3b066e8 <vtable for GameEffects::Requirements::PlayerFoundedReligionWithBelief+0xda3b8>
    0x237f30f: add    rax,0x10
    0x237f313: mov    QWORD PTR [rbx],rax
    0x237f316: lea    r14,[rbx+0x90]
    0x237f31d: mov    rdi,r14
    0x237f320: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237f325: mov    rdi,r14
    0x237f328: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f32d: mov    rdi,rbx
    0x237f330: pop    rbx
    0x237f331: pop    r14
    0x237f333: pop    r15
    0x237f335: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237f33a: mov    r15,rax
    0x237f33d: mov    rdi,r14
    0x237f340: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237f345: mov    rdi,rbx
    0x237f348: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237f34d: mov    rdi,r15
    0x237f350: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237f300";
}
// XP2 pending 0x237f360
c6::requirements::PlayerFoundedReligionWithBelief::~PlayerFoundedReligionWithBelief() {
    /* XP2 assembly
    0x237f360: push   rbx
    0x237f361: mov    rbx,rdi
    0x237f364: call   1e64770 <GameEffects::Requirements::PlayerFoundedReligionWithBelief::~PlayerFoundedReligionWithBelief()@plt>
    0x237f369: mov    rdi,rbx
    0x237f36c: pop    rbx
    0x237f36d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237f360";
}
// XP2 pending 0x237f1d0
const char * c6::requirements::PlayerFoundedReligionWithBelief::GetTypeName() {
    /* XP2 assembly
    0x237f1d0: lea    rax,[rip+0xb1d33b]        # 2e9c512 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6de2>
    0x237f1d7: ret
    */
    throw "TODO: reconstruct 0x237f1d0";
}
// XP2 pending 0x237f1e0
void c6::requirements::PlayerFoundedReligionWithBelief::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237f1e0: ret
    */
    throw "TODO: reconstruct 0x237f1e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasPantheon
// XP2 pending 0x2384d70
c6::requirements::PlayerHasPantheon::~PlayerHasPantheon() {
    /* XP2 assembly
    0x2384d70: push   r15
    0x2384d72: push   r14
    0x2384d74: push   rbx
    0x2384d75: mov    rbx,rdi
    0x2384d78: mov    rax,QWORD PTR [rip+0x17918e1]        # 3b16660 <vtable for GameEffects::Requirements::PlayerHasPantheon+0xe9700>
    0x2384d7f: add    rax,0x10
    0x2384d83: mov    QWORD PTR [rbx],rax
    0x2384d86: lea    r14,[rbx+0x88]
    0x2384d8d: mov    rdi,r14
    0x2384d90: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2384d95: mov    rdi,r14
    0x2384d98: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2384d9d: mov    rdi,rbx
    0x2384da0: pop    rbx
    0x2384da1: pop    r14
    0x2384da3: pop    r15
    0x2384da5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2384daa: mov    r15,rax
    0x2384dad: mov    rdi,r14
    0x2384db0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2384db5: mov    rdi,rbx
    0x2384db8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2384dbd: mov    rdi,r15
    0x2384dc0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2384d70";
}
// XP2 pending 0x2384dd0
c6::requirements::PlayerHasPantheon::~PlayerHasPantheon() {
    /* XP2 assembly
    0x2384dd0: push   rbx
    0x2384dd1: mov    rbx,rdi
    0x2384dd4: call   1ee9710 <GameEffects::Requirements::PlayerHasPantheon::~PlayerHasPantheon()@plt>
    0x2384dd9: mov    rdi,rbx
    0x2384ddc: pop    rbx
    0x2384ddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2384dd0";
}
// XP2 pending 0x2384c80
const char * c6::requirements::PlayerHasPantheon::GetTypeName() {
    /* XP2 assembly
    0x2384c80: lea    rax,[rip+0xa8f66b]        # 2e142f2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2842>
    0x2384c87: ret
    */
    throw "TODO: reconstruct 0x2384c80";
}
// XP2 pending 0x2384c90
void c6::requirements::PlayerHasPantheon::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2384c90: push   rbx
    0x2384c91: mov    rbx,rdi
    0x2384c94: lea    rsi,[rip+0xb17c79]        # 2e9c914 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x71e4>
    0x2384c9b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x2384ca0: lea    rsi,[rip+0xb17c81]        # 2e9c928 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x71f8>
    0x2384ca7: mov    rdi,rbx
    0x2384caa: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x2384caf: mov    rdi,rbx
    0x2384cb2: call   1f69010 <GameEffects::TypeInfo& GameEffects::TypeInfo::ContextInterface<GameEffects::IBeliefInterface>()@plt>
    0x2384cb7: mov    rdi,rbx
    0x2384cba: pop    rbx
    0x2384cbb: jmp    1efed40 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlayerInterface>()@plt>
    */
    throw "TODO: reconstruct 0x2384c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsReligionFounder
// XP2 pending 0x24352c0
c6::requirements::PlayerIsReligionFounder::~PlayerIsReligionFounder() {
    /* XP2 assembly
    0x24352c0: push   rbx
    0x24352c1: mov    rbx,rdi
    0x24352c4: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x24352c9: mov    rdi,rbx
    0x24352cc: pop    rbx
    0x24352cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24352c0";
}
// XP2 pending 0x2530550
c6::requirements::PlayerIsReligionFounder::PlayerIsReligionFounder() {
    /* XP2 assembly
    0x2530550: push   rbx
    0x2530551: mov    rbx,rdi
    0x2530554: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x2530559: mov    rax,QWORD PTR [rip+0x15ec160]        # 3b1c6c0 <vtable for GameEffects::Requirements::PlayerIsReligionFounder+0xcf798>
    0x2530560: add    rax,0x10
    0x2530564: mov    QWORD PTR [rbx],rax
    0x2530567: pop    rbx
    0x2530568: ret
    */
    throw "TODO: reconstruct 0x2530550";
}
// XP2 pending 0x2386be0
const char * c6::requirements::PlayerIsReligionFounder::GetTypeName() {
    /* XP2 assembly
    0x2386be0: lea    rax,[rip+0xa8d661]        # 2e14248 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2798>
    0x2386be7: ret
    */
    throw "TODO: reconstruct 0x2386be0";
}
// XP2 pending 0x2386bf0
void c6::requirements::PlayerIsReligionFounder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386bf0: ret
    */
    throw "TODO: reconstruct 0x2386bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerMajorityReligionIsOwner
// XP2 pending 0x23874b0
c6::requirements::PlayerMajorityReligionIsOwner::~PlayerMajorityReligionIsOwner() {
    /* XP2 assembly
    0x23874b0: push   r15
    0x23874b2: push   r14
    0x23874b4: push   rbx
    0x23874b5: mov    rbx,rdi
    0x23874b8: mov    rax,QWORD PTR [rip+0x1792d61]        # 3b1a220 <vtable for GameEffects::Requirements::PlayerMajorityReligionIsOwner+0xecaa0>
    0x23874bf: add    rax,0x10
    0x23874c3: mov    QWORD PTR [rbx],rax
    0x23874c6: lea    r14,[rbx+0x88]
    0x23874cd: mov    rdi,r14
    0x23874d0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23874d5: mov    rdi,r14
    0x23874d8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23874dd: mov    rdi,rbx
    0x23874e0: pop    rbx
    0x23874e1: pop    r14
    0x23874e3: pop    r15
    0x23874e5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23874ea: mov    r15,rax
    0x23874ed: mov    rdi,r14
    0x23874f0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23874f5: mov    rdi,rbx
    0x23874f8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23874fd: mov    rdi,r15
    0x2387500: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23874b0";
}
// XP2 pending 0x2387510
c6::requirements::PlayerMajorityReligionIsOwner::~PlayerMajorityReligionIsOwner() {
    /* XP2 assembly
    0x2387510: push   rbx
    0x2387511: mov    rbx,rdi
    0x2387514: call   1ec9ce0 <GameEffects::Requirements::PlayerMajorityReligionIsOwner::~PlayerMajorityReligionIsOwner()@plt>
    0x2387519: mov    rdi,rbx
    0x238751c: pop    rbx
    0x238751d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2387510";
}
// XP2 pending 0x23873e0
const char * c6::requirements::PlayerMajorityReligionIsOwner::GetTypeName() {
    /* XP2 assembly
    0x23873e0: lea    rax,[rip+0xb15770]        # 2e9cb57 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7427>
    0x23873e7: ret
    */
    throw "TODO: reconstruct 0x23873e0";
}
// XP2 pending 0x23873f0
void c6::requirements::PlayerMajorityReligionIsOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23873f0: ret
    */
    throw "TODO: reconstruct 0x23873f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerReligionNotReceived
// XP2 pending 0x2388930
c6::requirements::PlayerReligionNotReceived::~PlayerReligionNotReceived() {
    /* XP2 assembly
    0x2388930: push   r15
    0x2388932: push   r14
    0x2388934: push   rbx
    0x2388935: mov    rbx,rdi
    0x2388938: mov    rax,QWORD PTR [rip+0x17971f9]        # 3b1fb38 <vtable for GameEffects::Requirements::PlayerReligionNotReceived+0xf1fa8>
    0x238893f: add    rax,0x10
    0x2388943: mov    QWORD PTR [rbx],rax
    0x2388946: lea    r14,[rbx+0x90]
    0x238894d: mov    rdi,r14
    0x2388950: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2388955: mov    rdi,r14
    0x2388958: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238895d: mov    rdi,rbx
    0x2388960: pop    rbx
    0x2388961: pop    r14
    0x2388963: pop    r15
    0x2388965: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238896a: mov    r15,rax
    0x238896d: mov    rdi,r14
    0x2388970: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2388975: mov    rdi,rbx
    0x2388978: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238897d: mov    rdi,r15
    0x2388980: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2388930";
}
// XP2 pending 0x2388990
c6::requirements::PlayerReligionNotReceived::~PlayerReligionNotReceived() {
    /* XP2 assembly
    0x2388990: push   rbx
    0x2388991: mov    rbx,rdi
    0x2388994: call   1e70f00 <GameEffects::Requirements::PlayerReligionNotReceived::~PlayerReligionNotReceived()@plt>
    0x2388999: mov    rdi,rbx
    0x238899c: pop    rbx
    0x238899d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2388990";
}
// XP2 pending 0x23887e0
const char * c6::requirements::PlayerReligionNotReceived::GetTypeName() {
    /* XP2 assembly
    0x23887e0: lea    rax,[rip+0xb144d2]        # 2e9ccb9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7589>
    0x23887e7: ret
    */
    throw "TODO: reconstruct 0x23887e0";
}
// XP2 pending 0x23887f0
void c6::requirements::PlayerReligionNotReceived::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23887f0: ret
    */
    throw "TODO: reconstruct 0x23887f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerReligionReceived
// XP2 pending 0x2388c20
c6::requirements::PlayerReligionReceived::~PlayerReligionReceived() {
    /* XP2 assembly
    0x2388c20: push   r15
    0x2388c22: push   r14
    0x2388c24: push   rbx
    0x2388c25: mov    rbx,rdi
    0x2388c28: mov    rax,QWORD PTR [rip+0x1785919]        # 3b0e548 <vtable for GameEffects::Requirements::PlayerReligionReceived+0xe08e8>
    0x2388c2f: add    rax,0x10
    0x2388c33: mov    QWORD PTR [rbx],rax
    0x2388c36: lea    r14,[rbx+0x88]
    0x2388c3d: mov    rdi,r14
    0x2388c40: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2388c45: mov    rdi,r14
    0x2388c48: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2388c4d: mov    rdi,rbx
    0x2388c50: pop    rbx
    0x2388c51: pop    r14
    0x2388c53: pop    r15
    0x2388c55: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2388c5a: mov    r15,rax
    0x2388c5d: mov    rdi,r14
    0x2388c60: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2388c65: mov    rdi,rbx
    0x2388c68: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2388c6d: mov    rdi,r15
    0x2388c70: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2388c20";
}
// XP2 pending 0x2388c80
c6::requirements::PlayerReligionReceived::~PlayerReligionReceived() {
    /* XP2 assembly
    0x2388c80: push   rbx
    0x2388c81: mov    rbx,rdi
    0x2388c84: call   1f0b650 <GameEffects::Requirements::PlayerReligionReceived::~PlayerReligionReceived()@plt>
    0x2388c89: mov    rdi,rbx
    0x2388c8c: pop    rbx
    0x2388c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2388c80";
}
// XP2 pending 0x2388b50
const char * c6::requirements::PlayerReligionReceived::GetTypeName() {
    /* XP2 assembly
    0x2388b50: lea    rax,[rip+0xb14199]        # 2e9ccf0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x75c0>
    0x2388b57: ret
    */
    throw "TODO: reconstruct 0x2388b50";
}
// XP2 pending 0x2388b60
void c6::requirements::PlayerReligionReceived::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2388b60: ret
    */
    throw "TODO: reconstruct 0x2388b60";
}
#endif // XP2 scaffold
