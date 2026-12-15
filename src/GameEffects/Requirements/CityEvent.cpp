#include "GameEffects/Requirements/CityEvent.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

namespace Simulation::Requirements {

CityHistoryRequirement::CityHistoryRequirement(CityEventSignals& events) : events_(events) {}

CityEventRequirement::CityEventRequirement(CityEventSignals& events)
    : RelationRequirement(events.players, events.world), events_(events) {}

void CityEventSignals::Forward(CityTransfer::Step step, const GameCore::City::Instance& city, Int player) {
    using enum Simulation::CityTransfer::Step;
    switch (step) {
    case occupied: players.signals.occupied.Emit(player, &city.key); break;
    case last_occupied: players.signals.last_occupied.Emit(player, &city.key); break;
    case destroying: players.signals.destroyed.Emit(&city.key); break;
    case CityTransfer::Step::liberated: this->liberated.Emit(player, &city.key); break;
    case CityTransfer::Step::razed: this->razed.Emit(player, &city.key); break;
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

const GameCore::City::Instance* CityHistoryRequirement::City() const {
    auto city = events_.city(GetSubject());
    if (!city) city = events_.city(GetContext());
    return city.value_or(nullptr);
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x250e3c0
FriendlyCityOccupied::FriendlyCityOccupied(Simulation::Requirements::CityEventSignals& events)
    : Simulation::Requirements::CityEventRequirement(events) {}

// Linux XP2 RVA 0x25a6240
CityConverted::CityConverted(Simulation::Requirements::CityEventSignals& events)
    : Simulation::Requirements::CityEventRequirement(events) {}

// Linux XP2 RVA 0x25acb20
CityLiberated::CityLiberated(Simulation::Requirements::CityEventSignals& events)
    : Simulation::Requirements::CityEventRequirement(events) {}

// Linux XP2 RVA 0x25ad350
CityOccupied::CityOccupied(Simulation::Requirements::CityEventSignals& events)
    : Simulation::Requirements::CityEventRequirement(events) {}

// Linux XP2 RVA 0x25adbd0
CityOwnerAllyIsAtWar::CityOwnerAllyIsAtWar(Simulation::Requirements::CityEventSignals& events)
    : Simulation::Requirements::CityEventRequirement(events) {}

// Linux XP2 RVA 0x25ae3f0
CityRazed::CityRazed(Simulation::Requirements::CityEventSignals& events)
    : Simulation::Requirements::CityEventRequirement(events) {}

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

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

bool CityEventSignals::Register(GameEffects::RequirementSystem& system, std::uint32_t type,
                                std::string_view name) {
    GameEffects::RequirementSystem::Factory factory;
    if (name == GameEffects::Requirements::CityOriginalOwner::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::CityOriginalOwner>(*this); };
    else if (name == GameEffects::Requirements::CityTransferTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::CityTransferTypeMatches>(*this); };
    else if (name == GameEffects::Requirements::FriendlyCityOccupied::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::FriendlyCityOccupied>(*this); };
    else if (name == GameEffects::Requirements::CityConverted::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::CityConverted>(*this); };
    else if (name == GameEffects::Requirements::CityLiberated::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::CityLiberated>(*this); };
    else if (name == GameEffects::Requirements::CityOccupied::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::CityOccupied>(*this); };
    else if (name == GameEffects::Requirements::CityOwnerAllyIsAtWar::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::CityOwnerAllyIsAtWar>(*this); };
    else if (name == GameEffects::Requirements::CityRazed::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::CityRazed>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23778f0
bool CityOriginalOwner::OnInitialize(const Simulation::Requirements::Parameters&) {
    const auto* city = City();
    SetState(city && city->key.owner != -1 && city->key.owner == Simulation::CityTransfer::GetOriginalOwner(*city)
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x2377a20
bool CityTransferTypeMatches::OnInitialize(const Simulation::Requirements::Parameters& params) {
    const auto name = events_.transfer_type ? events_.transfer_type(params) : "";
    const auto type = GameCore::Utilities::MakeHash(name.c_str());
    const auto* city = City();
    SetState(city && city->key.owner != -1 && Simulation::CityTransfer::GetLastTransferType(*city) == type
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x2379de0
bool FriendlyCityOccupied::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x23ff9f0
        [this](const Simulation::Requirements::PlayerView* player) { OnPlayerTurnStart(player); });
    return true;
}

// Linux XP2 RVA 0x2379f10
GameEffects::RequirementState FriendlyCityOccupied::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    return context && subject && events_.promises.world.IsOccupyingOriginalFriendCity(
        subject->player.id, context->player.id) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2379fa0
void FriendlyCityOccupied::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && player && subject->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23b0030
bool CityConverted::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = events_.converted.Subscribe(
        // Linux XP2 RVA 0x240f330
        [this](View actor, View recipient, const Simulation::WorkerCityID& city) {
            OnCityConverted(actor, recipient, city);
        });
    return true;
}

// Linux XP2 RVA 0x23b0160
GameEffects::RequirementState CityConverted::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    return context && subject && events_.promises.world.players.at(context->player.id)
        .HasCityConvertedBy(subject->player.id) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b01f0
void CityConverted::OnCityConverted(View actor, View recipient, const Simulation::WorkerCityID& city) {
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
bool CityLiberated::OnInitialize(const Simulation::Requirements::Parameters& params) {
    Disconnect();
    only_owner_ = !events_.only_owners_city || events_.only_owners_city(params);
    handles_[0] = events_.liberated.Subscribe(
        // Linux XP2 RVA 0x2410b20
        [this](Int actor, const Simulation::WorkerCityID* city) { OnCityLiberated(actor, city); });
    return true;
}

// Linux XP2 RVA 0x23b36a0
GameEffects::RequirementState CityLiberated::Test() {
    const auto context = queries_.interface_id(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto* history = world_.relations.sources.at(subject->player.id).occupation;
    if (!history) return GameEffects::RequirementState::NotMet;
    if (only_owner_ && history->GetNumCitiesLiberated(*context) > 0) return GameEffects::RequirementState::AlwaysMet;
    // A zero owner count falls through to the same met-player scan as the unrestricted case.
    const auto& observer = world_.relations.player(*context);
    for (Int id : events_.promises.world.treaties().alive)
        if (observer.HasMet(id, world_.relations) && history->GetNumCitiesLiberated(id) > 0)
            return GameEffects::RequirementState::AlwaysMet;
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b37a0
void CityLiberated::OnCityLiberated(Int actor, const Simulation::WorkerCityID* city) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && city && queries_.interface_id(GetSubject()) == actor &&
        (!only_owner_ || city->owner == context->player.id)) Invalidate();
}

// Linux XP2 RVA 0x23b3860
bool CityOccupied::OnInitialize(const Simulation::Requirements::Parameters& params) {
    Disconnect();
    only_owner_ = !events_.only_owners_city || events_.only_owners_city(params);
    auto& signals = queries_.signals;
    // Linux XP2 RVA 0x2410c00
    auto occupied = [this](Int previous, const Simulation::WorkerCityID* city) { OnCityOccupied(previous, city); };
    handles_[0] = signals.occupied.Subscribe(occupied);
    handles_[1] = signals.last_occupied.Subscribe(occupied);
    handles_[2] = signals.built.Subscribe(
        // Linux XP2 RVA 0x2410ce0
        [this](const Simulation::WorkerCityID* city, bool) { OnCityBuilt(city); });
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2410dc0
        [this](const Simulation::WorkerCityID* city) { OnCityDestroyed(city); });
    handles_[4] = events_.loyalty.Subscribe(
        // Linux XP2 RVA 0x2410ea0
        [this](Int previous, const Simulation::WorkerCityID* city) { OnCityLoyaltyChanged(previous, city); });
    return true;
}

// Linux XP2 RVA 0x23b3c70
GameEffects::RequirementState CityOccupied::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto* history = world_.relations.sources.at(subject->player.id).occupation;
    if (!history) return GameEffects::RequirementState::NotMet;
    for (Int id : events_.promises.world.treaties().alive) {
        if (id == subject->player.id || (only_owner_ && id != context->player.id)) continue;
        if (history->IsOccupyingOriginalCity(id)) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b3d80
void CityOccupied::OnCityOccupied(Int previous, const Simulation::WorkerCityID* city) {
    const auto* context = ResolvePlayer(GetContext());
    const auto subject = queries_.interface_id(GetSubject());
    if (context && city && (subject == previous || subject == city->owner) &&
        (!only_owner_ || context->player.id == previous)) Invalidate();
}

// Linux XP2 RVA 0x23b3e20
void CityOccupied::OnCityLoyaltyChanged(Int previous, const Simulation::WorkerCityID* city) {
    const auto subject = queries_.interface_id(GetSubject());
    if (queries_.interface_id(GetContext()) && city && (subject == previous || subject == city->owner))
        Invalidate();
}

// Linux XP2 RVA 0x23b3ea0
void CityOccupied::OnCityBuilt(const Simulation::WorkerCityID* city) {
    if (city && queries_.interface_id(GetContext()) == city->owner) Invalidate();
}

// Linux XP2 RVA 0x23b3f00
void CityOccupied::OnCityDestroyed(const Simulation::WorkerCityID* city) {
    if (city && queries_.interface_id(GetSubject()) == city->owner) Invalidate();
}

// Linux XP2 RVA 0x23b3f90
bool CityOwnerAllyIsAtWar::OnInitialize(const Simulation::Requirements::Parameters&) {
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
GameEffects::RequirementState CityOwnerAllyIsAtWar::Test() {
    return world_.IsAtWarWithAnyMajorCiv(ally_) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b4270
void CityOwnerAllyIsAtWar::OnWar(View a, View b) {
    if (a.player.id == ally_ || b.player.id == ally_) Invalidate();
}

// Linux XP2 RVA 0x23b42e0
bool CityRazed::OnInitialize(const Simulation::Requirements::Parameters& params) {
    Disconnect();
    only_owner_ = !events_.only_owners_city || events_.only_owners_city(params);
    handles_[0] = events_.razed.Subscribe(
        // Linux XP2 RVA 0x2411140
        [this](Int previous, const Simulation::WorkerCityID* city) { OnCityRazed(previous, city); });
    return true;
}

// Linux XP2 RVA 0x23b4460
GameEffects::RequirementState CityRazed::Test() {
    const auto context = queries_.interface_id(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto* history = world_.relations.sources.at(subject->player.id).occupation;
    return history && history->GetNumCitiesRazed(*context) > 0 ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b44d0
void CityRazed::OnCityRazed(Int previous, const Simulation::WorkerCityID* city) {
    const auto* context = ResolvePlayer(GetContext());
    if (context && city && queries_.interface_id(GetSubject()) == city->owner &&
        (!only_owner_ || context->player.id == previous)) Invalidate();
}

// Linux XP2 RVA 0x23b0020
void CityConverted::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b3510
void CityLiberated::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b3850
void CityOccupied::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23778e0
void CityOriginalOwner::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2505180
void CityOriginalOwner::Construct() {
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
    ::xp2::unimplemented(0x2505180);
}

// Linux XP2 RVA 0x23b3f80
void CityOwnerAllyIsAtWar::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b42d0
void CityRazed::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23779c0
void CityTransferTypeMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("CityTransferTypeMatches");
    info.SubjectInterface<GameEffects::ICityInterface>();
    info.Description("Requirement for filtering city acquisitions by type");
    info.Argument("TransferType")
        .Description("BY_COMBAT, BY_GIFT, BY_LIBERATION, BY_CULTURAL_IDENTITY, BY_SETTLER")
        .ArgumentType("text");
}

// XP2 pending 0x2505970
void CityTransferTypeMatches::Construct() {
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
    ::xp2::unimplemented(0x2505970);
}

// Linux XP2 RVA 0x2379dd0
void FriendlyCityOccupied::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
