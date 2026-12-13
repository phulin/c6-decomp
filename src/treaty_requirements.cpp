#include "c6/treaty_requirements.hpp"

#include "c6/diplomacy_messages.hpp"
#include "c6/initialization.hpp"
#include "c6/relations.hpp"
#include "c6/requirement_system.hpp"

#include <bit>

namespace c6::requirements {

bool TreatyRequirement::Matches(const Object& object, const PlayerView* candidate) const {
    const auto* view = ResolvePlayer(object);
    return view && candidate && view->player.id == candidate->player.id;
}

bool TreatyRequirement::Ordered(View context, View subject) const {
    return Matches(GetContext(), &context) && Matches(GetSubject(), &subject);
}

// Linux XP2 RVA 0x2373f90
std::string_view Ally::GetTypeName() { return "REQUIREMENT_ALLY"; }

// Linux XP2 RVA 0x2373fb0
bool Ally::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x23fd300
        [this](const PlayerView* player) { OnPlayerTurnStart(player); });
    return true;
}

// Linux XP2 RVA 0x2374060
State Ally::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto& game = world_.relations;
    return game.player(subject->player.id).HasAllied(context->player.id, game) ? Met : NotMet;
}

// Linux XP2 RVA 0x23740f0
void Ally::OnPlayerTurnStart(const PlayerView* player) {
    if (Matches(GetSubject(), player)) Invalidate();
}

// Linux XP2 RVA 0x23783c0
std::string_view DeclaredFriend::GetTypeName() { return "REQUIREMENT_DECLARED_FRIEND"; }

// Linux XP2 RVA 0x23783e0
bool DeclaredFriend::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x23feed0
        [this](const PlayerView* player) { OnPlayerTurnStart(player); });
    handles_[1] = events_.friendship.Subscribe(
        // Linux XP2 RVA 0x23fefb0
        [this](View first, View second) { OnDeclareFriendship(first, second); });
    return true;
}

// Linux XP2 RVA 0x23785c0
State DeclaredFriend::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto& game = world_.relations;
    return game.player(subject->player.id).HasDeclaredFriendship(context->player.id, game) ? Met : NotMet;
}

// Linux XP2 RVA 0x2378650
void DeclaredFriend::OnPlayerTurnStart(const PlayerView* player) {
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
bool DefensivePact::OnInitialize(const Parameters&) {
    Disconnect();
    // Linux XP2 RVA 0x23ff090
    auto changed = [this](View first, View second) { OnDefensivePactEstablished(first, second); };
    handles_[0] = events_.pact.Subscribe(changed);
    handles_[1] = events_.pact_ended.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2378900
State DefensivePact::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto& game = world_.relations;
    return game.player(subject->player.id).HasDefensivePact(context->player.id, game) ? Met : NotMet;
}

// Linux XP2 RVA 0x2378990
void DefensivePact::OnDefensivePactEstablished(View first, View second) {
    if (Ordered(first, second)) Invalidate();
}

// Linux XP2 RVA 0x2378a30
std::string_view Delegation::GetTypeName() { return "REQUIREMENT_DELEGATION"; }

// Linux XP2 RVA 0x2378a50
bool Delegation::OnInitialize(const Parameters&) {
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
State Delegation::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto& game = world_.relations;
    return game.player(subject->player.id).HasDelegationAt(context->player.id) ? Met : NotMet;
}

// Linux XP2 RVA 0x2378cb0
void Delegation::OnDelegationEstablished(View first, View second) {
    if (Ordered(second, first)) Invalidate();
}

// Linux XP2 RVA 0x2378d50
std::string_view DemandReceived::GetTypeName() { return "REQUIREMENT_DEMAND_RECEIVED"; }

// Linux XP2 RVA 0x2378d70
bool DemandReceived::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = events_.demand.Subscribe(
        // Linux XP2 RVA 0x23ff390
        [this](View first, View second) { OnDemandReceived(first, second); });
    return true;
}

// Linux XP2 RVA 0x2378ea0
State DemandReceived::Test() {
    const auto context = queries_.interface_id(GetContext()), subject = queries_.interface_id(GetSubject());
    if (!context || !subject) return NotMet;
    for (const auto* deal : events_.deals.GetPlayerDeals(*context))
        if (deal->GetOtherPlayer(*context) == *subject && deal->IsDemand()) return Met;
    return NotMet;
}

// Linux XP2 RVA 0x2378f70
void DemandReceived::OnDemandReceived(View first, View second) {
    if (Ordered(second, first)) Invalidate();
}

// Linux XP2 RVA 0x2379010
std::string_view Denounced::GetTypeName() { return "REQUIREMENT_DENOUNCED"; }

// Linux XP2 RVA 0x2379030
bool Denounced::OnInitialize(const Parameters&) {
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
State Denounced::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto& game = world_.relations;
    return game.player(subject->player.id).HasDenounced(context->player.id) ? Met : NotMet;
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
bool DenouncedFriend::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x23ff670
        [this](const PlayerView* player) { OnPlayerTurnStart(player); });
    return true;
}

// Linux XP2 RVA 0x2379480
State DenouncedFriend::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto& game = world_.relations;
    for (Int other : world_.majors) {
        if (world_.alive(other) && game.player(context->player.id).HasDeclaredFriendship(other, game) &&
            game.player(subject->player.id).HasDenounced(other)) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23795a0
void DenouncedFriend::OnPlayerTurnStart(const PlayerView* player) {
    if (Matches(GetSubject(), player)) Invalidate();
}

// Linux XP2 RVA 0x23799d0
std::string_view EspionageIntrusionDetected::GetTypeName() { return "REQUIREMENT_ESPIONAGE_DETECTED"; }

// Linux XP2 RVA 0x23799f0
bool EspionageIntrusionDetected::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = events_.spy_detected.Subscribe(
        // Linux XP2 RVA 0x23ff830
        [this](View first, View second) { OnEspionageDetected(first, second); });
    return true;
}

// Linux XP2 RVA 0x2379b20
State EspionageIntrusionDetected::Test() {
    return Met;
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
bool HadFriendlyMeeting::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.met.Subscribe(
        // Linux XP2 RVA 0x23ffd70
        [this](View first, View second) { OnPlayersMet(first, second); });
    return true;
}

// Linux XP2 RVA 0x237ac10
State HadFriendlyMeeting::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto& game = world_.relations;
    return game.player(context->player.id).HadFriendlyMeeting(subject->player.id) ? Met : NotMet;
}

// Linux XP2 RVA 0x237aca0
void HadFriendlyMeeting::OnPlayersMet(View first, View second) {
    if (Matches(GetContext(), &first) || Matches(GetContext(), &second)) Invalidate();
}

// Linux XP2 RVA 0x237ae60
std::string_view OpenBorders::GetTypeName() { return "REQUIREMENT_OPEN_BORDERS"; }

// Linux XP2 RVA 0x237ae80
bool OpenBorders::OnInitialize(const Parameters& p) {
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
            [this, player](const PlayerView* current) {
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
State OpenBorders::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto& game = world_.relations;
    const auto& player = game.player(context->player.id);
    const auto other = subject->player.id;
    if (player.open_borders_from.at(other) || player.HasAllied(other, game) ||
        player.HasPermanentAlliance(other, game)) return Met;
    if (grace_ <= 0) return NotMet;
    const auto elapsed = GetTurnsSinceOpenBordersEnded(context->player.id, other);
    return elapsed >= 0 && elapsed < grace_ ? Met : NotMet;
}

// Linux XP2 RVA 0x237b2c0
void OpenBorders::OnOpenBordersEstablished(View first, View second) {
    if (Ordered(first, second)) Invalidate();
}

// Linux XP2 RVA 0x237b360
void OpenBorders::OnPlayerTurnStarted(const PlayerView*) {
    Invalidate();
}

// Linux XP2 RVA 0x23914b0
std::string_view ResidentEmbassy::GetTypeName() { return "REQUIREMENT_RESIDENT_EMBASSY"; }

// Linux XP2 RVA 0x23914d0
bool ResidentEmbassy::OnInitialize(const Parameters&) {
    Disconnect();
    // Linux XP2 RVA 0x2407d80
    auto changed = [this](View first, View second) { OnResidentEmbassyEstablished(first, second); };
    handles_[0] = events_.embassy.Subscribe(changed);
    handles_[1] = events_.embassy_ended.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2391680
State ResidentEmbassy::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const auto& game = world_.relations;
    return game.player(subject->player.id).HasEmbassyAt(context->player.id) ? Met : NotMet;
}

// Linux XP2 RVA 0x2391710
void ResidentEmbassy::OnResidentEmbassyEstablished(View first, View second) {
    if (Ordered(second, first)) Invalidate();
}

bool TreatySignals::Register(modifiers::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    modifiers::RequirementSystem::Factory factory;
    if (name == Ally::GetTypeName())
        factory.create = [this] { return std::make_shared<Ally>(*this); };
    else if (name == DeclaredFriend::GetTypeName())
        factory.create = [this] { return std::make_shared<DeclaredFriend>(*this); };
    else if (name == DefensivePact::GetTypeName())
        factory.create = [this] { return std::make_shared<DefensivePact>(*this); };
    else if (name == Delegation::GetTypeName())
        factory.create = [this] { return std::make_shared<Delegation>(*this); };
    else if (name == DemandReceived::GetTypeName())
        factory.create = [this] { return std::make_shared<DemandReceived>(*this); };
    else if (name == Denounced::GetTypeName())
        factory.create = [this] { return std::make_shared<Denounced>(*this); };
    else if (name == DenouncedFriend::GetTypeName())
        factory.create = [this] { return std::make_shared<DenouncedFriend>(*this); };
    else if (name == EspionageIntrusionDetected::GetTypeName())
        factory.create = [this] { return std::make_shared<EspionageIntrusionDetected>(*this); };
    else if (name == HadFriendlyMeeting::GetTypeName())
        factory.create = [this] { return std::make_shared<HadFriendlyMeeting>(*this); };
    else if (name == OpenBorders::GetTypeName())
        factory.create = [this] { return std::make_shared<OpenBorders>(*this); };
    else if (name == ResidentEmbassy::GetTypeName())
        factory.create = [this] { return std::make_shared<ResidentEmbassy>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::Ally
// XP2 pending 0x24fc750
c6::requirements::Ally::Ally() {
    throw "TODO: reconstruct 0x24fc750";
}
// XP2 pending 0x2373f10
c6::requirements::Ally::~Ally() {
    throw "TODO: reconstruct 0x2373f10";
}
// XP2 pending 0x2373f70
c6::requirements::Ally::~Ally() {
    throw "TODO: reconstruct 0x2373f70";
}
// XP2 pending 0x2373fa0
void c6::requirements::Ally::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2373fa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::DeclaredFriend
// XP2 pending 0x25092d0
c6::requirements::DeclaredFriend::DeclaredFriend() {
    throw "TODO: reconstruct 0x25092d0";
}
// XP2 pending 0x2378520
c6::requirements::DeclaredFriend::~DeclaredFriend() {
    throw "TODO: reconstruct 0x2378520";
}
// XP2 pending 0x23785a0
c6::requirements::DeclaredFriend::~DeclaredFriend() {
    throw "TODO: reconstruct 0x23785a0";
}
// XP2 pending 0x23783d0
void c6::requirements::DeclaredFriend::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23783d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::DefensivePact
// XP2 pending 0x2509b00
c6::requirements::DefensivePact::DefensivePact() {
    throw "TODO: reconstruct 0x2509b00";
}
// XP2 pending 0x2378860
c6::requirements::DefensivePact::~DefensivePact() {
    throw "TODO: reconstruct 0x2378860";
}
// XP2 pending 0x23788e0
c6::requirements::DefensivePact::~DefensivePact() {
    throw "TODO: reconstruct 0x23788e0";
}
// XP2 pending 0x2378740
void c6::requirements::DefensivePact::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2378740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::Delegation
// XP2 pending 0x250a330
c6::requirements::Delegation::Delegation() {
    throw "TODO: reconstruct 0x250a330";
}
// XP2 pending 0x2378b80
c6::requirements::Delegation::~Delegation() {
    throw "TODO: reconstruct 0x2378b80";
}
// XP2 pending 0x2378c00
c6::requirements::Delegation::~Delegation() {
    throw "TODO: reconstruct 0x2378c00";
}
// XP2 pending 0x2378a40
void c6::requirements::Delegation::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2378a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::DemandReceived
// XP2 pending 0x250ab50
c6::requirements::DemandReceived::DemandReceived() {
    throw "TODO: reconstruct 0x250ab50";
}
// XP2 pending 0x2378e20
c6::requirements::DemandReceived::~DemandReceived() {
    throw "TODO: reconstruct 0x2378e20";
}
// XP2 pending 0x2378e80
c6::requirements::DemandReceived::~DemandReceived() {
    throw "TODO: reconstruct 0x2378e80";
}
// XP2 pending 0x2378d60
void c6::requirements::DemandReceived::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2378d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::Denounced
// XP2 pending 0x250b370
c6::requirements::Denounced::Denounced() {
    throw "TODO: reconstruct 0x250b370";
}
// XP2 pending 0x2379160
c6::requirements::Denounced::~Denounced() {
    throw "TODO: reconstruct 0x2379160";
}
// XP2 pending 0x23791e0
c6::requirements::Denounced::~Denounced() {
    throw "TODO: reconstruct 0x23791e0";
}
// XP2 pending 0x2379020
void c6::requirements::Denounced::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2379020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::DenouncedFriend
// XP2 pending 0x250bb90
c6::requirements::DenouncedFriend::DenouncedFriend() {
    throw "TODO: reconstruct 0x250bb90";
}
// XP2 pending 0x2379400
c6::requirements::DenouncedFriend::~DenouncedFriend() {
    throw "TODO: reconstruct 0x2379400";
}
// XP2 pending 0x2379460
c6::requirements::DenouncedFriend::~DenouncedFriend() {
    throw "TODO: reconstruct 0x2379460";
}
// XP2 pending 0x2379340
void c6::requirements::DenouncedFriend::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2379340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::EspionageIntrusionDetected
// XP2 pending 0x250d3a0
c6::requirements::EspionageIntrusionDetected::EspionageIntrusionDetected() {
    throw "TODO: reconstruct 0x250d3a0";
}
// XP2 pending 0x2379aa0
c6::requirements::EspionageIntrusionDetected::~EspionageIntrusionDetected() {
    throw "TODO: reconstruct 0x2379aa0";
}
// XP2 pending 0x2379b00
c6::requirements::EspionageIntrusionDetected::~EspionageIntrusionDetected() {
    throw "TODO: reconstruct 0x2379b00";
}
// XP2 pending 0x23799e0
void c6::requirements::EspionageIntrusionDetected::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23799e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::HadFriendlyMeeting
// XP2 pending 0x25115d0
c6::requirements::HadFriendlyMeeting::HadFriendlyMeeting() {
    throw "TODO: reconstruct 0x25115d0";
}
// XP2 pending 0x237ab90
c6::requirements::HadFriendlyMeeting::~HadFriendlyMeeting() {
    throw "TODO: reconstruct 0x237ab90";
}
// XP2 pending 0x237abf0
c6::requirements::HadFriendlyMeeting::~HadFriendlyMeeting() {
    throw "TODO: reconstruct 0x237abf0";
}
// XP2 pending 0x237aad0
void c6::requirements::HadFriendlyMeeting::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x237aad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpenBorders
// XP2 pending 0x25125d0
c6::requirements::OpenBorders::OpenBorders() {
    throw "TODO: reconstruct 0x25125d0";
}
// XP2 pending 0x237b100
c6::requirements::OpenBorders::~OpenBorders() {
    throw "TODO: reconstruct 0x237b100";
}
// XP2 pending 0x237b1b0
c6::requirements::OpenBorders::~OpenBorders() {
    throw "TODO: reconstruct 0x237b1b0";
}
// XP2 pending 0x237ae70
void c6::requirements::OpenBorders::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x237ae70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::ResidentEmbassy
// XP2 pending 0x254f6d0
c6::requirements::ResidentEmbassy::ResidentEmbassy() {
    throw "TODO: reconstruct 0x254f6d0";
}
// XP2 pending 0x23915e0
c6::requirements::ResidentEmbassy::~ResidentEmbassy() {
    throw "TODO: reconstruct 0x23915e0";
}
// XP2 pending 0x2391660
c6::requirements::ResidentEmbassy::~ResidentEmbassy() {
    throw "TODO: reconstruct 0x2391660";
}
// XP2 pending 0x23914c0
void c6::requirements::ResidentEmbassy::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23914c0";
}
#endif // XP2 scaffold
