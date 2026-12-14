#include "c6/city_event_requirements.hpp"

#include "c6/city_transfer.hpp"
#include "c6/congress.hpp"
#include "c6/diplomacy_messages.hpp"
#include "c6/relations.hpp"
#include "c6/requirement_system.hpp"
#include "c6/treaty_terms.hpp"

namespace c6::requirements {

void CityEventSignals::Forward(city_transfer::Step step, const found_city::Record& city, Int player) {
    using enum city_transfer::Step;
    switch (step) {
    case occupied: players.signals.occupied.Emit(player, &city.key); break;
    case last_occupied: players.signals.last_occupied.Emit(player, &city.key); break;
    case destroying: players.signals.destroyed.Emit(&city.key); break;
    case city_transfer::Step::liberated: this->liberated.Emit(player, &city.key); break;
    case city_transfer::Step::razed: this->razed.Emit(player, &city.key); break;
    default: break;
    }
}

// Linux XP2 RVA 0x2aabe60
void CityEventSignals::SetHasCityConvertedBy(Int owner, Int responsible, bool value,
                                            const WorkerCityID& city) {
    auto& wars = promises.world;
    wars.players.at(owner).converted_by.at(responsible) = value;
    const auto* actor = players.player(responsible);
    const auto* recipient = players.player(owner);
    if (actor && recipient) converted.Emit(*actor, *recipient, city);
    if (value) {
        auto& history = world.relations.player(owner);
        history.AddIncursionData(responsible, 0xef5ea8c1, wars.game.turn);
        history.UpdatePromise(responsible, 0xef5ea8c1, promises);
    }
}

const found_city::Record* CityHistoryRequirement::City() const {
    auto city = events_.city(GetSubject());
    if (!city) city = events_.city(GetContext());
    return city.value_or(nullptr);
}

// Linux XP2 RVA 0x23778d0
std::string_view CityOriginalOwner::GetTypeName() { return "REQUIREMENT_CITY_IS_ORIGINAL_OWNER"; }

// Linux XP2 RVA 0x23779b0
std::string_view CityTransferTypeMatches::GetTypeName() { return "REQUIREMENT_CITY_TRANSFER_TYPE_MATCHES"; }

// Linux XP2 RVA 0x2379dc0
std::string_view FriendlyCityOccupied::GetTypeName() { return "REQUIREMENT_CITY_OCCUPIED_FRIEND"; }

// Linux XP2 RVA 0x23b0010
std::string_view CityConverted::GetTypeName() { return "REQUIREMENT_CITY_CONVERTED"; }

// Linux XP2 RVA 0x23b3500
std::string_view CityLiberated::GetTypeName() { return "REQUIREMENT_CITY_LIBERATED"; }

// Linux XP2 RVA 0x23b3840
std::string_view CityOccupied::GetTypeName() { return "REQUIREMENT_CITY_OCCUPIED"; }

// Linux XP2 RVA 0x23b3f70
std::string_view CityOwnerAllyIsAtWar::GetTypeName() { return "REQUIREMENT_CITY_OWNER_ALLY_AT_WAR"; }

// Linux XP2 RVA 0x23b42c0
std::string_view CityRazed::GetTypeName() { return "REQUIREMENT_CITY_RAZED"; }

bool CityEventSignals::Register(modifiers::RequirementSystem& system, std::uint32_t type,
                                std::string_view name) {
    modifiers::RequirementSystem::Factory factory;
    if (name == CityOriginalOwner::GetTypeName())
        factory.create = [this] { return std::make_shared<CityOriginalOwner>(*this); };
    else if (name == CityTransferTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<CityTransferTypeMatches>(*this); };
    else if (name == FriendlyCityOccupied::GetTypeName())
        factory.create = [this] { return std::make_shared<FriendlyCityOccupied>(*this); };
    else if (name == CityConverted::GetTypeName())
        factory.create = [this] { return std::make_shared<CityConverted>(*this); };
    else if (name == CityLiberated::GetTypeName())
        factory.create = [this] { return std::make_shared<CityLiberated>(*this); };
    else if (name == CityOccupied::GetTypeName())
        factory.create = [this] { return std::make_shared<CityOccupied>(*this); };
    else if (name == CityOwnerAllyIsAtWar::GetTypeName())
        factory.create = [this] { return std::make_shared<CityOwnerAllyIsAtWar>(*this); };
    else if (name == CityRazed::GetTypeName())
        factory.create = [this] { return std::make_shared<CityRazed>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

// Linux XP2 RVA 0x23778f0
bool CityOriginalOwner::OnInitialize(const Parameters&) {
    const auto* city = City();
    SetState(city && city->key.owner != -1 && city->key.owner == city_transfer::GetOriginalOwner(*city)
        ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x2377a20
bool CityTransferTypeMatches::OnInitialize(const Parameters& params) {
    const auto name = events_.transfer_type ? events_.transfer_type(params) : "";
    const auto type = initialization::MakeHash(name.c_str());
    const auto* city = City();
    SetState(city && city->key.owner != -1 && city_transfer::GetLastTransferType(*city) == type
        ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x2379de0
bool FriendlyCityOccupied::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x23ff9f0
        [this](const PlayerView* player) { OnPlayerTurnStart(player); });
    return true;
}

// Linux XP2 RVA 0x2379f10
State FriendlyCityOccupied::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    return context && subject && events_.promises.world.IsOccupyingOriginalFriendCity(
        subject->player.id, context->player.id) ? Met : NotMet;
}

// Linux XP2 RVA 0x2379fa0
void FriendlyCityOccupied::OnPlayerTurnStart(const PlayerView* player) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && player && subject->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23b0030
bool CityConverted::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = events_.converted.Subscribe(
        // Linux XP2 RVA 0x240f330
        [this](View actor, View recipient, const WorkerCityID& city) {
            OnCityConverted(actor, recipient, city);
        });
    return true;
}

// Linux XP2 RVA 0x23b0160
State CityConverted::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    return context && subject && events_.promises.world.players.at(context->player.id)
        .HasCityConvertedBy(subject->player.id) ? Met : NotMet;
}

// Linux XP2 RVA 0x23b01f0
void CityConverted::OnCityConverted(View actor, View recipient, const WorkerCityID& city) {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!subject || subject->player.id != actor.player.id || !context || context->player.id != city.owner ||
        world_.IsAtWarWith(actor.player.id, recipient.player.id)) return;
    for (const auto* emergency : events_.emergencies.GetPlayersEmergencies(context->player.id, -1)) {
        const auto data = emergency->GetData(0);
        if (!data.empty() && data.front() == city.id) return;
    }
    Invalidate();
}

// Linux XP2 RVA 0x23b3520
bool CityLiberated::OnInitialize(const Parameters& params) {
    Disconnect();
    only_owner_ = !events_.only_owners_city || events_.only_owners_city(params);
    handles_[0] = events_.liberated.Subscribe(
        // Linux XP2 RVA 0x2410b20
        [this](Int actor, const WorkerCityID* city) { OnCityLiberated(actor, city); });
    return true;
}

// Linux XP2 RVA 0x23b36a0
State CityLiberated::Test() {
    const auto context = queries_.interface_id(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto* history = world_.relations.sources.at(subject->player.id).occupation;
    if (!history) return NotMet;
    if (only_owner_ && history->GetNumCitiesLiberated(*context) > 0) return AlwaysMet;
    // A zero owner count falls through to the same met-player scan as the unrestricted case.
    const auto& observer = world_.relations.player(*context);
    for (Int id : events_.promises.world.treaties().alive)
        if (observer.HasMet(id, world_.relations) && history->GetNumCitiesLiberated(id) > 0)
            return AlwaysMet;
    return NotMet;
}

// Linux XP2 RVA 0x23b37a0
void CityLiberated::OnCityLiberated(Int actor, const WorkerCityID* city) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && city && queries_.interface_id(GetSubject()) == actor &&
        (!only_owner_ || city->owner == context->player.id)) Invalidate();
}

// Linux XP2 RVA 0x23b3860
bool CityOccupied::OnInitialize(const Parameters& params) {
    Disconnect();
    only_owner_ = !events_.only_owners_city || events_.only_owners_city(params);
    auto& signals = queries_.signals;
    // Linux XP2 RVA 0x2410c00
    auto occupied = [this](Int previous, const WorkerCityID* city) { OnCityOccupied(previous, city); };
    handles_[0] = signals.occupied.Subscribe(occupied);
    handles_[1] = signals.last_occupied.Subscribe(occupied);
    handles_[2] = signals.built.Subscribe(
        // Linux XP2 RVA 0x2410ce0
        [this](const WorkerCityID* city, bool) { OnCityBuilt(city); });
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2410dc0
        [this](const WorkerCityID* city) { OnCityDestroyed(city); });
    handles_[4] = events_.loyalty.Subscribe(
        // Linux XP2 RVA 0x2410ea0
        [this](Int previous, const WorkerCityID* city) { OnCityLoyaltyChanged(previous, city); });
    return true;
}

// Linux XP2 RVA 0x23b3c70
State CityOccupied::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto* history = world_.relations.sources.at(subject->player.id).occupation;
    if (!history) return NotMet;
    for (Int id : events_.promises.world.treaties().alive) {
        if (id == subject->player.id || (only_owner_ && id != context->player.id)) continue;
        if (history->IsOccupyingOriginalCity(id)) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23b3d80
void CityOccupied::OnCityOccupied(Int previous, const WorkerCityID* city) {
    const auto* context = ResolvePlayer(GetContext());
    const auto subject = queries_.interface_id(GetSubject());
    if (context && city && (subject == previous || subject == city->owner) &&
        (!only_owner_ || context->player.id == previous)) Invalidate();
}

// Linux XP2 RVA 0x23b3e20
void CityOccupied::OnCityLoyaltyChanged(Int previous, const WorkerCityID* city) {
    const auto subject = queries_.interface_id(GetSubject());
    if (queries_.interface_id(GetContext()) && city && (subject == previous || subject == city->owner))
        Invalidate();
}

// Linux XP2 RVA 0x23b3ea0
void CityOccupied::OnCityBuilt(const WorkerCityID* city) {
    if (city && queries_.interface_id(GetContext()) == city->owner) Invalidate();
}

// Linux XP2 RVA 0x23b3f00
void CityOccupied::OnCityDestroyed(const WorkerCityID* city) {
    if (city && queries_.interface_id(GetSubject()) == city->owner) Invalidate();
}

// Linux XP2 RVA 0x23b3f90
bool CityOwnerAllyIsAtWar::OnInitialize(const Parameters&) {
    Disconnect();
    const auto pair = events_.alliance ? events_.alliance(GetContext()) : std::nullopt;
    const auto* city = events_.city(GetSubject()).value_or(nullptr);
    if (!pair || !city) return false;
    const auto [first, second] = *pair;
    if (city->key.owner == first) ally_ = second;
    else if (city->key.owner == second) ally_ = first;
    if (ally_ != first && ally_ != second) return false;
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x2410f80
        [this](View a, View b, Int, bool) { OnWar(a, b); });
    handles_[1] = world_.peace.Subscribe(
        // Linux XP2 RVA 0x2411060
        [this](View a, View b) { OnWar(a, b); });
    return true;
}

// Linux XP2 RVA 0x23b4240
State CityOwnerAllyIsAtWar::Test() {
    return world_.IsAtWarWithAnyMajorCiv(ally_) ? Met : NotMet;
}

// Linux XP2 RVA 0x23b4270
void CityOwnerAllyIsAtWar::OnWar(View a, View b) {
    if (a.player.id == ally_ || b.player.id == ally_) Invalidate();
}

// Linux XP2 RVA 0x23b42e0
bool CityRazed::OnInitialize(const Parameters& params) {
    Disconnect();
    only_owner_ = !events_.only_owners_city || events_.only_owners_city(params);
    handles_[0] = events_.razed.Subscribe(
        // Linux XP2 RVA 0x2411140
        [this](Int previous, const WorkerCityID* city) { OnCityRazed(previous, city); });
    return true;
}

// Linux XP2 RVA 0x23b4460
State CityRazed::Test() {
    const auto context = queries_.interface_id(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto* history = world_.relations.sources.at(subject->player.id).occupation;
    return history && history->GetNumCitiesRazed(*context) > 0 ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x23b44d0
void CityRazed::OnCityRazed(Int previous, const WorkerCityID* city) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && city && queries_.interface_id(GetSubject()) == city->owner &&
        (!only_owner_ || context->player.id == previous)) Invalidate();
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityConverted
// XP2 pending 0x23b00e0
c6::requirements::CityConverted::~CityConverted() {
    /* XP2 assembly
    0x23b00e0: push   r15
    0x23b00e2: push   r14
    0x23b00e4: push   rbx
    0x23b00e5: mov    rbx,rdi
    0x23b00e8: mov    rax,QWORD PTR [rip+0x175b829]        # 3b0b918 <vtable for GameEffects::Requirements::CityConverted+0xda038>
    0x23b00ef: add    rax,0x10
    0x23b00f3: mov    QWORD PTR [rbx],rax
    0x23b00f6: lea    r14,[rbx+0x88]
    0x23b00fd: mov    rdi,r14
    0x23b0100: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b0105: mov    rdi,r14
    0x23b0108: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b010d: mov    rdi,rbx
    0x23b0110: pop    rbx
    0x23b0111: pop    r14
    0x23b0113: pop    r15
    0x23b0115: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b011a: mov    r15,rax
    0x23b011d: mov    rdi,r14
    0x23b0120: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b0125: mov    rdi,rbx
    0x23b0128: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b012d: mov    rdi,r15
    0x23b0130: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b00e0";
}
// XP2 pending 0x23b0140
c6::requirements::CityConverted::~CityConverted() {
    /* XP2 assembly
    0x23b0140: push   rbx
    0x23b0141: mov    rbx,rdi
    0x23b0144: call   1ec90d0 <GameEffects::Requirements::CityConverted::~CityConverted()@plt>
    0x23b0149: mov    rdi,rbx
    0x23b014c: pop    rbx
    0x23b014d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b0140";
}
// XP2 pending 0x23b0020
void c6::requirements::CityConverted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b0020: ret
    */
    throw "TODO: reconstruct 0x23b0020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityLiberated
// XP2 pending 0x23b3620
c6::requirements::CityLiberated::~CityLiberated() {
    /* XP2 assembly
    0x23b3620: push   r15
    0x23b3622: push   r14
    0x23b3624: push   rbx
    0x23b3625: mov    rbx,rdi
    0x23b3628: mov    rax,QWORD PTR [rip+0x1764b99]        # 3b181c8 <vtable for GameEffects::Requirements::CityLiberated+0xe5f28>
    0x23b362f: add    rax,0x10
    0x23b3633: mov    QWORD PTR [rbx],rax
    0x23b3636: lea    r14,[rbx+0x88]
    0x23b363d: mov    rdi,r14
    0x23b3640: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b3645: mov    rdi,r14
    0x23b3648: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b364d: mov    rdi,rbx
    0x23b3650: pop    rbx
    0x23b3651: pop    r14
    0x23b3653: pop    r15
    0x23b3655: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b365a: mov    r15,rax
    0x23b365d: mov    rdi,r14
    0x23b3660: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3665: mov    rdi,rbx
    0x23b3668: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b366d: mov    rdi,r15
    0x23b3670: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b3620";
}
// XP2 pending 0x23b3680
c6::requirements::CityLiberated::~CityLiberated() {
    /* XP2 assembly
    0x23b3680: push   rbx
    0x23b3681: mov    rbx,rdi
    0x23b3684: call   1e80be0 <GameEffects::Requirements::CityLiberated::~CityLiberated()@plt>
    0x23b3689: mov    rdi,rbx
    0x23b368c: pop    rbx
    0x23b368d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b3680";
}
// XP2 pending 0x23b3510
void c6::requirements::CityLiberated::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b3510: ret
    */
    throw "TODO: reconstruct 0x23b3510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityOccupied
// XP2 pending 0x23b3b60
c6::requirements::CityOccupied::~CityOccupied() {
    /* XP2 assembly
    0x23b3b60: push   rbp
    0x23b3b61: push   r15
    0x23b3b63: push   r14
    0x23b3b65: push   r13
    0x23b3b67: push   r12
    0x23b3b69: push   rbx
    0x23b3b6a: push   rax
    0x23b3b6b: mov    rbx,rdi
    0x23b3b6e: mov    rax,QWORD PTR [rip+0x1758adb]        # 3b0c650 <vtable for GameEffects::Requirements::CityOccupied+0xda2e0>
    0x23b3b75: add    rax,0x10
    0x23b3b79: mov    QWORD PTR [rbx],rax
    0x23b3b7c: lea    r14,[rbx+0x88]
    0x23b3b83: mov    rdi,r14
    0x23b3b86: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b3b8b: lea    r15,[rbx+0x98]
    0x23b3b92: mov    rdi,r15
    0x23b3b95: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b3b9a: lea    r12,[rbx+0xa8]
    0x23b3ba1: mov    rdi,r12
    0x23b3ba4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b3ba9: lea    r13,[rbx+0xb8]
    0x23b3bb0: mov    rdi,r13
    0x23b3bb3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b3bb8: lea    rbp,[rbx+0xc8]
    0x23b3bbf: mov    rdi,rbp
    0x23b3bc2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b3bc7: mov    rdi,rbp
    0x23b3bca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3bcf: mov    rdi,r13
    0x23b3bd2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3bd7: mov    rdi,r12
    0x23b3bda: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3bdf: mov    rdi,r15
    0x23b3be2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3be7: mov    rdi,r14
    0x23b3bea: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3bef: mov    rdi,rbx
    0x23b3bf2: add    rsp,0x8
    0x23b3bf6: pop    rbx
    0x23b3bf7: pop    r12
    0x23b3bf9: pop    r13
    0x23b3bfb: pop    r14
    0x23b3bfd: pop    r15
    0x23b3bff: pop    rbp
    0x23b3c00: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b3c05: mov    rbp,rax
    0x23b3c08: lea    rdi,[rbx+0xc8]
    0x23b3c0f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3c14: lea    rdi,[rbx+0xb8]
    0x23b3c1b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3c20: lea    rdi,[rbx+0xa8]
    0x23b3c27: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3c2c: lea    rdi,[rbx+0x98]
    0x23b3c33: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3c38: mov    rdi,r14
    0x23b3c3b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b3c40: mov    rdi,rbx
    0x23b3c43: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b3c48: mov    rdi,rbp
    0x23b3c4b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b3b60";
}
// XP2 pending 0x23b3c50
c6::requirements::CityOccupied::~CityOccupied() {
    /* XP2 assembly
    0x23b3c50: push   rbx
    0x23b3c51: mov    rbx,rdi
    0x23b3c54: call   1e94c40 <GameEffects::Requirements::CityOccupied::~CityOccupied()@plt>
    0x23b3c59: mov    rdi,rbx
    0x23b3c5c: pop    rbx
    0x23b3c5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b3c50";
}
// XP2 pending 0x23b3850
void c6::requirements::CityOccupied::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b3850: ret
    */
    throw "TODO: reconstruct 0x23b3850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityOriginalOwner
// XP2 pending 0x2434fe0
c6::requirements::CityOriginalOwner::~CityOriginalOwner() {
    /* XP2 assembly
    0x2434fe0: push   rbx
    0x2434fe1: mov    rbx,rdi
    0x2434fe4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2434fe9: mov    rdi,rbx
    0x2434fec: pop    rbx
    0x2434fed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434fe0";
}
// XP2 pending 0x2505180
c6::requirements::CityOriginalOwner::CityOriginalOwner() {
    /* XP2 assembly
    0x2505180: push   rbx
    0x2505181: mov    rbx,rdi
    0x2505184: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2505189: mov    rax,QWORD PTR [rip+0x1610e00]        # 3b15f90 <vtable for GameEffects::Requirements::CityOriginalOwner+0xcadf8>
    0x2505190: add    rax,0x10
    0x2505194: mov    QWORD PTR [rbx],rax
    0x2505197: pop    rbx
    0x2505198: ret
    */
    throw "TODO: reconstruct 0x2505180";
}
// XP2 pending 0x23778e0
void c6::requirements::CityOriginalOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23778e0: ret
    */
    throw "TODO: reconstruct 0x23778e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityOwnerAllyIsAtWar
// XP2 pending 0x23b41a0
c6::requirements::CityOwnerAllyIsAtWar::~CityOwnerAllyIsAtWar() {
    /* XP2 assembly
    0x23b41a0: push   r15
    0x23b41a2: push   r14
    0x23b41a4: push   rbx
    0x23b41a5: mov    r15,rdi
    0x23b41a8: mov    rax,QWORD PTR [rip+0x176dd21]        # 3b21ed0 <vtable for GameEffects::Requirements::CityOwnerAllyIsAtWar+0xefa90>
    0x23b41af: add    rax,0x10
    0x23b41b3: mov    QWORD PTR [r15],rax
    0x23b41b6: lea    r14,[r15+0x88]
    0x23b41bd: mov    rdi,r14
    0x23b41c0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b41c5: lea    rbx,[r15+0x98]
    0x23b41cc: mov    rdi,rbx
    0x23b41cf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b41d4: mov    rdi,rbx
    0x23b41d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b41dc: mov    rdi,r14
    0x23b41df: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b41e4: mov    rdi,r15
    0x23b41e7: pop    rbx
    0x23b41e8: pop    r14
    0x23b41ea: pop    r15
    0x23b41ec: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b41f1: mov    rbx,rax
    0x23b41f4: lea    rdi,[r15+0x98]
    0x23b41fb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b4200: mov    rdi,r14
    0x23b4203: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b4208: mov    rdi,r15
    0x23b420b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b4210: mov    rdi,rbx
    0x23b4213: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b41a0";
}
// XP2 pending 0x23b4220
c6::requirements::CityOwnerAllyIsAtWar::~CityOwnerAllyIsAtWar() {
    /* XP2 assembly
    0x23b4220: push   rbx
    0x23b4221: mov    rbx,rdi
    0x23b4224: call   1ee7990 <GameEffects::Requirements::CityOwnerAllyIsAtWar::~CityOwnerAllyIsAtWar()@plt>
    0x23b4229: mov    rdi,rbx
    0x23b422c: pop    rbx
    0x23b422d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b4220";
}
// XP2 pending 0x23b3f80
void c6::requirements::CityOwnerAllyIsAtWar::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b3f80: ret
    */
    throw "TODO: reconstruct 0x23b3f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityRazed
// XP2 pending 0x23b43e0
c6::requirements::CityRazed::~CityRazed() {
    /* XP2 assembly
    0x23b43e0: push   r15
    0x23b43e2: push   r14
    0x23b43e4: push   rbx
    0x23b43e5: mov    rbx,rdi
    0x23b43e8: mov    rax,QWORD PTR [rip+0x175b619]        # 3b0fa08 <vtable for GameEffects::Requirements::CityRazed+0xdd4f8>
    0x23b43ef: add    rax,0x10
    0x23b43f3: mov    QWORD PTR [rbx],rax
    0x23b43f6: lea    r14,[rbx+0x88]
    0x23b43fd: mov    rdi,r14
    0x23b4400: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b4405: mov    rdi,r14
    0x23b4408: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b440d: mov    rdi,rbx
    0x23b4410: pop    rbx
    0x23b4411: pop    r14
    0x23b4413: pop    r15
    0x23b4415: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b441a: mov    r15,rax
    0x23b441d: mov    rdi,r14
    0x23b4420: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b4425: mov    rdi,rbx
    0x23b4428: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b442d: mov    rdi,r15
    0x23b4430: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b43e0";
}
// XP2 pending 0x23b4440
c6::requirements::CityRazed::~CityRazed() {
    /* XP2 assembly
    0x23b4440: push   rbx
    0x23b4441: mov    rbx,rdi
    0x23b4444: call   1f08030 <GameEffects::Requirements::CityRazed::~CityRazed()@plt>
    0x23b4449: mov    rdi,rbx
    0x23b444c: pop    rbx
    0x23b444d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b4440";
}
// XP2 pending 0x23b42d0
void c6::requirements::CityRazed::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b42d0: ret
    */
    throw "TODO: reconstruct 0x23b42d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityTransferTypeMatches
// XP2 pending 0x2435000
c6::requirements::CityTransferTypeMatches::~CityTransferTypeMatches() {
    /* XP2 assembly
    0x2435000: push   rbx
    0x2435001: mov    rbx,rdi
    0x2435004: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435009: mov    rdi,rbx
    0x243500c: pop    rbx
    0x243500d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435000";
}
// XP2 pending 0x2505970
c6::requirements::CityTransferTypeMatches::CityTransferTypeMatches() {
    /* XP2 assembly
    0x2505970: push   rbx
    0x2505971: mov    rbx,rdi
    0x2505974: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2505979: mov    rax,QWORD PTR [rip+0x1608430]        # 3b0ddb0 <vtable for GameEffects::Requirements::CityTransferTypeMatches+0xc2b38>
    0x2505980: add    rax,0x10
    0x2505984: mov    QWORD PTR [rbx],rax
    0x2505987: pop    rbx
    0x2505988: ret
    */
    throw "TODO: reconstruct 0x2505970";
}
// XP2 pending 0x23779c0
void c6::requirements::CityTransferTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23779c0: push   rbx
    0x23779c1: mov    rbx,rdi
    0x23779c4: lea    rsi,[rip+0xb242bc]        # 2e9bc87 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6557>
    0x23779cb: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x23779d0: mov    rdi,rbx
    0x23779d3: call   1e761a0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::ICityInterface>()@plt>
    0x23779d8: lea    rsi,[rip+0xb242c0]        # 2e9bc9f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x656f>
    0x23779df: mov    rdi,rbx
    0x23779e2: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23779e7: lea    rsi,[rip+0xbab4cb]        # 2f22eb9 <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xa9>
    0x23779ee: mov    rdi,rbx
    0x23779f1: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23779f6: lea    rsi,[rip+0xb242d6]        # 2e9bcd3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x65a3>
    0x23779fd: mov    rdi,rax
    0x2377a00: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x2377a05: lea    rsi,[rip+0xc08051]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x2377a0c: mov    rdi,rax
    0x2377a0f: pop    rbx
    0x2377a10: jmp    1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23779c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::FriendlyCityOccupied
// XP2 pending 0x2379e90
c6::requirements::FriendlyCityOccupied::~FriendlyCityOccupied() {
    /* XP2 assembly
    0x2379e90: push   r15
    0x2379e92: push   r14
    0x2379e94: push   rbx
    0x2379e95: mov    rbx,rdi
    0x2379e98: mov    rax,QWORD PTR [rip+0x17a5b81]        # 3b1fa20 <vtable for GameEffects::Requirements::FriendlyCityOccupied+0xf4590>
    0x2379e9f: add    rax,0x10
    0x2379ea3: mov    QWORD PTR [rbx],rax
    0x2379ea6: lea    r14,[rbx+0x88]
    0x2379ead: mov    rdi,r14
    0x2379eb0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2379eb5: mov    rdi,r14
    0x2379eb8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379ebd: mov    rdi,rbx
    0x2379ec0: pop    rbx
    0x2379ec1: pop    r14
    0x2379ec3: pop    r15
    0x2379ec5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2379eca: mov    r15,rax
    0x2379ecd: mov    rdi,r14
    0x2379ed0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379ed5: mov    rdi,rbx
    0x2379ed8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2379edd: mov    rdi,r15
    0x2379ee0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2379e90";
}
// XP2 pending 0x2379ef0
c6::requirements::FriendlyCityOccupied::~FriendlyCityOccupied() {
    /* XP2 assembly
    0x2379ef0: push   rbx
    0x2379ef1: mov    rbx,rdi
    0x2379ef4: call   1e59de0 <GameEffects::Requirements::FriendlyCityOccupied::~FriendlyCityOccupied()@plt>
    0x2379ef9: mov    rdi,rbx
    0x2379efc: pop    rbx
    0x2379efd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2379ef0";
}
// XP2 pending 0x2379dd0
void c6::requirements::FriendlyCityOccupied::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2379dd0: ret
    */
    throw "TODO: reconstruct 0x2379dd0";
}
#endif // XP2 scaffold
