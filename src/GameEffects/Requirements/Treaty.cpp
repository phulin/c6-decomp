#include "GameEffects/Requirements/Treaty.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/RequirementSystem.hpp"

#include <bit>

namespace Simulation::Requirements {

TreatyRequirement::TreatyRequirement(TreatySignals& events)
    : RelationRequirement(events.players, events.world), events_(events) {}

bool TreatyRequirement::Matches(const Object& object, const PlayerView* candidate) const {
    const auto* view = ResolvePlayer(object);
    return view && candidate && view->player.id == candidate->player.id;
}

bool TreatyRequirement::Ordered(View context, View subject) const {
    return Matches(GetContext(), &context) && Matches(GetSubject(), &subject);
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x24fc750
Ally::Ally(Simulation::Requirements::TreatySignals& events) : Simulation::Requirements::TreatyRequirement(events) {}

// Linux XP2 RVA 0x25092d0
DeclaredFriend::DeclaredFriend(Simulation::Requirements::TreatySignals& events)
    : Simulation::Requirements::TreatyRequirement(events) {}

// Linux XP2 RVA 0x2509b00
DefensivePact::DefensivePact(Simulation::Requirements::TreatySignals& events)
    : Simulation::Requirements::TreatyRequirement(events) {}

// Linux XP2 RVA 0x250a330
Delegation::Delegation(Simulation::Requirements::TreatySignals& events)
    : Simulation::Requirements::TreatyRequirement(events) {}

// Linux XP2 RVA 0x250ab50
DemandReceived::DemandReceived(Simulation::Requirements::TreatySignals& events)
    : Simulation::Requirements::TreatyRequirement(events) {}

// Linux XP2 RVA 0x250b370
Denounced::Denounced(Simulation::Requirements::TreatySignals& events)
    : Simulation::Requirements::TreatyRequirement(events) {}

// Linux XP2 RVA 0x250bb90
DenouncedFriend::DenouncedFriend(Simulation::Requirements::TreatySignals& events)
    : Simulation::Requirements::TreatyRequirement(events) {}

// Linux XP2 RVA 0x250d3a0
EspionageIntrusionDetected::EspionageIntrusionDetected(Simulation::Requirements::TreatySignals& events)
    : Simulation::Requirements::TreatyRequirement(events) {}

// Linux XP2 RVA 0x25115d0
HadFriendlyMeeting::HadFriendlyMeeting(Simulation::Requirements::TreatySignals& events)
    : Simulation::Requirements::TreatyRequirement(events) {}

// Linux XP2 RVA 0x25125d0
OpenBorders::OpenBorders(Simulation::Requirements::TreatySignals& events)
    : Simulation::Requirements::TreatyRequirement(events) {}

// Linux XP2 RVA 0x254f6d0
ResidentEmbassy::ResidentEmbassy(Simulation::Requirements::TreatySignals& events)
    : Simulation::Requirements::TreatyRequirement(events) {}

// Linux XP2 RVA 0x2373f90
std::string_view Ally::GetTypeName() { return "REQUIREMENT_ALLY"; }

// Linux XP2 RVA 0x2373fb0
bool Ally::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x23fd300
        [this](const Simulation::Requirements::PlayerView* player) { OnPlayerTurnStart(player); });
    return true;
}

// Linux XP2 RVA 0x2374060
GameEffects::RequirementState Ally::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.relations;
    return game.player(subject->player.id).HasAllied(context->player.id, game) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23740f0
void Ally::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player) {
    if (Matches(GetSubject(), player)) Invalidate();
}

// Linux XP2 RVA 0x23783c0
std::string_view DeclaredFriend::GetTypeName() { return "REQUIREMENT_DECLARED_FRIEND"; }

// Linux XP2 RVA 0x23783e0
bool DeclaredFriend::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x23feed0
        [this](const Simulation::Requirements::PlayerView* player) { OnPlayerTurnStart(player); });
    handles_[1] = events_.friendship.Subscribe(
        // Linux XP2 RVA 0x23fefb0
        [this](View first, View second) { OnDeclareFriendship(first, second); });
    return true;
}

// Linux XP2 RVA 0x23785c0
GameEffects::RequirementState DeclaredFriend::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.relations;
    return game.player(subject->player.id).HasDeclaredFriendship(context->player.id, game) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2378650
void DeclaredFriend::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player) {
    if (Matches(GetSubject(), player)) Invalidate();
}

// Linux XP2 RVA 0x23786a0
void DeclaredFriend::OnDeclareFriendship(View first, View second) {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (context && subject && &context->player != &subject->player && BothInPair(first, second)) Invalidate();
}

// Linux XP2 RVA 0x2378730
std::string_view DefensivePact::GetTypeName() { return "REQUIREMENT_DEFENSIVE_PACT"; }

// Linux XP2 RVA 0x2378750
bool DefensivePact::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    // Linux XP2 RVA 0x23ff090
    auto changed = [this](View first, View second) { OnDefensivePactEstablished(first, second); };
    handles_[0] = events_.pact.Subscribe(changed);
    handles_[1] = events_.pact_ended.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2378900
GameEffects::RequirementState DefensivePact::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.relations;
    return game.player(subject->player.id).HasDefensivePact(context->player.id, game) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2378990
void DefensivePact::OnDefensivePactEstablished(View first, View second) {
    if (Ordered(first, second)) Invalidate();
}

// Linux XP2 RVA 0x2378a30
std::string_view Delegation::GetTypeName() { return "REQUIREMENT_DELEGATION"; }

// Linux XP2 RVA 0x2378a50
bool Delegation::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = events_.delegation.Subscribe(
        // Linux XP2 RVA 0x23ff190
        [this](View first, View second) { OnDelegationEstablished(first, second); });
    handles_[1] = events_.delegation_ended.Subscribe(
        // Linux XP2 RVA 0x23ff290
        [this](View first, View second) { OnDelegationEstablished(first, second); });
    return true;
}

// Linux XP2 RVA 0x2378c20
GameEffects::RequirementState Delegation::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.relations;
    return game.player(subject->player.id).HasDelegationAt(context->player.id) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2378cb0
void Delegation::OnDelegationEstablished(View first, View second) {
    if (Ordered(second, first)) Invalidate();
}

// Linux XP2 RVA 0x2378d50
std::string_view DemandReceived::GetTypeName() { return "REQUIREMENT_DEMAND_RECEIVED"; }

// Linux XP2 RVA 0x2378d70
bool DemandReceived::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = events_.demand.Subscribe(
        // Linux XP2 RVA 0x23ff390
        [this](View first, View second) { OnDemandReceived(first, second); });
    return true;
}

// Linux XP2 RVA 0x2378ea0
GameEffects::RequirementState DemandReceived::Test() {
    const auto context = queries_.interface_id(GetContext()), subject = queries_.interface_id(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    for (const auto* deal : events_.deals.GetPlayerDeals(*context))
        if (deal->GetOtherPlayer(*context) == *subject && deal->IsDemand()) return GameEffects::RequirementState::Met;
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2378f70
void DemandReceived::OnDemandReceived(View first, View second) {
    if (Ordered(second, first)) Invalidate();
}

// Linux XP2 RVA 0x2379010
std::string_view Denounced::GetTypeName() { return "REQUIREMENT_DENOUNCED"; }

// Linux XP2 RVA 0x2379030
bool Denounced::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = events_.denounced.Subscribe(
        // Linux XP2 RVA 0x23ff490
        [this](View first, View second) { OnPlayerDenounced(first, second); });
    handles_[1] = events_.denounce_ended.Subscribe(
        // Linux XP2 RVA 0x23ff580
        [this](View first, View second) { OnPlayerDenounceEnded(first, second); });
    return true;
}

// Linux XP2 RVA 0x2379200
GameEffects::RequirementState Denounced::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.relations;
    return game.player(subject->player.id).HasDenounced(context->player.id) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2379290
void Denounced::OnPlayerDenounced(View, View second) {
    if (Matches(GetContext(), &second)) Invalidate();
}

// Linux XP2 RVA 0x23792e0
void Denounced::OnPlayerDenounceEnded(View, View second) {
    if (Matches(GetContext(), &second)) Invalidate();
}

// Linux XP2 RVA 0x2379330
std::string_view DenouncedFriend::GetTypeName() { return "REQUIREMENT_DENOUNCED_FRIEND"; }

// Linux XP2 RVA 0x2379350
bool DenouncedFriend::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x23ff670
        [this](const Simulation::Requirements::PlayerView* player) { OnPlayerTurnStart(player); });
    return true;
}

// Linux XP2 RVA 0x2379480
GameEffects::RequirementState DenouncedFriend::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.relations;
    for (Int other : world_.majors) {
        if (world_.alive(other) && game.player(context->player.id).HasDeclaredFriendship(other, game) &&
            game.player(subject->player.id).HasDenounced(other)) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23795a0
void DenouncedFriend::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player) {
    if (Matches(GetSubject(), player)) Invalidate();
}

// Linux XP2 RVA 0x23799d0
std::string_view EspionageIntrusionDetected::GetTypeName() { return "REQUIREMENT_ESPIONAGE_DETECTED"; }

// Linux XP2 RVA 0x23799f0
bool EspionageIntrusionDetected::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = events_.spy_detected.Subscribe(
        // Linux XP2 RVA 0x23ff830
        [this](View first, View second) { OnEspionageDetected(first, second); });
    return true;
}

// Linux XP2 RVA 0x2379b20
GameEffects::RequirementState EspionageIntrusionDetected::Test() {
    return GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x2379b30
void EspionageIntrusionDetected::OnEspionageDetected(View first, View second) {
    if (!Ordered(first, second)) return;
    world_.relations.player(first.player.id).UpdatePromise(second.player.id, 0xc298a89c, events_.promises);
    Invalidate();
}

// Linux XP2 RVA 0x237aac0
std::string_view HadFriendlyMeeting::GetTypeName() { return "REQUIREMENT_HAD_FRIENDLY_MEETING"; }

// Linux XP2 RVA 0x237aae0
bool HadFriendlyMeeting::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.met.Subscribe(
        // Linux XP2 RVA 0x23ffd70
        [this](View first, View second) { OnPlayersMet(first, second); });
    return true;
}

// Linux XP2 RVA 0x237ac10
GameEffects::RequirementState HadFriendlyMeeting::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.relations;
    return game.player(context->player.id).HadFriendlyMeeting(subject->player.id) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237aca0
void HadFriendlyMeeting::OnPlayersMet(View first, View second) {
    if (Matches(GetContext(), &first) || Matches(GetContext(), &second)) Invalidate();
}

// Linux XP2 RVA 0x237ae60
std::string_view OpenBorders::GetTypeName() { return "REQUIREMENT_OPEN_BORDERS"; }

// Linux XP2 RVA 0x237ae80
bool OpenBorders::OnInitialize(const Simulation::Requirements::Parameters& p) {
    Disconnect();
    grace_ = events_.grace_period_q8 ? events_.grace_period_q8(p) >> 8 : 0;
    const auto player = queries_.interface_id(GetContext()).value_or(-1);
    // Linux XP2 RVA 0x23ffe70
    auto changed = [this](View first, View second) { OnOpenBordersEstablished(first, second); };
    handles_[0] = events_.borders.Subscribe(changed);
    handles_[1] = events_.borders_ended.Subscribe(changed);
    if (grace_ > 0) {
        handles_[2] = world_.started.Subscribe(
            // Linux XP2 RVA 0x23fff70
            [this, player](const Simulation::Requirements::PlayerView* current) {
                if (current && current->player.id == player) OnPlayerTurnStarted(current);
            });
    }
    return true;
}

// Linux XP2 RVA 0x2aaa550
std::int32_t OpenBorders::GetTurnsSinceOpenBordersEnded(Int context, Int subject) const {
    const auto& player = world_.relations.player(context);
    if (player.open_borders_from.at(subject) != 0) return 0;
    const auto closed = player.borders_closed_turn.at(subject);
    if (closed < 0) return -1;
    return std::bit_cast<Int>(std::uint32_t(world_.turn) - std::uint32_t(closed));
}

// Linux XP2 RVA 0x237b1d0
GameEffects::RequirementState OpenBorders::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.relations;
    const auto& player = game.player(context->player.id);
    const auto other = subject->player.id;
    if (player.open_borders_from.at(other) || player.HasAllied(other, game) ||
        player.HasPermanentAlliance(other, game)) return GameEffects::RequirementState::Met;
    if (grace_ <= 0) return GameEffects::RequirementState::NotMet;
    const auto elapsed = GetTurnsSinceOpenBordersEnded(context->player.id, other);
    return elapsed >= 0 && elapsed < grace_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237b2c0
void OpenBorders::OnOpenBordersEstablished(View first, View second) {
    if (Ordered(first, second)) Invalidate();
}

// Linux XP2 RVA 0x237b360
void OpenBorders::OnPlayerTurnStarted(const Simulation::Requirements::PlayerView*) {
    Invalidate();
}

// Linux XP2 RVA 0x23914b0
std::string_view ResidentEmbassy::GetTypeName() { return "REQUIREMENT_RESIDENT_EMBASSY"; }

// Linux XP2 RVA 0x23914d0
bool ResidentEmbassy::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    // Linux XP2 RVA 0x2407d80
    auto changed = [this](View first, View second) { OnResidentEmbassyEstablished(first, second); };
    handles_[0] = events_.embassy.Subscribe(changed);
    handles_[1] = events_.embassy_ended.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2391680
GameEffects::RequirementState ResidentEmbassy::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.relations;
    return game.player(subject->player.id).HasEmbassyAt(context->player.id) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2391710
void ResidentEmbassy::OnResidentEmbassyEstablished(View first, View second) {
    if (Ordered(second, first)) Invalidate();
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

bool TreatySignals::Register(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    GameEffects::RequirementSystem::Factory factory;
    if (name == GameEffects::Requirements::Ally::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::Ally>(*this); };
    else if (name == GameEffects::Requirements::DeclaredFriend::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::DeclaredFriend>(*this); };
    else if (name == GameEffects::Requirements::DefensivePact::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::DefensivePact>(*this); };
    else if (name == GameEffects::Requirements::Delegation::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::Delegation>(*this); };
    else if (name == GameEffects::Requirements::DemandReceived::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::DemandReceived>(*this); };
    else if (name == GameEffects::Requirements::Denounced::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::Denounced>(*this); };
    else if (name == GameEffects::Requirements::DenouncedFriend::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::DenouncedFriend>(*this); };
    else if (name == GameEffects::Requirements::EspionageIntrusionDetected::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::EspionageIntrusionDetected>(*this); };
    else if (name == GameEffects::Requirements::HadFriendlyMeeting::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::HadFriendlyMeeting>(*this); };
    else if (name == GameEffects::Requirements::OpenBorders::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::OpenBorders>(*this); };
    else if (name == GameEffects::Requirements::ResidentEmbassy::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::ResidentEmbassy>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

} // namespace Simulation::Requirements

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2373fa0
void Ally::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23783d0
void DeclaredFriend::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2378740
void DefensivePact::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2378a40
void Delegation::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2378d60
void DemandReceived::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2379020
void Denounced::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2379340
void DenouncedFriend::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23799e0
void EspionageIntrusionDetected::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x237aad0
void HadFriendlyMeeting::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x237ae70
void OpenBorders::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23914c0
void ResidentEmbassy::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
