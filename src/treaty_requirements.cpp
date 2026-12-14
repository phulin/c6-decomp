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
// XP2 pending 0x2373f10
c6::requirements::Ally::~Ally() {
    /* XP2 assembly
    0x2373f10: push   r15
    0x2373f12: push   r14
    0x2373f14: push   rbx
    0x2373f15: mov    rbx,rdi
    0x2373f18: mov    rax,QWORD PTR [rip+0x17ac269]        # 3b20188 <vtable for GameEffects::Requirements::Ally+0xf60a8>
    0x2373f1f: add    rax,0x10
    0x2373f23: mov    QWORD PTR [rbx],rax
    0x2373f26: lea    r14,[rbx+0x88]
    0x2373f2d: mov    rdi,r14
    0x2373f30: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2373f35: mov    rdi,r14
    0x2373f38: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2373f3d: mov    rdi,rbx
    0x2373f40: pop    rbx
    0x2373f41: pop    r14
    0x2373f43: pop    r15
    0x2373f45: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2373f4a: mov    r15,rax
    0x2373f4d: mov    rdi,r14
    0x2373f50: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2373f55: mov    rdi,rbx
    0x2373f58: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2373f5d: mov    rdi,r15
    0x2373f60: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2373f10";
}
// XP2 pending 0x2373f70
c6::requirements::Ally::~Ally() {
    /* XP2 assembly
    0x2373f70: push   rbx
    0x2373f71: mov    rbx,rdi
    0x2373f74: call   1ec1da0 <GameEffects::Requirements::Ally::~Ally()@plt>
    0x2373f79: mov    rdi,rbx
    0x2373f7c: pop    rbx
    0x2373f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2373f70";
}
// XP2 pending 0x2373fa0
void c6::requirements::Ally::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2373fa0: ret
    */
    throw "TODO: reconstruct 0x2373fa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::DeclaredFriend
// XP2 pending 0x2378520
c6::requirements::DeclaredFriend::~DeclaredFriend() {
    /* XP2 assembly
    0x2378520: push   r15
    0x2378522: push   r14
    0x2378524: push   rbx
    0x2378525: mov    r15,rdi
    0x2378528: mov    rax,QWORD PTR [rip+0x179fbc1]        # 3b180f0 <vtable for GameEffects::Requirements::DeclaredFriend+0xed3b0>
    0x237852f: add    rax,0x10
    0x2378533: mov    QWORD PTR [r15],rax
    0x2378536: lea    r14,[r15+0x88]
    0x237853d: mov    rdi,r14
    0x2378540: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378545: lea    rbx,[r15+0x98]
    0x237854c: mov    rdi,rbx
    0x237854f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378554: mov    rdi,rbx
    0x2378557: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237855c: mov    rdi,r14
    0x237855f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378564: mov    rdi,r15
    0x2378567: pop    rbx
    0x2378568: pop    r14
    0x237856a: pop    r15
    0x237856c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2378571: mov    rbx,rax
    0x2378574: lea    rdi,[r15+0x98]
    0x237857b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378580: mov    rdi,r14
    0x2378583: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378588: mov    rdi,r15
    0x237858b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2378590: mov    rdi,rbx
    0x2378593: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2378520";
}
// XP2 pending 0x23785a0
c6::requirements::DeclaredFriend::~DeclaredFriend() {
    /* XP2 assembly
    0x23785a0: push   rbx
    0x23785a1: mov    rbx,rdi
    0x23785a4: call   1e47900 <GameEffects::Requirements::DeclaredFriend::~DeclaredFriend()@plt>
    0x23785a9: mov    rdi,rbx
    0x23785ac: pop    rbx
    0x23785ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23785a0";
}
// XP2 pending 0x23783d0
void c6::requirements::DeclaredFriend::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23783d0: ret
    */
    throw "TODO: reconstruct 0x23783d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::DefensivePact
// XP2 pending 0x2378860
c6::requirements::DefensivePact::~DefensivePact() {
    /* XP2 assembly
    0x2378860: push   r15
    0x2378862: push   r14
    0x2378864: push   rbx
    0x2378865: mov    r15,rdi
    0x2378868: mov    rax,QWORD PTR [rip+0x178ee11]        # 3b07680 <vtable for GameEffects::Requirements::DefensivePact+0xdc870>
    0x237886f: add    rax,0x10
    0x2378873: mov    QWORD PTR [r15],rax
    0x2378876: lea    r14,[r15+0x88]
    0x237887d: mov    rdi,r14
    0x2378880: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378885: lea    rbx,[r15+0x98]
    0x237888c: mov    rdi,rbx
    0x237888f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378894: mov    rdi,rbx
    0x2378897: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237889c: mov    rdi,r14
    0x237889f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23788a4: mov    rdi,r15
    0x23788a7: pop    rbx
    0x23788a8: pop    r14
    0x23788aa: pop    r15
    0x23788ac: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23788b1: mov    rbx,rax
    0x23788b4: lea    rdi,[r15+0x98]
    0x23788bb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23788c0: mov    rdi,r14
    0x23788c3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23788c8: mov    rdi,r15
    0x23788cb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23788d0: mov    rdi,rbx
    0x23788d3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2378860";
}
// XP2 pending 0x23788e0
c6::requirements::DefensivePact::~DefensivePact() {
    /* XP2 assembly
    0x23788e0: push   rbx
    0x23788e1: mov    rbx,rdi
    0x23788e4: call   1e6ee40 <GameEffects::Requirements::DefensivePact::~DefensivePact()@plt>
    0x23788e9: mov    rdi,rbx
    0x23788ec: pop    rbx
    0x23788ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23788e0";
}
// XP2 pending 0x2378740
void c6::requirements::DefensivePact::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2378740: ret
    */
    throw "TODO: reconstruct 0x2378740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::Delegation
// XP2 pending 0x2378b80
c6::requirements::Delegation::~Delegation() {
    /* XP2 assembly
    0x2378b80: push   r15
    0x2378b82: push   r14
    0x2378b84: push   rbx
    0x2378b85: mov    r15,rdi
    0x2378b88: mov    rax,QWORD PTR [rip+0x17994c1]        # 3b12050 <vtable for GameEffects::Requirements::Delegation+0xe7170>
    0x2378b8f: add    rax,0x10
    0x2378b93: mov    QWORD PTR [r15],rax
    0x2378b96: lea    r14,[r15+0x88]
    0x2378b9d: mov    rdi,r14
    0x2378ba0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378ba5: lea    rbx,[r15+0x98]
    0x2378bac: mov    rdi,rbx
    0x2378baf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378bb4: mov    rdi,rbx
    0x2378bb7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378bbc: mov    rdi,r14
    0x2378bbf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378bc4: mov    rdi,r15
    0x2378bc7: pop    rbx
    0x2378bc8: pop    r14
    0x2378bca: pop    r15
    0x2378bcc: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2378bd1: mov    rbx,rax
    0x2378bd4: lea    rdi,[r15+0x98]
    0x2378bdb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378be0: mov    rdi,r14
    0x2378be3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378be8: mov    rdi,r15
    0x2378beb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2378bf0: mov    rdi,rbx
    0x2378bf3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2378b80";
}
// XP2 pending 0x2378c00
c6::requirements::Delegation::~Delegation() {
    /* XP2 assembly
    0x2378c00: push   rbx
    0x2378c01: mov    rbx,rdi
    0x2378c04: call   1e0d870 <GameEffects::Requirements::Delegation::~Delegation()@plt>
    0x2378c09: mov    rdi,rbx
    0x2378c0c: pop    rbx
    0x2378c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2378c00";
}
// XP2 pending 0x2378a40
void c6::requirements::Delegation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2378a40: ret
    */
    throw "TODO: reconstruct 0x2378a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::DemandReceived
// XP2 pending 0x2378e20
c6::requirements::DemandReceived::~DemandReceived() {
    /* XP2 assembly
    0x2378e20: push   r15
    0x2378e22: push   r14
    0x2378e24: push   rbx
    0x2378e25: mov    rbx,rdi
    0x2378e28: mov    rax,QWORD PTR [rip+0x17a7901]        # 3b20730 <vtable for GameEffects::Requirements::DemandReceived+0xf5780>
    0x2378e2f: add    rax,0x10
    0x2378e33: mov    QWORD PTR [rbx],rax
    0x2378e36: lea    r14,[rbx+0x88]
    0x2378e3d: mov    rdi,r14
    0x2378e40: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2378e45: mov    rdi,r14
    0x2378e48: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378e4d: mov    rdi,rbx
    0x2378e50: pop    rbx
    0x2378e51: pop    r14
    0x2378e53: pop    r15
    0x2378e55: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2378e5a: mov    r15,rax
    0x2378e5d: mov    rdi,r14
    0x2378e60: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2378e65: mov    rdi,rbx
    0x2378e68: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2378e6d: mov    rdi,r15
    0x2378e70: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2378e20";
}
// XP2 pending 0x2378e80
c6::requirements::DemandReceived::~DemandReceived() {
    /* XP2 assembly
    0x2378e80: push   rbx
    0x2378e81: mov    rbx,rdi
    0x2378e84: call   1ea65e0 <GameEffects::Requirements::DemandReceived::~DemandReceived()@plt>
    0x2378e89: mov    rdi,rbx
    0x2378e8c: pop    rbx
    0x2378e8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2378e80";
}
// XP2 pending 0x2378d60
void c6::requirements::DemandReceived::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2378d60: ret
    */
    throw "TODO: reconstruct 0x2378d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::Denounced
// XP2 pending 0x2379160
c6::requirements::Denounced::~Denounced() {
    /* XP2 assembly
    0x2379160: push   r15
    0x2379162: push   r14
    0x2379164: push   rbx
    0x2379165: mov    r15,rdi
    0x2379168: mov    rax,QWORD PTR [rip+0x17a3cb9]        # 3b1ce28 <vtable for GameEffects::Requirements::Denounced+0xf1da8>
    0x237916f: add    rax,0x10
    0x2379173: mov    QWORD PTR [r15],rax
    0x2379176: lea    r14,[r15+0x88]
    0x237917d: mov    rdi,r14
    0x2379180: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2379185: lea    rbx,[r15+0x98]
    0x237918c: mov    rdi,rbx
    0x237918f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2379194: mov    rdi,rbx
    0x2379197: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237919c: mov    rdi,r14
    0x237919f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23791a4: mov    rdi,r15
    0x23791a7: pop    rbx
    0x23791a8: pop    r14
    0x23791aa: pop    r15
    0x23791ac: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23791b1: mov    rbx,rax
    0x23791b4: lea    rdi,[r15+0x98]
    0x23791bb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23791c0: mov    rdi,r14
    0x23791c3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23791c8: mov    rdi,r15
    0x23791cb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23791d0: mov    rdi,rbx
    0x23791d3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2379160";
}
// XP2 pending 0x23791e0
c6::requirements::Denounced::~Denounced() {
    /* XP2 assembly
    0x23791e0: push   rbx
    0x23791e1: mov    rbx,rdi
    0x23791e4: call   1e1e8d0 <GameEffects::Requirements::Denounced::~Denounced()@plt>
    0x23791e9: mov    rdi,rbx
    0x23791ec: pop    rbx
    0x23791ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23791e0";
}
// XP2 pending 0x2379020
void c6::requirements::Denounced::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2379020: ret
    */
    throw "TODO: reconstruct 0x2379020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::DenouncedFriend
// XP2 pending 0x2379400
c6::requirements::DenouncedFriend::~DenouncedFriend() {
    /* XP2 assembly
    0x2379400: push   r15
    0x2379402: push   r14
    0x2379404: push   rbx
    0x2379405: mov    rbx,rdi
    0x2379408: mov    rax,QWORD PTR [rip+0x179f009]        # 3b18418 <vtable for GameEffects::Requirements::DenouncedFriend+0xed2c8>
    0x237940f: add    rax,0x10
    0x2379413: mov    QWORD PTR [rbx],rax
    0x2379416: lea    r14,[rbx+0x88]
    0x237941d: mov    rdi,r14
    0x2379420: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2379425: mov    rdi,r14
    0x2379428: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237942d: mov    rdi,rbx
    0x2379430: pop    rbx
    0x2379431: pop    r14
    0x2379433: pop    r15
    0x2379435: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237943a: mov    r15,rax
    0x237943d: mov    rdi,r14
    0x2379440: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379445: mov    rdi,rbx
    0x2379448: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237944d: mov    rdi,r15
    0x2379450: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2379400";
}
// XP2 pending 0x2379460
c6::requirements::DenouncedFriend::~DenouncedFriend() {
    /* XP2 assembly
    0x2379460: push   rbx
    0x2379461: mov    rbx,rdi
    0x2379464: call   1f949b0 <GameEffects::Requirements::DenouncedFriend::~DenouncedFriend()@plt>
    0x2379469: mov    rdi,rbx
    0x237946c: pop    rbx
    0x237946d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2379460";
}
// XP2 pending 0x2379340
void c6::requirements::DenouncedFriend::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2379340: ret
    */
    throw "TODO: reconstruct 0x2379340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::EspionageIntrusionDetected
// XP2 pending 0x2379aa0
c6::requirements::EspionageIntrusionDetected::~EspionageIntrusionDetected() {
    /* XP2 assembly
    0x2379aa0: push   r15
    0x2379aa2: push   r14
    0x2379aa4: push   rbx
    0x2379aa5: mov    rbx,rdi
    0x2379aa8: mov    rax,QWORD PTR [rip+0x1793b89]        # 3b0d638 <vtable for GameEffects::Requirements::EspionageIntrusionDetected+0xe2348>
    0x2379aaf: add    rax,0x10
    0x2379ab3: mov    QWORD PTR [rbx],rax
    0x2379ab6: lea    r14,[rbx+0x88]
    0x2379abd: mov    rdi,r14
    0x2379ac0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2379ac5: mov    rdi,r14
    0x2379ac8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379acd: mov    rdi,rbx
    0x2379ad0: pop    rbx
    0x2379ad1: pop    r14
    0x2379ad3: pop    r15
    0x2379ad5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2379ada: mov    r15,rax
    0x2379add: mov    rdi,r14
    0x2379ae0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2379ae5: mov    rdi,rbx
    0x2379ae8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2379aed: mov    rdi,r15
    0x2379af0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2379aa0";
}
// XP2 pending 0x2379b00
c6::requirements::EspionageIntrusionDetected::~EspionageIntrusionDetected() {
    /* XP2 assembly
    0x2379b00: push   rbx
    0x2379b01: mov    rbx,rdi
    0x2379b04: call   1e62c30 <GameEffects::Requirements::EspionageIntrusionDetected::~EspionageIntrusionDetected()@plt>
    0x2379b09: mov    rdi,rbx
    0x2379b0c: pop    rbx
    0x2379b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2379b00";
}
// XP2 pending 0x23799e0
void c6::requirements::EspionageIntrusionDetected::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23799e0: ret
    */
    throw "TODO: reconstruct 0x23799e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::HadFriendlyMeeting
// XP2 pending 0x237ab90
c6::requirements::HadFriendlyMeeting::~HadFriendlyMeeting() {
    /* XP2 assembly
    0x237ab90: push   r15
    0x237ab92: push   r14
    0x237ab94: push   rbx
    0x237ab95: mov    rbx,rdi
    0x237ab98: mov    rax,QWORD PTR [rip+0x179dbe1]        # 3b18780 <vtable for GameEffects::Requirements::HadFriendlyMeeting+0xecfb0>
    0x237ab9f: add    rax,0x10
    0x237aba3: mov    QWORD PTR [rbx],rax
    0x237aba6: lea    r14,[rbx+0x88]
    0x237abad: mov    rdi,r14
    0x237abb0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237abb5: mov    rdi,r14
    0x237abb8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237abbd: mov    rdi,rbx
    0x237abc0: pop    rbx
    0x237abc1: pop    r14
    0x237abc3: pop    r15
    0x237abc5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237abca: mov    r15,rax
    0x237abcd: mov    rdi,r14
    0x237abd0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237abd5: mov    rdi,rbx
    0x237abd8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237abdd: mov    rdi,r15
    0x237abe0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237ab90";
}
// XP2 pending 0x237abf0
c6::requirements::HadFriendlyMeeting::~HadFriendlyMeeting() {
    /* XP2 assembly
    0x237abf0: push   rbx
    0x237abf1: mov    rbx,rdi
    0x237abf4: call   1f6a520 <GameEffects::Requirements::HadFriendlyMeeting::~HadFriendlyMeeting()@plt>
    0x237abf9: mov    rdi,rbx
    0x237abfc: pop    rbx
    0x237abfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237abf0";
}
// XP2 pending 0x237aad0
void c6::requirements::HadFriendlyMeeting::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237aad0: ret
    */
    throw "TODO: reconstruct 0x237aad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpenBorders
// XP2 pending 0x237b100
c6::requirements::OpenBorders::~OpenBorders() {
    /* XP2 assembly
    0x237b100: push   r15
    0x237b102: push   r14
    0x237b104: push   r12
    0x237b106: push   rbx
    0x237b107: push   rax
    0x237b108: mov    r12,rdi
    0x237b10b: mov    rax,QWORD PTR [rip+0x179537e]        # 3b10490 <vtable for GameEffects::Requirements::OpenBorders+0xe4bf0>
    0x237b112: add    rax,0x10
    0x237b116: mov    QWORD PTR [r12],rax
    0x237b11a: lea    r14,[r12+0x90]
    0x237b122: mov    rdi,r14
    0x237b125: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237b12a: lea    r15,[r12+0xa0]
    0x237b132: mov    rdi,r15
    0x237b135: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237b13a: lea    rbx,[r12+0xb0]
    0x237b142: mov    rdi,rbx
    0x237b145: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237b14a: mov    rdi,rbx
    0x237b14d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237b152: mov    rdi,r15
    0x237b155: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237b15a: mov    rdi,r14
    0x237b15d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237b162: mov    rdi,r12
    0x237b165: add    rsp,0x8
    0x237b169: pop    rbx
    0x237b16a: pop    r12
    0x237b16c: pop    r14
    0x237b16e: pop    r15
    0x237b170: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237b175: mov    rbx,rax
    0x237b178: lea    rdi,[r12+0xb0]
    0x237b180: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237b185: lea    rdi,[r12+0xa0]
    0x237b18d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237b192: mov    rdi,r14
    0x237b195: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237b19a: mov    rdi,r12
    0x237b19d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237b1a2: mov    rdi,rbx
    0x237b1a5: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237b100";
}
// XP2 pending 0x237b1b0
c6::requirements::OpenBorders::~OpenBorders() {
    /* XP2 assembly
    0x237b1b0: push   rbx
    0x237b1b1: mov    rbx,rdi
    0x237b1b4: call   1f9e740 <GameEffects::Requirements::OpenBorders::~OpenBorders()@plt>
    0x237b1b9: mov    rdi,rbx
    0x237b1bc: pop    rbx
    0x237b1bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237b1b0";
}
// XP2 pending 0x237ae70
void c6::requirements::OpenBorders::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237ae70: ret
    */
    throw "TODO: reconstruct 0x237ae70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::ResidentEmbassy
// XP2 pending 0x23915e0
c6::requirements::ResidentEmbassy::~ResidentEmbassy() {
    /* XP2 assembly
    0x23915e0: push   r15
    0x23915e2: push   r14
    0x23915e4: push   rbx
    0x23915e5: mov    r15,rdi
    0x23915e8: mov    rax,QWORD PTR [rip+0x1781d89]        # 3b13378 <vtable for GameEffects::Requirements::ResidentEmbassy+0xe3c88>
    0x23915ef: add    rax,0x10
    0x23915f3: mov    QWORD PTR [r15],rax
    0x23915f6: lea    r14,[r15+0x88]
    0x23915fd: mov    rdi,r14
    0x2391600: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2391605: lea    rbx,[r15+0x98]
    0x239160c: mov    rdi,rbx
    0x239160f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2391614: mov    rdi,rbx
    0x2391617: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239161c: mov    rdi,r14
    0x239161f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2391624: mov    rdi,r15
    0x2391627: pop    rbx
    0x2391628: pop    r14
    0x239162a: pop    r15
    0x239162c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2391631: mov    rbx,rax
    0x2391634: lea    rdi,[r15+0x98]
    0x239163b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2391640: mov    rdi,r14
    0x2391643: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2391648: mov    rdi,r15
    0x239164b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2391650: mov    rdi,rbx
    0x2391653: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23915e0";
}
// XP2 pending 0x2391660
c6::requirements::ResidentEmbassy::~ResidentEmbassy() {
    /* XP2 assembly
    0x2391660: push   rbx
    0x2391661: mov    rbx,rdi
    0x2391664: call   1eccbd0 <GameEffects::Requirements::ResidentEmbassy::~ResidentEmbassy()@plt>
    0x2391669: mov    rdi,rbx
    0x239166c: pop    rbx
    0x239166d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2391660";
}
// XP2 pending 0x23914c0
void c6::requirements::ResidentEmbassy::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23914c0: ret
    */
    throw "TODO: reconstruct 0x23914c0";
}
#endif // XP2 scaffold
