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
// XP2 pending 0x25a6240
c6::requirements::CityConverted::CityConverted() {
    throw "TODO: reconstruct 0x25a6240";
}
// XP2 pending 0x23b00e0
c6::requirements::CityConverted::~CityConverted() {
    throw "TODO: reconstruct 0x23b00e0";
}
// XP2 pending 0x23b0140
c6::requirements::CityConverted::~CityConverted() {
    throw "TODO: reconstruct 0x23b0140";
}
// XP2 pending 0x23b0020
void c6::requirements::CityConverted::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b0020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityLiberated
// XP2 pending 0x25acb20
c6::requirements::CityLiberated::CityLiberated() {
    throw "TODO: reconstruct 0x25acb20";
}
// XP2 pending 0x23b3620
c6::requirements::CityLiberated::~CityLiberated() {
    throw "TODO: reconstruct 0x23b3620";
}
// XP2 pending 0x23b3680
c6::requirements::CityLiberated::~CityLiberated() {
    throw "TODO: reconstruct 0x23b3680";
}
// XP2 pending 0x23b3510
void c6::requirements::CityLiberated::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b3510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityOccupied
// XP2 pending 0x25ad350
c6::requirements::CityOccupied::CityOccupied() {
    throw "TODO: reconstruct 0x25ad350";
}
// XP2 pending 0x23b3b60
c6::requirements::CityOccupied::~CityOccupied() {
    throw "TODO: reconstruct 0x23b3b60";
}
// XP2 pending 0x23b3c50
c6::requirements::CityOccupied::~CityOccupied() {
    throw "TODO: reconstruct 0x23b3c50";
}
// XP2 pending 0x23b3850
void c6::requirements::CityOccupied::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b3850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityOriginalOwner
// XP2 pending 0x2434fe0
c6::requirements::CityOriginalOwner::~CityOriginalOwner() {
    throw "TODO: reconstruct 0x2434fe0";
}
// XP2 pending 0x2505180
c6::requirements::CityOriginalOwner::CityOriginalOwner() {
    throw "TODO: reconstruct 0x2505180";
}
// XP2 pending 0x23778e0
void c6::requirements::CityOriginalOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23778e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityOwnerAllyIsAtWar
// XP2 pending 0x25adbd0
c6::requirements::CityOwnerAllyIsAtWar::CityOwnerAllyIsAtWar() {
    throw "TODO: reconstruct 0x25adbd0";
}
// XP2 pending 0x23b41a0
c6::requirements::CityOwnerAllyIsAtWar::~CityOwnerAllyIsAtWar() {
    throw "TODO: reconstruct 0x23b41a0";
}
// XP2 pending 0x23b4220
c6::requirements::CityOwnerAllyIsAtWar::~CityOwnerAllyIsAtWar() {
    throw "TODO: reconstruct 0x23b4220";
}
// XP2 pending 0x23b3f80
void c6::requirements::CityOwnerAllyIsAtWar::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b3f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityRazed
// XP2 pending 0x25ae3f0
c6::requirements::CityRazed::CityRazed() {
    throw "TODO: reconstruct 0x25ae3f0";
}
// XP2 pending 0x23b43e0
c6::requirements::CityRazed::~CityRazed() {
    throw "TODO: reconstruct 0x23b43e0";
}
// XP2 pending 0x23b4440
c6::requirements::CityRazed::~CityRazed() {
    throw "TODO: reconstruct 0x23b4440";
}
// XP2 pending 0x23b42d0
void c6::requirements::CityRazed::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b42d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::CityTransferTypeMatches
// XP2 pending 0x2435000
c6::requirements::CityTransferTypeMatches::~CityTransferTypeMatches() {
    throw "TODO: reconstruct 0x2435000";
}
// XP2 pending 0x2505970
c6::requirements::CityTransferTypeMatches::CityTransferTypeMatches() {
    throw "TODO: reconstruct 0x2505970";
}
// XP2 pending 0x23779c0
void c6::requirements::CityTransferTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23779c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::FriendlyCityOccupied
// XP2 pending 0x250e3c0
c6::requirements::FriendlyCityOccupied::FriendlyCityOccupied() {
    throw "TODO: reconstruct 0x250e3c0";
}
// XP2 pending 0x2379e90
c6::requirements::FriendlyCityOccupied::~FriendlyCityOccupied() {
    throw "TODO: reconstruct 0x2379e90";
}
// XP2 pending 0x2379ef0
c6::requirements::FriendlyCityOccupied::~FriendlyCityOccupied() {
    throw "TODO: reconstruct 0x2379ef0";
}
// XP2 pending 0x2379dd0
void c6::requirements::FriendlyCityOccupied::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2379dd0";
}
#endif // XP2 scaffold
