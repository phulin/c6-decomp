#include "c6/civics_commands.hpp"

namespace c6::civics_commands {

namespace wire = message_stream;

Player& World::Get(Id id) const {
    auto* player = players.at(id);
    if (!player) throw std::logic_error("unbound player culture");
    return *player;
}

// Linux XP2 RVA 0x27a1030
SlotValuePair::SlotValuePair(Hash value, Id index) : policy(value), slot(index) {}

// Linux XP2 RVA 0x2d21990
Message::Message() = default;

// Linux XP2 RVA 0x2d21a00
Message::Message(Id owner, Command kind, Id a, Id b)
    : player(owner), command(kind), first(a), second(b) {}

// Linux XP2 RVA 0x2d21a90
Message::Message(Id owner, Command kind, const std::vector<Id>& slots,
                 const std::vector<SlotValuePair>& pairs)
    : player(owner), command(kind), clear(slots), assign(pairs) {}

// Linux XP2 RVA 0x2d21fd0
std::string_view Message::GetInstanceName() { return "CivicsCommand"; }

// Linux XP2 RVA 0x2d22110
std::unique_ptr<Message> Message::CreateMessage() { return std::make_unique<Message>(); }

// Linux XP2 RVA 0x2d22180
bool Message::GetUnreadiesTurn() const { return true; }

// Linux XP2 RVA 0x2d22070
void WriteCommand(std::ostream& out, Command command) {
    wire::Write(out, Id(command));
}

// Linux XP2 RVA 0x2d22090
void ReadCommand(std::istream& in, Command& command) {
    Id value;
    wire::Read(in, value);
    command = Command(value);
}

// Linux XP2 RVA 0x2d21cc0
void Message::PutInBufferBody(std::ostream& out) const {
    wire::Write(out, player);
    WriteCommand(out, command);
    wire::Write(out, first);
    wire::Write(out, second);
    wire::Write(out, Hash(clear.size()));
    for (auto slot : clear) wire::Write(out, slot);
    wire::Write(out, Hash(assign.size()));
    for (const auto& pair : assign) {
        wire::Write(out, pair.policy);
        wire::Write(out, pair.slot);
    }
}

// Linux XP2 RVA 0x2d21de0
void Message::SetFromBufferBody(std::istream& in) {
    wire::Read(in, player);
    ReadCommand(in, command);
    wire::Read(in, first);
    wire::Read(in, second);
    clear.clear();
    Hash count;
    wire::Read(in, count);
    for (; count; --count) {
        Id slot;
        wire::Read(in, slot);
        clear.push_back(slot);
    }
    assign.clear();
    wire::Read(in, count);
    for (; count; --count) {
        Hash policy;
        Id slot;
        wire::Read(in, policy);
        wire::Read(in, slot);
        assign.emplace_back(policy, slot);
    }
}

// Linux XP2 RVA 0x2d21b20
void Message::Execute(const World& world) const {
    if (Hash(player) >= world.players.size()) return;
    auto& target = world.Get(player);
    auto& state = target.state;
    auto context = target.context;
    context.turn = world.turns.turn;
    const auto& signal = target.signal;
    const auto& report = target.report;
    bool changed = false;
    switch (command) {
    case Command::enact_policy:
        state.SlotPolicy(context, first, second, signal, report);
        changed = true;
        break;
    case Command::change_government:
        state.SetCurrentGovernment(context, first, signal, report);
        break;
    case Command::clear_policy_slot:
        state.ClearPolicySlot(first, signal, report);
        changed = true;
        break;
    case Command::multi_policy_change: {
        constexpr auto event = civics::Report::policies_changed;
        if (target.block) target.block(Hash(event), true);
        for (auto slot : clear) state.ClearPolicySlot(slot, signal, report);
        changed = !clear.empty();
        for (auto [policy, slot] : assign) {
            if (state.SlotPolicy(context, Id(policy), slot, signal, report)) changed = true;
        }
        if (target.block) target.block(Hash(event), false);
        if (report) report(event, -1);
        break;
    }
    }
    if (changed) state.SetPolicyChangeMade(true, world.turns.turn);
    if (world.turns.players[player].human) world.turns.UpdatePlayer(player, world.effects);
}

// Linux XP2 RVA 0x27ca960
bool Cache::RequestEnactPolicy(Hash value, Id slot) const {
    const auto& rules = world.Get(turn.owner).context.rules;
    const auto policy = rules.GetPolicyIndex(value);
    if (policy == -1 || !turn.IsTurnActive()) return false;
    broadcast(Message{turn.owner, Command::enact_policy, policy, slot});
    return true;
}

// Linux XP2 RVA 0x27ca9f0
bool Cache::RequestPolicyChanges(const std::vector<Id>& clear, const std::vector<SlotValuePair>& assign) const {
    if (!turn.IsTurnActive()) return false;
    broadcast(Message{turn.owner, Command::multi_policy_change, clear, assign});
    return true;
}

// Linux XP2 RVA 0x27caa70
bool Cache::RequestClearSlot(Id slot) const {
    if (!turn.IsTurnActive()) return false;
    broadcast(Message{turn.owner, Command::clear_policy_slot, slot, -1});
    return true;
}

// Linux XP2 RVA 0x27cad00
bool Cache::RequestChangeGovernment(Hash value) const {
    const auto& rules = world.Get(turn.owner).context.rules;
    const auto government = rules.GetGovernmentIndex(value);
    if (government == -1 || !turn.IsTurnActive()) return false;
    broadcast(Message{turn.owner, Command::change_government, government, -1});
    return true;
}

// Linux XP2 RVA 0x27ca7f0
bool Cache::IsPolicyObsolete(Hash value) const {
    const auto& target = world.Get(turn.owner);
    const auto id = target.context.rules.GetPolicyIndex(value);
    return id != -1 && target.state.IsPolicyObsolete(target.context, id);
}

// Linux XP2 RVA 0x27cab40
bool Cache::CanSlotPolicy(Hash value, Id slot) const {
    const auto& target = world.Get(turn.owner);
    const auto id = target.context.rules.GetPolicyIndex(value);
    return id != -1 && target.state.CanSlotPolicy(target.context, id, slot);
}

// Linux XP2 RVA 0x27cabf0
Id Cache::GetAnarchyTurns(Id government) const {
    const auto& target = world.Get(turn.owner);
    return target.state.GetAnarchyTurns(target.context.rules, government);
}

// Linux XP2 RVA 0x27cac20
Id Cache::GetAnarchyEndTurn() const {
    return world.Get(turn.owner).state.GetAnarchyEndTurn();
}

// Linux XP2 RVA 0x27cac80
bool Cache::CanChangeGovernment(Hash value) const {
    const auto& target = world.Get(turn.owner);
    const auto id = target.context.rules.GetGovernmentIndex(value);
    return id != -1 && target.state.CanChangeGovernment(target.context, id);
}

// Linux XP2 RVA 0x27cacd0
bool Cache::CanChangeGovernmentAtAll() const {
    const auto& target = world.Get(turn.owner);
    return target.state.CanChangeGovernmentAtAll(target.context);
}

// Linux XP2 RVA 0x27cae20
bool Cache::CanProgress(Id civic) const {
    if (civic == -1) return false;
    const auto& c = world.Get(turn.owner).context;
    return c.player.CanProgress(c.culture, civic);
}

// Linux XP2 RVA 0x27cae50
bool Cache::CivicCompletedThisTurn() const {
    return world.Get(turn.owner).context.player.CivicCompletedThisTurn();
}

// Linux XP2 RVA 0x27cae80
Id Cache::GetCivicCompletedThisTurn() const {
    return world.Get(turn.owner).context.player.GetCivicCompletedThisTurn();
}

// Linux XP2 RVA 0x27caeb0
bool Cache::CivicUnlocksGovernment(Id civic) const {
    const auto& target = world.Get(turn.owner);
    return target.state.CivicUnlocksGovernment(target.context.rules, civic);
}

// Linux XP2 RVA 0x27caee0
bool Cache::PolicyChangeMade() const {
    return world.Get(turn.owner).state.PolicyChangeMade(world.turns.turn);
}

// Linux XP2 RVA 0x27caf10
bool Cache::GovernmentChangeMade() const {
    return world.Get(turn.owner).state.GovernmentChangeMade(world.turns.turn);
}

// Linux XP2 RVA 0x27caf40
Id Cache::GetCostToUnlockPolicies() const {
    const auto& target = world.Get(turn.owner);
    auto context = target.context;
    context.turn = world.turns.turn;
    return target.state.GetCostToUnlockPolicies(context);
}

// Linux XP2 RVA 0x27caf70
bool Cache::GovernmentChangeConsidered() const {
    return world.Get(turn.owner).context.player.GovernmentChangeConsidered();
}

// Linux XP2 RVA 0x27cafa0
void Cache::SetGovernmentChangeConsidered(bool value) {
    const auto id = turn.owner;
    auto& turns = world.turns;
    world.Get(id).context.player.SetGovernmentChangeConsidered(value, [&] {
        turns.UpdateEndTurnBlockingState(id, world.effects);
    });
}

void Bind(messages::Manager& manager, const World& world) {
    manager.BindMessage<Message>(Message::type, messages::Codec{},
        [&world](const auto& message) { message.Execute(world); });
}

} // namespace c6::civics_commands

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Culture
// XP2 pending 0x27ca080
c6::civics_commands::Cache::Cache(GameCore::Cache::Player::Instance * pkPlayer) {
    /* XP2 assembly
    0x27ca080: push   rbx
    0x27ca081: mov    rbx,rdi
    0x27ca084: mov    QWORD PTR [rbx],rsi
    0x27ca087: lea    rdi,[rbx+0x8]
    0x27ca08b: call   1f36e40 <GameCore::Cache::Player::Culture::Values::Values()@plt>
    0x27ca090: xorps  xmm0,xmm0
    0x27ca093: movups XMMWORD PTR [rbx+0x148],xmm0
    0x27ca09a: mov    QWORD PTR [rbx+0x158],0x0
    0x27ca0a5: pop    rbx
    0x27ca0a6: ret
    */
    throw "TODO: reconstruct 0x27ca080";
}
// XP2 pending 0x27ca0b0
c6::civics_commands::Cache::~Cache() {
    /* XP2 assembly
    0x27ca0b0: push   rbx
    0x27ca0b1: mov    rbx,rdi
    0x27ca0b4: lea    rdi,[rbx+0x148]
    0x27ca0bb: call   1f5db40 <std::__1::__vector_base<int, std::__1::allocator<int> >::~__vector_base()@plt>
    0x27ca0c0: add    rbx,0x8
    0x27ca0c4: mov    rdi,rbx
    0x27ca0c7: pop    rbx
    0x27ca0c8: jmp    1e6a9e0 <GameCore::Cache::Player::Culture::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27ca0b0";
}
// XP2 pending 0x27ca0d0
void c6::civics_commands::Cache::Initialize(const GameCore::Player::Culture * pkCulture, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27ca0d0: xor    edx,edx
    0x27ca0d2: xor    ecx,ecx
    0x27ca0d4: jmp    1fa3c50 <GameCore::Cache::Player::Culture::Update(GameCore::Player::Culture const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27ca0d0";
}
// XP2 pending 0x27ca140
void c6::civics_commands::Cache::Uninitialize() {
    /* XP2 assembly
    0x27ca140: add    rdi,0xe0
    0x27ca147: jmp    1fb6d90 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::clear()@plt>
    */
    throw "TODO: reconstruct 0x27ca140";
}
// XP2 pending 0x27ca0e0
void c6::civics_commands::Cache::Update(const GameCore::Player::Culture * pkCulture, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27ca0e0: push   r15
    0x27ca0e2: push   r14
    0x27ca0e4: push   r12
    0x27ca0e6: push   rbx
    0x27ca0e7: push   rax
    0x27ca0e8: mov    r14,rsi
    0x27ca0eb: mov    rbx,rdi
    0x27ca0ee: test   ecx,ecx
    0x27ca0f0: je     27ca0fe
    0x27ca0f2: lea    rsi,[rbx+0x8]
    0x27ca0f6: mov    rdi,r14
    0x27ca0f9: call   1fa13a0 <GameCore::Cache::Player::Culture::Check(GameCore::Player::Culture const*, GameCore::Cache::Player::Culture::Values const&)@plt>
    0x27ca0fe: lea    rsi,[rbx+0x8]
    0x27ca102: mov    rdi,r14
    0x27ca105: call   1e85fc0 <GameCore::Cache::Player::Culture::Fill(GameCore::Player::Culture const*, GameCore::Cache::Player::Culture::Values&)@plt>
    0x27ca10a: lea    r15,[rbx+0x148]
    0x27ca111: sub    rbx,0xffffffffffffff80
    0x27ca115: mov    r12,rsp
    0x27ca118: mov    rdi,r12
    0x27ca11b: mov    rsi,rbx
    0x27ca11e: call   1f54110 <GameAttribute::Value() const@plt>
    0x27ca123: mov    rdi,r14
    0x27ca126: mov    rsi,r15
    0x27ca129: mov    rdx,r12
    0x27ca12c: call   1f134c0 <GameCore::Cache::Player::Culture::GetTurnsLeftForCivics(GameCore::Player::Culture const*, std::__1::vector<int, std::__1::allocator<int> >&, FixedPointT<8u>)@plt>
    0x27ca131: add    rsp,0x8
    0x27ca135: pop    rbx
    0x27ca136: pop    r12
    0x27ca138: pop    r14
    0x27ca13a: pop    r15
    0x27ca13c: ret
    */
    throw "TODO: reconstruct 0x27ca0e0";
}
// XP2 pending 0x27ca470
void c6::civics_commands::Cache::Update(const GameCore::Cache::PlayerCulture::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27ca470: push   r14
    0x27ca472: push   rbx
    0x27ca473: push   rax
    0x27ca474: mov    r14,rsi
    0x27ca477: mov    rbx,rdi
    0x27ca47a: lea    rsi,[r14+0x8]
    0x27ca47e: lea    rdi,[rbx+0x8]
    0x27ca482: call   1f9fd20 <GameCore::Cache::Player::Culture::Values::operator=(GameCore::Cache::Player::Culture::Values const&)@plt>
    0x27ca487: lea    rsi,[r14+0xe0]
    0x27ca48e: lea    rdi,[rbx+0xe0]
    0x27ca495: call   1f31f80 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    0x27ca49a: cmp    rbx,r14
    0x27ca49d: je     27ca4c3
    0x27ca49f: add    rbx,0x148
    0x27ca4a6: mov    rsi,QWORD PTR [r14+0x148]
    0x27ca4ad: mov    rdx,QWORD PTR [r14+0x150]
    0x27ca4b4: mov    rdi,rbx
    0x27ca4b7: add    rsp,0x8
    0x27ca4bb: pop    rbx
    0x27ca4bc: pop    r14
    0x27ca4be: jmp    1edaed0 <std::__1::enable_if<__is_forward_iterator<int*>::value&&is_constructible<int, std::__1::iterator_traits<int*>::reference>::value, void>::type std::__1::vector<int, std::__1::allocator<int> >::assign<int*>(int*, int*)@plt>
    0x27ca4c3: add    rsp,0x8
    0x27ca4c7: pop    rbx
    0x27ca4c8: pop    r14
    0x27ca4ca: ret
    */
    throw "TODO: reconstruct 0x27ca470";
}
// XP2 pending 0x27ca580
GameCore::FixedPoint c6::civics_commands::Cache::GetCultureYield() const {
    /* XP2 assembly
    0x27ca580: push   rbx
    0x27ca581: mov    rbx,rdi
    0x27ca584: sub    rsi,0xffffffffffffff80
    0x27ca588: call   1f54110 <GameAttribute::Value() const@plt>
    0x27ca58d: mov    rax,rbx
    0x27ca590: pop    rbx
    0x27ca591: ret
    */
    throw "TODO: reconstruct 0x27ca580";
}
// XP2 pending 0x27ca5a0
std::__1::string c6::civics_commands::Cache::GetCultureYieldToolTip() const {
    /* XP2 assembly
    0x27ca5a0: push   rbx
    0x27ca5a1: mov    rbx,rdi
    0x27ca5a4: sub    rsi,0xffffffffffffff80
    0x27ca5a8: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27ca5ad: mov    rax,rbx
    0x27ca5b0: pop    rbx
    0x27ca5b1: ret
    */
    throw "TODO: reconstruct 0x27ca5a0";
}
// XP2 pending 0x27ca5c0
GameCore::FixedPoint c6::civics_commands::Cache::GetLifetimeCulture() const {
    /* XP2 assembly
    0x27ca5c0: push   rbx
    0x27ca5c1: mov    rbx,rdi
    0x27ca5c4: add    rsi,0x118
    0x27ca5cb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27ca5d0: mov    rax,rbx
    0x27ca5d3: pop    rbx
    0x27ca5d4: ret
    */
    throw "TODO: reconstruct 0x27ca5c0";
}
// XP2 pending 0x27ca5e0
int c6::civics_commands::Cache::GetStaycationers() const {
    /* XP2 assembly
    0x27ca5e0: mov    eax,DWORD PTR [rdi+0x11c]
    0x27ca5e6: ret
    */
    throw "TODO: reconstruct 0x27ca5e0";
}
// XP2 pending 0x27ca5f0
int c6::civics_commands::Cache::GetTouristsTo() const {
    /* XP2 assembly
    0x27ca5f0: mov    eax,DWORD PTR [rdi+0x120]
    0x27ca5f6: ret
    */
    throw "TODO: reconstruct 0x27ca5f0";
}
// XP2 pending 0x27ca600
int c6::civics_commands::Cache::GetTouristsFrom(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ca600: push   rbx
    0x27ca601: mov    ebx,esi
    0x27ca603: mov    rdi,QWORD PTR [rdi]
    0x27ca606: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ca60b: mov    edi,eax
    0x27ca60d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ca612: mov    rdi,rax
    0x27ca615: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27ca61a: mov    rdi,rax
    0x27ca61d: mov    esi,ebx
    0x27ca61f: pop    rbx
    0x27ca620: jmp    1f637a0 <GameCore::Player::Culture::GetTouristsFrom(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27ca600";
}
// XP2 pending 0x27ca630
Localization::String c6::civics_commands::Cache::GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ca630: push   rbp
    0x27ca631: push   rbx
    0x27ca632: push   rax
    0x27ca633: mov    ebp,edx
    0x27ca635: mov    rbx,rdi
    0x27ca638: mov    rdi,QWORD PTR [rsi]
    0x27ca63b: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ca640: mov    edi,eax
    0x27ca642: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ca647: mov    rdi,rax
    0x27ca64a: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27ca64f: mov    rdi,rbx
    0x27ca652: mov    rsi,rax
    0x27ca655: mov    edx,ebp
    0x27ca657: call   1e87fb0 <GameCore::Player::Culture::GetTouristsFromTooltip(GameCore::PlayerTypes) const@plt>
    0x27ca65c: mov    rax,rbx
    0x27ca65f: add    rsp,0x8
    0x27ca663: pop    rbx
    0x27ca664: pop    rbp
    0x27ca665: ret
    */
    throw "TODO: reconstruct 0x27ca630";
}
// XP2 pending 0x27ca670
int c6::civics_commands::Cache::GetTurnsUntilDominant(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27ca670: push   rbx
    0x27ca671: mov    ebx,esi
    0x27ca673: mov    rdi,QWORD PTR [rdi]
    0x27ca676: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ca67b: mov    edi,eax
    0x27ca67d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ca682: mov    rdi,rax
    0x27ca685: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27ca68a: mov    rdi,rax
    0x27ca68d: mov    esi,ebx
    0x27ca68f: pop    rbx
    0x27ca690: jmp    1e5bcb0 <GameCore::Player::Culture::GetTurnsUntilDominant(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27ca670";
}
// XP2 pending 0x27ca6a0
int c6::civics_commands::Cache::GetTurnsUntilVictory() const {
    /* XP2 assembly
    0x27ca6a0: push   rax
    0x27ca6a1: mov    rdi,QWORD PTR [rdi]
    0x27ca6a4: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ca6a9: mov    edi,eax
    0x27ca6ab: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ca6b0: mov    rdi,rax
    0x27ca6b3: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27ca6b8: mov    rdi,rax
    0x27ca6bb: pop    rax
    0x27ca6bc: jmp    1ec8ff0 <GameCore::Player::Culture::GetTurnsUntilVictory() const@plt>
    */
    throw "TODO: reconstruct 0x27ca6a0";
}
// XP2 pending 0x27ca6d0
int c6::civics_commands::Cache::GetCurrentGovernment() const {
    /* XP2 assembly
    0x27ca6d0: mov    eax,DWORD PTR [rdi+0x124]
    0x27ca6d6: ret
    */
    throw "TODO: reconstruct 0x27ca6d0";
}
// XP2 pending 0x27ca6e0
bool c6::civics_commands::Cache::IsInAnarchy() const {
    /* XP2 assembly
    0x27ca6e0: mov    al,BYTE PTR [rdi+0x128]
    0x27ca6e6: ret
    */
    throw "TODO: reconstruct 0x27ca6e0";
}
// XP2 pending 0x27ca6f0
int c6::civics_commands::Cache::GetNumPolicySlots() const {
    /* XP2 assembly
    0x27ca6f0: mov    eax,DWORD PTR [rdi+0x12c]
    0x27ca6f6: ret
    */
    throw "TODO: reconstruct 0x27ca6f0";
}
// XP2 pending 0x27ca700
int c6::civics_commands::Cache::GetNumPolicySlotsOpen() const {
    /* XP2 assembly
    0x27ca700: mov    eax,DWORD PTR [rdi+0x130]
    0x27ca706: ret
    */
    throw "TODO: reconstruct 0x27ca700";
}
// XP2 pending 0x27ca710
int c6::civics_commands::Cache::GetNumPoliciesUnlocked() const {
    /* XP2 assembly
    0x27ca710: mov    eax,DWORD PTR [rdi+0x134]
    0x27ca716: ret
    */
    throw "TODO: reconstruct 0x27ca710";
}
// XP2 pending 0x27ca8e0
GameCore::GovernmentSlotTypes c6::civics_commands::Cache::GetSlotType(int iSlotIndex) const {
    /* XP2 assembly
    0x27ca8e0: push   rbp
    0x27ca8e1: push   rbx
    0x27ca8e2: push   rax
    0x27ca8e3: mov    ebp,esi
    0x27ca8e5: mov    rbx,rdi
    0x27ca8e8: add    rbx,0x100
    0x27ca8ef: mov    rdi,rbx
    0x27ca8f2: call   1f334d0 <Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27ca8f7: mov    ecx,eax
    0x27ca8f9: mov    eax,0xffffffff
    0x27ca8fe: cmp    ecx,ebp
    0x27ca900: jle    27ca90f
    0x27ca902: movsxd rsi,ebp
    0x27ca905: mov    rdi,rbx
    0x27ca908: call   1e38750 <Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27ca90d: mov    eax,DWORD PTR [rax]
    0x27ca90f: add    rsp,0x8
    0x27ca913: pop    rbx
    0x27ca914: pop    rbp
    0x27ca915: ret
    */
    throw "TODO: reconstruct 0x27ca8e0";
}
// XP2 pending 0x27ca920
GameCore::PolicyTypes c6::civics_commands::Cache::GetSlotPolicy(int iSlotIndex) const {
    /* XP2 assembly
    0x27ca920: push   rbp
    0x27ca921: push   rbx
    0x27ca922: push   rax
    0x27ca923: mov    ebp,esi
    0x27ca925: mov    rbx,rdi
    0x27ca928: add    rbx,0x100
    0x27ca92f: mov    rdi,rbx
    0x27ca932: call   1f334d0 <Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27ca937: mov    ecx,eax
    0x27ca939: mov    eax,0xffffffff
    0x27ca93e: cmp    ecx,ebp
    0x27ca940: jle    27ca950
    0x27ca942: movsxd rsi,ebp
    0x27ca945: mov    rdi,rbx
    0x27ca948: call   1e38750 <Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27ca94d: mov    eax,DWORD PTR [rax+0x4]
    0x27ca950: add    rsp,0x8
    0x27ca954: pop    rbx
    0x27ca955: pop    rbp
    0x27ca956: ret
    */
    throw "TODO: reconstruct 0x27ca920";
}
// XP2 pending 0x27ca720
bool c6::civics_commands::Cache::IsPolicyUnlocked(GameCore::HashID ePolicyHash) const {
    /* XP2 assembly
    0x27ca720: push   rbp
    0x27ca721: push   r14
    0x27ca723: push   rbx
    0x27ca724: mov    rbp,rdi
    0x27ca727: mov    edi,esi
    0x27ca729: call   1f305f0 <GameCore::PolicyTypes GameCore::Types::GetIndexT<GameCore::PolicyTypes>(GameCore::HashID)@plt>
    0x27ca72e: mov    ebx,eax
    0x27ca730: cmp    ebx,0xffffffff
    0x27ca733: je     27ca76f
    0x27ca735: mov    rdi,QWORD PTR [rbp+0x0]
    0x27ca739: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ca73e: mov    edi,eax
    0x27ca740: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ca745: mov    rdi,rax
    0x27ca748: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27ca74d: mov    r14,rax
    0x27ca750: mov    rdi,r14
    0x27ca753: mov    esi,ebx
    0x27ca755: call   1e87a10 <GameCore::Player::Culture::DoesLockExist(GameCore::PolicyTypes) const@plt>
    0x27ca75a: mov    bpl,0x1
    0x27ca75d: test   al,al
    0x27ca75f: je     27ca771
    0x27ca761: mov    rdi,r14
    0x27ca764: mov    esi,ebx
    0x27ca766: call   1fb9250 <GameCore::Player::Culture::IsPolicyUnlocked(GameCore::PolicyTypes) const@plt>
    0x27ca76b: test   al,al
    0x27ca76d: jne    27ca771
    0x27ca76f: xor    ebp,ebp
    0x27ca771: mov    eax,ebp
    0x27ca773: pop    rbx
    0x27ca774: pop    r14
    0x27ca776: pop    rbp
    0x27ca777: ret
    */
    throw "TODO: reconstruct 0x27ca720";
}
// XP2 pending 0x27ca780
bool c6::civics_commands::Cache::CanPolicyBeSlotted(GameCore::HashID ePolicyHash) const {
    /* XP2 assembly
    0x27ca780: push   rbp
    0x27ca781: push   r14
    0x27ca783: push   rbx
    0x27ca784: mov    rbp,rdi
    0x27ca787: mov    edi,esi
    0x27ca789: call   1f305f0 <GameCore::PolicyTypes GameCore::Types::GetIndexT<GameCore::PolicyTypes>(GameCore::HashID)@plt>
    0x27ca78e: mov    ebx,eax
    0x27ca790: cmp    ebx,0xffffffff
    0x27ca793: je     27ca7d9
    0x27ca795: mov    rdi,QWORD PTR [rbp+0x0]
    0x27ca799: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ca79e: mov    edi,eax
    0x27ca7a0: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ca7a5: mov    rdi,rax
    0x27ca7a8: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27ca7ad: mov    rbp,rax
    0x27ca7b0: mov    rdi,rbp
    0x27ca7b3: mov    esi,ebx
    0x27ca7b5: call   1e87a10 <GameCore::Player::Culture::DoesLockExist(GameCore::PolicyTypes) const@plt>
    0x27ca7ba: mov    r14b,0x1
    0x27ca7bd: test   al,al
    0x27ca7bf: je     27ca7dc
    0x27ca7c1: mov    rdi,rbp
    0x27ca7c4: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x27ca7c9: mov    rdi,rbp
    0x27ca7cc: mov    esi,ebx
    0x27ca7ce: mov    edx,eax
    0x27ca7d0: call   1ed3e20 <GameCore::Player::Culture::CanPolicyBeSlotted(GameCore::PolicyTypes, GameCore::GovernmentTypes) const@plt>
    0x27ca7d5: test   al,al
    0x27ca7d7: jne    27ca7dc
    0x27ca7d9: xor    r14d,r14d
    0x27ca7dc: mov    eax,r14d
    0x27ca7df: pop    rbx
    0x27ca7e0: pop    r14
    0x27ca7e2: pop    rbp
    0x27ca7e3: ret
    */
    throw "TODO: reconstruct 0x27ca780";
}
// XP2 pending 0x27ca840
bool c6::civics_commands::Cache::IsPolicyActive(GameCore::HashID ePolicyHash) const {
    /* XP2 assembly
    0x27ca840: push   r14
    0x27ca842: push   rbx
    0x27ca843: push   rax
    0x27ca844: mov    r14,rdi
    0x27ca847: mov    edi,esi
    0x27ca849: call   1f305f0 <GameCore::PolicyTypes GameCore::Types::GetIndexT<GameCore::PolicyTypes>(GameCore::HashID)@plt>
    0x27ca84e: mov    ebx,eax
    0x27ca850: cmp    ebx,0xffffffff
    0x27ca853: je     27ca87e
    0x27ca855: mov    rdi,QWORD PTR [r14]
    0x27ca858: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ca85d: mov    edi,eax
    0x27ca85f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ca864: mov    rdi,rax
    0x27ca867: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27ca86c: mov    rdi,rax
    0x27ca86f: mov    esi,ebx
    0x27ca871: call   1fb8b60 <GameCore::Player::Culture::IsPolicyActive(GameCore::PolicyTypes) const@plt>
    0x27ca876: mov    ecx,eax
    0x27ca878: mov    al,0x1
    0x27ca87a: test   cl,cl
    0x27ca87c: jne    27ca880
    0x27ca87e: xor    eax,eax
    0x27ca880: add    rsp,0x8
    0x27ca884: pop    rbx
    0x27ca885: pop    r14
    0x27ca887: ret
    */
    throw "TODO: reconstruct 0x27ca840";
}
// XP2 pending 0x27ca890
bool c6::civics_commands::Cache::IsPolicyBanned(GameCore::HashID ePolicyHash) const {
    /* XP2 assembly
    0x27ca890: push   r14
    0x27ca892: push   rbx
    0x27ca893: push   rax
    0x27ca894: mov    r14,rdi
    0x27ca897: mov    edi,esi
    0x27ca899: call   1f305f0 <GameCore::PolicyTypes GameCore::Types::GetIndexT<GameCore::PolicyTypes>(GameCore::HashID)@plt>
    0x27ca89e: mov    ebx,eax
    0x27ca8a0: cmp    ebx,0xffffffff
    0x27ca8a3: je     27ca8ce
    0x27ca8a5: mov    rdi,QWORD PTR [r14]
    0x27ca8a8: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27ca8ad: mov    edi,eax
    0x27ca8af: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27ca8b4: mov    rdi,rax
    0x27ca8b7: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27ca8bc: mov    rdi,rax
    0x27ca8bf: mov    esi,ebx
    0x27ca8c1: call   1e5c3f0 <GameCore::Player::Culture::IsPolicyBanned(GameCore::PolicyTypes) const@plt>
    0x27ca8c6: mov    ecx,eax
    0x27ca8c8: mov    al,0x1
    0x27ca8ca: test   cl,cl
    0x27ca8cc: jne    27ca8d0
    0x27ca8ce: xor    eax,eax
    0x27ca8d0: add    rsp,0x8
    0x27ca8d4: pop    rbx
    0x27ca8d5: pop    r14
    0x27ca8d7: ret
    */
    throw "TODO: reconstruct 0x27ca890";
}
// XP2 pending 0x27caaf0
int c6::civics_commands::Cache::GetEnactPolicyCost(GameCore::HashID ePolicyHash) const {
    /* XP2 assembly
    0x27caaf0: push   r14
    0x27caaf2: push   rbx
    0x27caaf3: push   rax
    0x27caaf4: mov    r14,rdi
    0x27caaf7: mov    edi,esi
    0x27caaf9: call   1f305f0 <GameCore::PolicyTypes GameCore::Types::GetIndexT<GameCore::PolicyTypes>(GameCore::HashID)@plt>
    0x27caafe: mov    ebx,eax
    0x27cab00: cmp    ebx,0xffffffff
    0x27cab03: je     27cab2d
    0x27cab05: mov    rdi,QWORD PTR [r14]
    0x27cab08: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cab0d: mov    edi,eax
    0x27cab0f: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cab14: mov    rdi,rax
    0x27cab17: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27cab1c: mov    rdi,rax
    0x27cab1f: mov    esi,ebx
    0x27cab21: add    rsp,0x8
    0x27cab25: pop    rbx
    0x27cab26: pop    r14
    0x27cab28: jmp    1eb1c30 <GameCore::Player::Culture::GetEnactPolicyCost(GameCore::PolicyTypes) const@plt>
    0x27cab2d: xor    eax,eax
    0x27cab2f: add    rsp,0x8
    0x27cab33: pop    rbx
    0x27cab34: pop    r14
    0x27cab36: ret
    */
    throw "TODO: reconstruct 0x27caaf0";
}
// XP2 pending 0x27cab90
bool c6::civics_commands::Cache::IsGovernmentUnlocked(GameCore::HashID governmentHash) const {
    /* XP2 assembly
    0x27cab90: push   rbp
    0x27cab91: push   r14
    0x27cab93: push   rbx
    0x27cab94: mov    rbp,rdi
    0x27cab97: mov    edi,esi
    0x27cab99: call   1e0f180 <GameCore::GovernmentTypes GameCore::Types::GetIndexT<GameCore::GovernmentTypes>(GameCore::HashID)@plt>
    0x27cab9e: mov    ebx,eax
    0x27caba0: cmp    ebx,0xffffffff
    0x27caba3: je     27cabdf
    0x27caba5: mov    rdi,QWORD PTR [rbp+0x0]
    0x27caba9: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cabae: mov    edi,eax
    0x27cabb0: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cabb5: mov    rdi,rax
    0x27cabb8: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27cabbd: mov    r14,rax
    0x27cabc0: mov    rdi,r14
    0x27cabc3: mov    esi,ebx
    0x27cabc5: call   1e996a0 <GameCore::Player::Culture::DoesLockExist(GameCore::GovernmentTypes) const@plt>
    0x27cabca: mov    bpl,0x1
    0x27cabcd: test   al,al
    0x27cabcf: je     27cabe1
    0x27cabd1: mov    rdi,r14
    0x27cabd4: mov    esi,ebx
    0x27cabd6: call   1fb9028 <GameCore::Player::Culture::IsGovernmentUnlocked(GameCore::GovernmentTypes) const@plt>
    0x27cabdb: test   al,al
    0x27cabdd: jne    27cabe1
    0x27cabdf: xor    ebp,ebp
    0x27cabe1: mov    eax,ebp
    0x27cabe3: pop    rbx
    0x27cabe4: pop    r14
    0x27cabe6: pop    rbp
    0x27cabe7: ret
    */
    throw "TODO: reconstruct 0x27cab90";
}
// XP2 pending 0x27cac50
int c6::civics_commands::Cache::GetPolicyToUnlock(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x27cac50: push   rbx
    0x27cac51: mov    ebx,esi
    0x27cac53: mov    rdi,QWORD PTR [rdi]
    0x27cac56: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cac5b: mov    edi,eax
    0x27cac5d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cac62: mov    rdi,rax
    0x27cac65: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27cac6a: mov    rdi,rax
    0x27cac6d: mov    esi,ebx
    0x27cac6f: pop    rbx
    0x27cac70: jmp    1fb8c78 <GameCore::Player::Culture::GetPolicyToUnlock(GameCore::BuildingTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27cac50";
}
// XP2 pending 0x27cada0
int c6::civics_commands::Cache::GetProgressingCivic() const {
    /* XP2 assembly
    0x27cada0: mov    eax,DWORD PTR [rdi+0x138]
    0x27cada6: ret
    */
    throw "TODO: reconstruct 0x27cada0";
}
// XP2 pending 0x27a1050
int c6::civics_commands::Cache::GetTurnsLeft() const {
    /* XP2 assembly
    0x27a1050: mov    eax,DWORD PTR [rdi+0x13c]
    0x27a1056: ret
    */
    throw "TODO: reconstruct 0x27a1050";
}
// XP2 pending 0x27cadb0
int c6::civics_commands::Cache::GetTurnsLeft(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x27cadb0: mov    eax,0xffffffff
    0x27cadb5: test   esi,esi
    0x27cadb7: js     27caddc
    0x27cadb9: mov    rcx,QWORD PTR [rdi+0x150]
    0x27cadc0: sub    rcx,QWORD PTR [rdi+0x148]
    0x27cadc7: shr    rcx,0x2
    0x27cadcb: cmp    ecx,esi
    0x27cadcd: jle    27caddc
    0x27cadcf: movsxd rax,esi
    0x27cadd2: mov    rcx,QWORD PTR [rdi+0x148]
    0x27cadd9: mov    eax,DWORD PTR [rcx+rax*4]
    0x27caddc: ret
    */
    throw "TODO: reconstruct 0x27cadb0";
}
// XP2 pending 0x27a1470
GameCore::FixedPoint c6::civics_commands::Cache::GetCulturalProgress(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x27a1470: push   rbp
    0x27a1471: push   r14
    0x27a1473: push   rbx
    0x27a1474: mov    ebp,edx
    0x27a1476: mov    rbx,rsi
    0x27a1479: mov    r14,rdi
    0x27a147c: add    rbx,0x68
    0x27a1480: mov    rdi,rbx
    0x27a1483: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a1488: cmp    eax,ebp
    0x27a148a: jbe    27a14a4
    0x27a148c: movsxd rsi,ebp
    0x27a148f: mov    rdi,rbx
    0x27a1492: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27a1497: mov    rdi,r14
    0x27a149a: mov    rsi,rax
    0x27a149d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27a14a2: jmp    27a14b1
    0x27a14a4: mov    esi,0xffffffff
    0x27a14a9: mov    rdi,r14
    0x27a14ac: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27a14b1: mov    rax,r14
    0x27a14b4: pop    rbx
    0x27a14b5: pop    r14
    0x27a14b7: pop    rbp
    0x27a14b8: ret
    */
    throw "TODO: reconstruct 0x27a1470";
}
// XP2 pending 0x27a1070
bool c6::civics_commands::Cache::HasCivic(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x27a1070: push   rbp
    0x27a1071: push   rbx
    0x27a1072: push   rax
    0x27a1073: mov    ebp,esi
    0x27a1075: mov    rbx,rdi
    0x27a1078: add    rbx,0x8
    0x27a107c: mov    rdi,rbx
    0x27a107f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a1084: cmp    eax,ebp
    0x27a1086: jbe    27a109b
    0x27a1088: movsxd rsi,ebp
    0x27a108b: mov    rdi,rbx
    0x27a108e: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27a1093: cmp    BYTE PTR [rax],0x0
    0x27a1096: setne  al
    0x27a1099: jmp    27a109d
    0x27a109b: xor    eax,eax
    0x27a109d: add    rsp,0x8
    0x27a10a1: pop    rbx
    0x27a10a2: pop    rbp
    0x27a10a3: ret
    */
    throw "TODO: reconstruct 0x27a1070";
}
// XP2 pending 0x27a18b0
bool c6::civics_commands::Cache::IsCivicRevealed(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x27a18b0: push   rbp
    0x27a18b1: push   rbx
    0x27a18b2: push   rax
    0x27a18b3: mov    ebp,esi
    0x27a18b5: mov    rbx,rdi
    0x27a18b8: add    rbx,0x20
    0x27a18bc: mov    rdi,rbx
    0x27a18bf: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a18c4: cmp    eax,ebp
    0x27a18c6: jbe    27a18db
    0x27a18c8: movsxd rsi,ebp
    0x27a18cb: mov    rdi,rbx
    0x27a18ce: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27a18d3: cmp    BYTE PTR [rax],0x0
    0x27a18d6: setne  al
    0x27a18d9: jmp    27a18dd
    0x27a18db: xor    eax,eax
    0x27a18dd: add    rsp,0x8
    0x27a18e1: pop    rbx
    0x27a18e2: pop    rbp
    0x27a18e3: ret
    */
    throw "TODO: reconstruct 0x27a18b0";
}
// XP2 pending 0x27cade0
int c6::civics_commands::Cache::GetCultureCost(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x27cade0: push   rbx
    0x27cade1: mov    ebx,esi
    0x27cade3: cmp    ebx,0xffffffff
    0x27cade6: je     27cae0a
    0x27cade8: mov    rdi,QWORD PTR [rdi]
    0x27cadeb: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cadf0: mov    edi,eax
    0x27cadf2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cadf7: mov    rdi,rax
    0x27cadfa: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27cadff: mov    rdi,rax
    0x27cae02: mov    esi,ebx
    0x27cae04: pop    rbx
    0x27cae05: jmp    1fb8ec8 <GameCore::Player::Culture::GetCultureCost(GameCore::CivicTypes) const@plt>
    0x27cae0a: mov    eax,0xffffffff
    0x27cae0f: pop    rbx
    0x27cae10: ret
    */
    throw "TODO: reconstruct 0x27cade0";
}
// XP2 pending 0x27a1530
bool c6::civics_commands::Cache::CanTriggerBoost(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x27a1530: push   rbp
    0x27a1531: push   rbx
    0x27a1532: push   rax
    0x27a1533: mov    ebp,esi
    0x27a1535: mov    rbx,rdi
    0x27a1538: lea    rdi,[rbx+0x38]
    0x27a153c: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a1541: cmp    eax,ebp
    0x27a1543: jbe    27a155c
    0x27a1545: add    rbx,0x50
    0x27a1549: movsxd rsi,ebp
    0x27a154c: mov    rdi,rbx
    0x27a154f: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27a1554: cmp    BYTE PTR [rax],0x0
    0x27a1557: setne  al
    0x27a155a: jmp    27a155e
    0x27a155c: xor    eax,eax
    0x27a155e: add    rsp,0x8
    0x27a1562: pop    rbx
    0x27a1563: pop    rbp
    0x27a1564: ret
    */
    throw "TODO: reconstruct 0x27a1530";
}
// XP2 pending 0x27a15e0
bool c6::civics_commands::Cache::HasBoostBeenTriggered(GameCore::TechTypes eCivic) const {
    /* XP2 assembly
    0x27a15e0: push   rbp
    0x27a15e1: push   rbx
    0x27a15e2: push   rax
    0x27a15e3: mov    ebp,esi
    0x27a15e5: mov    rbx,rdi
    0x27a15e8: add    rbx,0x38
    0x27a15ec: mov    rdi,rbx
    0x27a15ef: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27a15f4: cmp    eax,ebp
    0x27a15f6: jbe    27a160b
    0x27a15f8: movsxd rsi,ebp
    0x27a15fb: mov    rdi,rbx
    0x27a15fe: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27a1603: cmp    BYTE PTR [rax],0x0
    0x27a1606: setne  al
    0x27a1609: jmp    27a160d
    0x27a160b: xor    eax,eax
    0x27a160d: add    rsp,0x8
    0x27a1611: pop    rbx
    0x27a1612: pop    rbp
    0x27a1613: ret
    */
    throw "TODO: reconstruct 0x27a15e0";
}
// XP2 pending 0x27cafd0
int c6::civics_commands::Cache::GetFlatBonus(GameCore::GovernmentBonusTypes eBonus) const {
    /* XP2 assembly
    0x27cafd0: push   rbx
    0x27cafd1: mov    ebx,esi
    0x27cafd3: mov    rdi,QWORD PTR [rdi]
    0x27cafd6: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cafdb: mov    edi,eax
    0x27cafdd: call   1ebe2e0 <GameCore::Player::Bonuses::Get(GameCore::PlayerTypes)@plt>
    0x27cafe2: mov    rdi,rax
    0x27cafe5: mov    esi,ebx
    0x27cafe7: pop    rbx
    0x27cafe8: jmp    1ee5df0 <GameCore::Player::Bonuses::GetFlatBonus(GameCore::GovernmentBonusTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27cafd0";
}
// XP2 pending 0x27caff0
int c6::civics_commands::Cache::GetIncrementingBonus(GameCore::GovernmentBonusTypes eBonus) const {
    /* XP2 assembly
    0x27caff0: xor    eax,eax
    0x27caff2: ret
    */
    throw "TODO: reconstruct 0x27caff0";
}
// XP2 pending 0x27cb000
int c6::civics_commands::Cache::GetIncrementingBonusInterval(GameCore::GovernmentBonusTypes eBonus) const {
    /* XP2 assembly
    0x27cb000: mov    eax,0x1
    0x27cb005: ret
    */
    throw "TODO: reconstruct 0x27cb000";
}
// XP2 pending 0x27cb010
int c6::civics_commands::Cache::GetIncrementingBonusIncrement(GameCore::GovernmentBonusTypes eBonus) const {
    /* XP2 assembly
    0x27cb010: xor    eax,eax
    0x27cb012: ret
    */
    throw "TODO: reconstruct 0x27cb010";
}
// XP2 pending 0x27cb020
int c6::civics_commands::Cache::GetIncrementingBonusTurnsUntilNext(GameCore::GovernmentBonusTypes eBonus) const {
    /* XP2 assembly
    0x27cb020: mov    eax,0x1
    0x27cb025: ret
    */
    throw "TODO: reconstruct 0x27cb020";
}
// XP2 pending 0x27a12e0
int c6::civics_commands::Cache::GetExtraTradeRouteTourismModifier() const {
    /* XP2 assembly
    0x27a12e0: mov    eax,DWORD PTR [rdi+0x140]
    0x27a12e6: ret
    */
    throw "TODO: reconstruct 0x27a12e0";
}
// XP2 pending 0x27cb030
bool c6::civics_commands::Cache::DoesLockExist(GameCore::PolicyTypes ePolicy) const {
    /* XP2 assembly
    0x27cb030: mov    al,0x1
    0x27cb032: ret
    */
    throw "TODO: reconstruct 0x27cb030";
}
// XP2 pending 0x27cb040
bool c6::civics_commands::Cache::DoesLockExist(GameCore::GovernmentTypes eGovernment) const {
    /* XP2 assembly
    0x27cb040: mov    al,0x1
    0x27cb042: ret
    */
    throw "TODO: reconstruct 0x27cb040";
}
// XP2 pending 0x27cb050
int c6::civics_commands::Cache::GetTouristsAt(int iPlotIndex) const {
    /* XP2 assembly
    0x27cb050: push   rbx
    0x27cb051: mov    ebx,esi
    0x27cb053: mov    rdi,QWORD PTR [rdi]
    0x27cb056: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cb05b: mov    edi,eax
    0x27cb05d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cb062: mov    rdi,rax
    0x27cb065: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27cb06a: mov    rdi,rax
    0x27cb06d: mov    esi,ebx
    0x27cb06f: pop    rbx
    0x27cb070: jmp    1f7dc30 <GameCore::Player::Culture::GetTouristsAt(int) const@plt>
    */
    throw "TODO: reconstruct 0x27cb050";
}
// XP2 pending 0x27cb080
Localization::String c6::civics_commands::Cache::GetTourismTooltipAt(int iPlotIndex) const {
    /* XP2 assembly
    0x27cb080: push   rbp
    0x27cb081: push   rbx
    0x27cb082: push   rax
    0x27cb083: mov    ebp,edx
    0x27cb085: mov    rbx,rdi
    0x27cb088: mov    rdi,QWORD PTR [rsi]
    0x27cb08b: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cb090: mov    edi,eax
    0x27cb092: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cb097: mov    rdi,rax
    0x27cb09a: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27cb09f: mov    rdi,rbx
    0x27cb0a2: mov    rsi,rax
    0x27cb0a5: mov    edx,ebp
    0x27cb0a7: call   1eb5f40 <GameCore::Player::Culture::GetTourismTooltipAt(int) const@plt>
    0x27cb0ac: mov    rax,rbx
    0x27cb0af: add    rsp,0x8
    0x27cb0b3: pop    rbx
    0x27cb0b4: pop    rbp
    0x27cb0b5: ret
    */
    throw "TODO: reconstruct 0x27cb080";
}
// XP2 pending 0x27cb0c0
int c6::civics_commands::Cache::GetTourismAt(int iPlotIndex) const {
    /* XP2 assembly
    0x27cb0c0: push   rbx
    0x27cb0c1: mov    ebx,esi
    0x27cb0c3: mov    rdi,QWORD PTR [rdi]
    0x27cb0c6: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cb0cb: mov    edi,eax
    0x27cb0cd: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cb0d2: mov    rdi,rax
    0x27cb0d5: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27cb0da: xor    edx,edx
    0x27cb0dc: mov    rdi,rax
    0x27cb0df: mov    esi,ebx
    0x27cb0e1: pop    rbx
    0x27cb0e2: jmp    1f40fe0 <GameCore::Player::Culture::GetTourismAt(int, Localization::String*) const@plt>
    */
    throw "TODO: reconstruct 0x27cb0c0";
}
// XP2 pending 0x27cb0f0
bool c6::civics_commands::Cache::IsDominantOver(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27cb0f0: push   rbx
    0x27cb0f1: mov    ebx,esi
    0x27cb0f3: mov    rdi,QWORD PTR [rdi]
    0x27cb0f6: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cb0fb: mov    edi,eax
    0x27cb0fd: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cb102: mov    rdi,rax
    0x27cb105: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27cb10a: mov    rdi,rax
    0x27cb10d: mov    esi,ebx
    0x27cb10f: pop    rbx
    0x27cb110: jmp    1fb9750 <GameCore::Player::Culture::IsDominantOver(GameCore::PlayerTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27cb0f0";
}
// XP2 pending 0x27cb120
GameCore::BuildingTypes c6::civics_commands::Cache::GetAutoThemedBuilding() const {
    /* XP2 assembly
    0x27cb120: push   rax
    0x27cb121: mov    rdi,QWORD PTR [rdi]
    0x27cb124: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cb129: mov    edi,eax
    0x27cb12b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cb130: mov    rdi,rax
    0x27cb133: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27cb138: mov    rdi,rax
    0x27cb13b: pop    rax
    0x27cb13c: jmp    1f40ac0 <GameCore::Player::Culture::GetAutoThemedBuilding() const@plt>
    */
    throw "TODO: reconstruct 0x27cb120";
}
// XP2 pending 0x27cb150
bool c6::civics_commands::Cache::IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x27cb150: push   rbx
    0x27cb151: mov    ebx,esi
    0x27cb153: mov    rdi,QWORD PTR [rdi]
    0x27cb156: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cb15b: mov    edi,eax
    0x27cb15d: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cb162: mov    rdi,rax
    0x27cb165: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27cb16a: mov    rdi,rax
    0x27cb16d: mov    esi,ebx
    0x27cb16f: pop    rbx
    0x27cb170: jmp    1f51ef0 <GameCore::Player::Culture::IsEverAutoThemable(GameCore::BuildingTypes) const@plt>
    */
    throw "TODO: reconstruct 0x27cb150";
}
// XP2 pending 0x27a10b0
const GameCore::Analysis::Civic::CivicPath & c6::civics_commands::Cache::GetResearchQueue() const {
    /* XP2 assembly
    0x27a10b0: lea    rax,[rdi+0xe0]
    0x27a10b7: ret
    */
    throw "TODO: reconstruct 0x27a10b0";
}
// XP2 pending 0x27cb180
void c6::civics_commands::Cache::GetGreatWorksInCity(uint cityID, GameCore::Player::Culture::GreatWorkList & kList) {
    /* XP2 assembly
    0x27cb180: push   rbp
    0x27cb181: push   rbx
    0x27cb182: push   rax
    0x27cb183: mov    rbx,rdx
    0x27cb186: mov    ebp,esi
    0x27cb188: mov    rdi,QWORD PTR [rdi]
    0x27cb18b: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27cb190: mov    edi,eax
    0x27cb192: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27cb197: mov    rdi,rax
    0x27cb19a: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27cb19f: mov    rdi,rax
    0x27cb1a2: mov    esi,ebp
    0x27cb1a4: mov    rdx,rbx
    0x27cb1a7: add    rsp,0x8
    0x27cb1ab: pop    rbx
    0x27cb1ac: pop    rbp
    0x27cb1ad: jmp    1f06f20 <GameCore::Player::Culture::GetGreatWorksInCity(unsigned int, Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    */
    throw "TODO: reconstruct 0x27cb180";
}
// XP2 pending 0x27ca4d0
void c6::civics_commands::Cache::Fill(const GameCore::Player::Culture * pkCulture, GameCore::PlayerCulture::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x27ca4d0: push   r15
    0x27ca4d2: push   r14
    0x27ca4d4: push   rbx
    0x27ca4d5: sub    rsp,0x10
    0x27ca4d9: mov    r14,rsi
    0x27ca4dc: mov    rbx,rdi
    0x27ca4df: lea    r15,[rsp+0x8]
    0x27ca4e4: mov    rdi,r15
    0x27ca4e7: mov    rsi,rbx
    0x27ca4ea: call   1e9f690 <GameCore::Player::Culture::GetLifetimeCulture() const@plt>
    0x27ca4ef: mov    rdi,r14
    0x27ca4f2: mov    rsi,r15
    0x27ca4f5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x27ca4fa: mov    rdi,rbx
    0x27ca4fd: call   1e03a10 <GameCore::Player::Culture::GetStaycationers() const@plt>
    0x27ca502: mov    DWORD PTR [r14+0x4],eax
    0x27ca506: mov    rdi,rbx
    0x27ca509: call   1e893e0 <GameCore::Player::Culture::GetTouristsTo() const@plt>
    0x27ca50e: mov    DWORD PTR [r14+0x8],eax
    0x27ca512: mov    rdi,rbx
    0x27ca515: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x27ca51a: mov    DWORD PTR [r14+0xc],eax
    0x27ca51e: mov    rdi,rbx
    0x27ca521: call   1e2f390 <GameCore::Player::Culture::IsInAnarchy() const@plt>
    0x27ca526: mov    BYTE PTR [r14+0x10],al
    0x27ca52a: mov    rdi,rbx
    0x27ca52d: call   1fb89b0 <GameCore::Player::Culture::GetNumPolicySlots() const@plt>
    0x27ca532: mov    DWORD PTR [r14+0x14],eax
    0x27ca536: mov    rdi,rbx
    0x27ca539: call   1e8e350 <GameCore::Player::Culture::GetNumPolicySlotsOpen() const@plt>
    0x27ca53e: mov    DWORD PTR [r14+0x18],eax
    0x27ca542: mov    rdi,rbx
    0x27ca545: call   1eab650 <GameCore::Player::Culture::GetNumPoliciesUnlocked() const@plt>
    0x27ca54a: mov    DWORD PTR [r14+0x1c],eax
    0x27ca54e: mov    rdi,rbx
    0x27ca551: call   1fb8a68 <GameCore::Player::Culture::GetProgressingCivic() const@plt>
    0x27ca556: mov    DWORD PTR [r14+0x20],eax
    0x27ca55a: mov    rdi,rbx
    0x27ca55d: call   1fb90e8 <GameCore::Player::Culture::GetTurnsLeftOnCurrentCivic() const@plt>
    0x27ca562: mov    DWORD PTR [r14+0x24],eax
    0x27ca566: mov    rdi,rbx
    0x27ca569: call   1f82e10 <GameCore::Player::Culture::GetExtraTradeRouteTourismModifier() const@plt>
    0x27ca56e: mov    DWORD PTR [r14+0x28],eax
    0x27ca572: add    rsp,0x10
    0x27ca576: pop    rbx
    0x27ca577: pop    r14
    0x27ca579: pop    r15
    0x27ca57b: ret
    */
    throw "TODO: reconstruct 0x27ca4d0";
}
// XP2 pending 0x27ca1f0
void c6::civics_commands::Cache::Fill(const GameCore::Player::Culture * pkCulture, c6::civics_commands::Cache::Values & kValues) {
    /* XP2 assembly
    0x27ca1f0: push   rbp
    0x27ca1f1: push   r15
    0x27ca1f3: push   r14
    0x27ca1f5: push   r13
    0x27ca1f7: push   r12
    0x27ca1f9: push   rbx
    0x27ca1fa: sub    rsp,0x68
    0x27ca1fe: mov    r14,rsi
    0x27ca201: mov    r15,rdi
    0x27ca204: lea    rsi,[r14+0x110]
    0x27ca20b: call   1f3a140 <GameCore::Cache::Player::Culture::Fill(GameCore::Player::Culture const*, GameCore::PlayerCulture::Reflection::Variants1*)@plt>
    0x27ca210: mov    rdi,r15
    0x27ca213: call   1ed33e0 <GameCore::Player::Culture::GetCivicQueue() const@plt>
    0x27ca218: mov    rdi,rax
    0x27ca21b: call   1e8fb20 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::GetSize() const@plt>
    0x27ca220: mov    ebp,eax
    0x27ca222: lea    rbx,[r14+0xd8]
    0x27ca229: mov    rdi,rbx
    0x27ca22c: mov    esi,ebp
    0x27ca22e: call   1f330b0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::resize(unsigned int)@plt>
    0x27ca233: mov    rdi,rbx
    0x27ca236: call   1e1f6e0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::data()@plt>
    0x27ca23b: mov    rbx,rax
    0x27ca23e: mov    rdi,r15
    0x27ca241: call   1ed33e0 <GameCore::Player::Culture::GetCivicQueue() const@plt>
    0x27ca246: mov    rdi,rax
    0x27ca249: call   1e9f7f0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Front() const@plt>
    0x27ca24e: mov    edx,ebp
    0x27ca250: shl    rdx,0x2
    0x27ca254: mov    rdi,rbx
    0x27ca257: mov    rsi,rax
    0x27ca25a: call   1e25e30 <memcpy@plt>
    0x27ca25f: mov    ebx,DWORD PTR [r15+0x3d8]
    0x27ca266: mov    rdi,r14
    0x27ca269: mov    rsi,rbx
    0x27ca26c: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27ca271: mov    rdi,r14
    0x27ca274: call   1efab60 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27ca279: mov    rbp,rax
    0x27ca27c: lea    rdi,[r15+0x360]
    0x27ca283: call   1f02b50 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x27ca288: mov    rdi,rbp
    0x27ca28b: mov    rsi,rax
    0x27ca28e: mov    rdx,rbx
    0x27ca291: call   1e25e30 <memcpy@plt>
    0x27ca296: mov    r13d,DWORD PTR [r15+0x3d8]
    0x27ca29d: lea    r12,[r14+0x18]
    0x27ca2a1: mov    rdi,r12
    0x27ca2a4: mov    rsi,r13
    0x27ca2a7: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27ca2ac: test   r13,r13
    0x27ca2af: je     27ca2e3
    0x27ca2b1: xor    ebx,ebx
    0x27ca2b3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27ca2c0: mov    rdi,r15
    0x27ca2c3: mov    esi,ebx
    0x27ca2c5: call   1eb1680 <GameCore::Player::Culture::IsCivicRevealed(GameCore::CivicTypes) const@plt>
    0x27ca2ca: mov    ebp,eax
    0x27ca2cc: mov    rdi,r12
    0x27ca2cf: mov    rsi,rbx
    0x27ca2d2: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27ca2d7: mov    BYTE PTR [rax],bpl
    0x27ca2da: add    rbx,0x1
    0x27ca2de: cmp    r13,rbx
    0x27ca2e1: jne    27ca2c0
    0x27ca2e3: lea    rbx,[r15+0x388]
    0x27ca2ea: mov    rdi,rbx
    0x27ca2ed: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27ca2f2: lea    rbp,[r14+0x30]
    0x27ca2f6: mov    r12d,eax
    0x27ca2f9: mov    rdi,rbp
    0x27ca2fc: mov    rsi,r12
    0x27ca2ff: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27ca304: mov    rdi,rbp
    0x27ca307: call   1efab60 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27ca30c: mov    rbp,rax
    0x27ca30f: mov    rdi,rbx
    0x27ca312: call   1f02b50 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x27ca317: mov    rdi,rbp
    0x27ca31a: mov    rsi,rax
    0x27ca31d: mov    rdx,r12
    0x27ca320: call   1e25e30 <memcpy@plt>
    0x27ca325: mov    r13d,DWORD PTR [r15+0x3d8]
    0x27ca32c: lea    r12,[r14+0x48]
    0x27ca330: mov    rdi,r12
    0x27ca333: mov    rsi,r13
    0x27ca336: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27ca33b: test   r13,r13
    0x27ca33e: je     27ca373
    0x27ca340: xor    ebx,ebx
    0x27ca342: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27ca350: mov    rdi,r15
    0x27ca353: mov    esi,ebx
    0x27ca355: call   1ed4760 <GameCore::Player::Culture::CanTriggerBoost(GameCore::CivicTypes) const@plt>
    0x27ca35a: mov    ebp,eax
    0x27ca35c: mov    rdi,r12
    0x27ca35f: mov    rsi,rbx
    0x27ca362: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27ca367: mov    BYTE PTR [rax],bpl
    0x27ca36a: add    rbx,0x1
    0x27ca36e: cmp    r13,rbx
    0x27ca371: jne    27ca350
    0x27ca373: lea    rbx,[rsp+0x8]
    0x27ca378: mov    edx,0x1
    0x27ca37d: mov    rdi,rbx
    0x27ca380: mov    rsi,r15
    0x27ca383: call   1ef9430 <GameCore::Player::Culture::CalculateCultureYield(bool) const@plt>
    0x27ca388: lea    rdi,[r14+0x78]
    0x27ca38c: mov    rsi,rbx
    0x27ca38f: call   1e98aa0 <GameAttribute::operator=(GameAttribute&&)@plt>
    0x27ca394: lea    rdi,[rsp+0x8]
    0x27ca399: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27ca39e: lea    rsi,[r15+0x3b0]
    0x27ca3a5: lea    rdi,[r14+0x60]
    0x27ca3a9: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27ca3ae: add    r15,0x1a8
    0x27ca3b5: add    r14,0xf8
    0x27ca3bc: mov    rdi,r14
    0x27ca3bf: mov    rsi,r15
    0x27ca3c2: call   1eb51e0 <Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27ca3c7: add    rsp,0x68
    0x27ca3cb: pop    rbx
    0x27ca3cc: pop    r12
    0x27ca3ce: pop    r13
    0x27ca3d0: pop    r14
    0x27ca3d2: pop    r15
    0x27ca3d4: pop    rbp
    0x27ca3d5: ret
    0x27ca3d6: mov    rbx,rax
    0x27ca3d9: lea    rdi,[rsp+0x8]
    0x27ca3de: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27ca3e3: mov    rdi,rbx
    0x27ca3e6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ca1f0";
}
// XP2 pending 0x27ca150
void c6::civics_commands::Cache::Check(const GameCore::Player::Culture * pkCulture, const c6::civics_commands::Cache::Values & kValues) {
    /* XP2 assembly
    0x27ca150: push   r15
    0x27ca152: push   r14
    0x27ca154: push   rbx
    0x27ca155: sub    rsp,0x170
    0x27ca15c: mov    rbx,rsi
    0x27ca15f: mov    r14,rdi
    0x27ca162: lea    r15,[rsp+0x30]
    0x27ca167: mov    rdi,r15
    0x27ca16a: call   1f36e40 <GameCore::Cache::Player::Culture::Values::Values()@plt>
    0x27ca16f: mov    rdi,r14
    0x27ca172: mov    rsi,r15
    0x27ca175: call   1e85fc0 <GameCore::Cache::Player::Culture::Fill(GameCore::Player::Culture const*, GameCore::Cache::Player::Culture::Values&)@plt>
    0x27ca17a: add    rbx,0x78
    0x27ca17e: mov    rdi,rsp
    0x27ca181: mov    rsi,rbx
    0x27ca184: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27ca189: lea    rsi,[rsp+0xa8]
    0x27ca191: lea    rdi,[rsp+0x18]
    0x27ca196: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27ca19b: lea    rdi,[rsp+0x18]
    0x27ca1a0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27ca1a5: mov    rdi,rsp
    0x27ca1a8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27ca1ad: lea    rdi,[rsp+0x30]
    0x27ca1b2: call   1e6a9e0 <GameCore::Cache::Player::Culture::Values::~Values()@plt>
    0x27ca1b7: add    rsp,0x170
    0x27ca1be: pop    rbx
    0x27ca1bf: pop    r14
    0x27ca1c1: pop    r15
    0x27ca1c3: ret
    0x27ca1c4: mov    rbx,rax
    0x27ca1c7: mov    rdi,rsp
    0x27ca1ca: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x27ca1cf: jmp    27ca1d6
    0x27ca1d1: jmp    27ca1d3
    0x27ca1d3: mov    rbx,rax
    0x27ca1d6: lea    rdi,[rsp+0x30]
    0x27ca1db: call   1e6a9e0 <GameCore::Cache::Player::Culture::Values::~Values()@plt>
    0x27ca1e0: mov    rdi,rbx
    0x27ca1e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27ca150";
}
// XP2 pending 0x27ca3f0
void c6::civics_commands::Cache::GetTurnsLeftForCivics(const GameCore::Player::Culture * pkCulture, std::__1::vector<int, std::__1::allocator<int> > & rTurnsLeftForCivic, GameCore::FixedPoint xCultureYield) {
    /* XP2 assembly
    0x27ca3f0: push   rbp
    0x27ca3f1: push   r15
    0x27ca3f3: push   r14
    0x27ca3f5: push   r13
    0x27ca3f7: push   r12
    0x27ca3f9: push   rbx
    0x27ca3fa: push   rax
    0x27ca3fb: mov    r14,rdx
    0x27ca3fe: mov    r12,rsi
    0x27ca401: mov    r15,rdi
    0x27ca404: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x27ca409: mov    rdi,rax
    0x27ca40c: call   1e21370 <GameCore::Game::Culture::GetNumCivics() const@plt>
    0x27ca411: mov    ebx,eax
    0x27ca413: mov    r13d,ebx
    0x27ca416: mov    rdi,r12
    0x27ca419: mov    rsi,r13
    0x27ca41c: call   1e5b3f0 <std::__1::vector<int, std::__1::allocator<int> >::resize(unsigned long)@plt>
    0x27ca421: test   ebx,ebx
    0x27ca423: je     27ca458
    0x27ca425: xor    ebx,ebx
    0x27ca427: mov    rbp,rsp
    0x27ca42a: nop    WORD PTR [rax+rax*1+0x0]
    0x27ca430: mov    rdi,rbp
    0x27ca433: mov    rsi,r14
    0x27ca436: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x27ca43b: mov    rdi,r15
    0x27ca43e: mov    esi,ebx
    0x27ca440: mov    rdx,rbp
    0x27ca443: call   1f98cf0 <GameCore::Player::Culture::GetTurnsLeft(GameCore::CivicTypes, FixedPointT<8u>) const@plt>
    0x27ca448: mov    rcx,QWORD PTR [r12]
    0x27ca44c: mov    DWORD PTR [rcx+rbx*4],eax
    0x27ca44f: add    rbx,0x1
    0x27ca453: cmp    r13,rbx
    0x27ca456: jne    27ca430
    0x27ca458: add    rsp,0x8
    0x27ca45c: pop    rbx
    0x27ca45d: pop    r12
    0x27ca45f: pop    r13
    0x27ca461: pop    r14
    0x27ca463: pop    r15
    0x27ca465: pop    rbp
    0x27ca466: ret
    */
    throw "TODO: reconstruct 0x27ca3f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Culture::Values
// XP2 pending 0x27cb1c0
GameCore::Cache::Player::Culture::Values::Values() {
    /* XP2 assembly
    0x27cb1c0: push   rbp
    0x27cb1c1: push   r15
    0x27cb1c3: push   r14
    0x27cb1c5: push   r13
    0x27cb1c7: push   r12
    0x27cb1c9: push   rbx
    0x27cb1ca: sub    rsp,0x28
    0x27cb1ce: mov    r12,rdi
    0x27cb1d1: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27cb1d6: lea    r14,[r12+0x18]
    0x27cb1db: mov    rdi,r14
    0x27cb1de: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27cb1e3: lea    rbx,[r12+0x30]
    0x27cb1e8: mov    rdi,rbx
    0x27cb1eb: mov    QWORD PTR [rsp+0x20],r14
    0x27cb1f0: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27cb1f5: lea    rbp,[r12+0x48]
    0x27cb1fa: mov    rdi,rbp
    0x27cb1fd: mov    QWORD PTR [rsp+0x18],rbx
    0x27cb202: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27cb207: lea    r13,[r12+0x60]
    0x27cb20c: mov    rdi,r13
    0x27cb20f: mov    QWORD PTR [rsp+0x10],rbp
    0x27cb214: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27cb219: lea    rdi,[rsp+0x8]
    0x27cb21e: xor    esi,esi
    0x27cb220: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27cb225: mov    rdi,rsp
    0x27cb228: xor    esi,esi
    0x27cb22a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27cb22f: lea    rbp,[r12+0x78]
    0x27cb234: lea    rdx,[rsp+0x8]
    0x27cb239: mov    rcx,rsp
    0x27cb23c: mov    esi,0x1
    0x27cb241: mov    rdi,rbp
    0x27cb244: call   1fa8c80 <GameAttribute::GameAttribute(bool, FixedPointT<8u>, FixedPointT<8u>)@plt>
    0x27cb249: lea    r14,[r12+0xd8]
    0x27cb251: mov    rdi,r14
    0x27cb254: call   1f3afd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector()@plt>
    0x27cb259: lea    r15,[r12+0xf8]
    0x27cb261: mov    rdi,r15
    0x27cb264: call   1ee5380 <Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27cb269: lea    rdi,[r12+0x110]
    0x27cb271: call   1f05a50 <GameCore::PlayerCulture::Reflection::Variants1::Variants1()@plt>
    0x27cb276: add    rsp,0x28
    0x27cb27a: pop    rbx
    0x27cb27b: pop    r12
    0x27cb27d: pop    r13
    0x27cb27f: pop    r14
    0x27cb281: pop    r15
    0x27cb283: pop    rbp
    0x27cb284: ret
    0x27cb285: mov    rbx,rax
    0x27cb288: mov    rdi,r15
    0x27cb28b: call   1f306d0 <Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27cb290: jmp    27cb295
    0x27cb292: mov    rbx,rax
    0x27cb295: mov    rdi,r14
    0x27cb298: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x27cb29d: jmp    27cb2a2
    0x27cb29f: mov    rbx,rax
    0x27cb2a2: mov    rdi,rbp
    0x27cb2a5: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27cb2aa: jmp    27cb2c3
    0x27cb2ac: mov    rbx,rax
    0x27cb2af: jmp    27cb2cb
    0x27cb2b1: mov    rbx,rax
    0x27cb2b4: jmp    27cb2d5
    0x27cb2b6: mov    rbx,rax
    0x27cb2b9: jmp    27cb2df
    0x27cb2bb: mov    rbx,rax
    0x27cb2be: jmp    27cb2e9
    0x27cb2c0: mov    rbx,rax
    0x27cb2c3: mov    rdi,r13
    0x27cb2c6: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27cb2cb: mov    rdi,QWORD PTR [rsp+0x10]
    0x27cb2d0: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27cb2d5: mov    rdi,QWORD PTR [rsp+0x18]
    0x27cb2da: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27cb2df: mov    rdi,QWORD PTR [rsp+0x20]
    0x27cb2e4: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27cb2e9: mov    rdi,r12
    0x27cb2ec: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27cb2f1: mov    rdi,rbx
    0x27cb2f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27cb1c0";
}
// XP2 pending 0x27cb300
GameCore::Cache::Player::Culture::Values::~Values() {
    /* XP2 assembly
    0x27cb300: push   rbx
    0x27cb301: mov    rbx,rdi
    0x27cb304: lea    rdi,[rbx+0xf8]
    0x27cb30b: call   1f306d0 <Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27cb310: lea    rdi,[rbx+0xd8]
    0x27cb317: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x27cb31c: lea    rdi,[rbx+0x78]
    0x27cb320: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27cb325: lea    rdi,[rbx+0x60]
    0x27cb329: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27cb32e: lea    rdi,[rbx+0x48]
    0x27cb332: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27cb337: lea    rdi,[rbx+0x30]
    0x27cb33b: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27cb340: lea    rdi,[rbx+0x18]
    0x27cb344: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27cb349: mov    rdi,rbx
    0x27cb34c: pop    rbx
    0x27cb34d: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27cb300";
}
// XP2 pending 0x27cb360
GameCore::Cache::Player::Culture::Values & GameCore::Cache::Player::Culture::Values::operator=(const GameCore::Cache::Player::Culture::Values &) {
    /* XP2 assembly
    0x27cb360: push   r14
    0x27cb362: push   rbx
    0x27cb363: push   rax
    0x27cb364: mov    rbx,rsi
    0x27cb367: mov    r14,rdi
    0x27cb36a: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27cb36f: lea    rdi,[r14+0x18]
    0x27cb373: lea    rsi,[rbx+0x18]
    0x27cb377: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27cb37c: lea    rdi,[r14+0x30]
    0x27cb380: lea    rsi,[rbx+0x30]
    0x27cb384: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27cb389: lea    rdi,[r14+0x48]
    0x27cb38d: lea    rsi,[rbx+0x48]
    0x27cb391: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27cb396: lea    rdi,[r14+0x60]
    0x27cb39a: lea    rsi,[rbx+0x60]
    0x27cb39e: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27cb3a3: lea    rdi,[r14+0x78]
    0x27cb3a7: lea    rsi,[rbx+0x78]
    0x27cb3ab: call   1edb2b0 <GameAttribute::operator=(GameAttribute const&)@plt>
    0x27cb3b0: lea    rdi,[r14+0xd8]
    0x27cb3b7: lea    rsi,[rbx+0xd8]
    0x27cb3be: call   1f31f80 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    0x27cb3c3: lea    rdi,[r14+0xf8]
    0x27cb3ca: lea    rsi,[rbx+0xf8]
    0x27cb3d1: call   1eb51e0 <Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27cb3d6: lea    rdi,[r14+0x110]
    0x27cb3dd: add    rbx,0x110
    0x27cb3e4: mov    rsi,rbx
    0x27cb3e7: call   1e3a4f0 <GameCore::PlayerCulture::Reflection::Variants1::operator=(GameCore::PlayerCulture::Reflection::Variants1 const&)@plt>
    0x27cb3ec: mov    rax,r14
    0x27cb3ef: add    rsp,0x8
    0x27cb3f3: pop    rbx
    0x27cb3f4: pop    r14
    0x27cb3f6: ret
    */
    throw "TODO: reconstruct 0x27cb360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::CivicsCommand
// XP2 pending 0x203baa0
c6::civics_commands::Message::~Message() {
    /* XP2 assembly
    0x203baa0: push   rbx
    0x203baa1: mov    rbx,rdi
    0x203baa4: mov    rax,QWORD PTR [rip+0x1ad4465]        # 3b0ff10 <vtable for GameCore::Messages::CivicsCommand+0x1bfb0>
    0x203baab: add    rax,0x10
    0x203baaf: mov    QWORD PTR [rbx],rax
    0x203bab2: lea    rdi,[rbx+0x40]
    0x203bab6: call   1ef0100 <Types::Vector<GameCore::PlayerCulture::Reflection::SlotValuePair, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x203babb: lea    rdi,[rbx+0x28]
    0x203babf: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x203bac4: mov    rdi,rbx
    0x203bac7: pop    rbx
    0x203bac8: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    throw "TODO: reconstruct 0x203baa0";
}
// XP2 pending 0x2d220f0
c6::civics_commands::Message::~Message() {
    /* XP2 assembly
    0x2d220f0: push   rbx
    0x2d220f1: mov    rbx,rdi
    0x2d220f4: call   1e4e6e0 <GameCore::Messages::CivicsCommand::~CivicsCommand()@plt>
    0x2d220f9: mov    rdi,rbx
    0x2d220fc: pop    rbx
    0x2d220fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d220f0";
}
// XP2 pending 0x2d21f50
void c6::civics_commands::Message::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d21f50: push   rbp
    0x2d21f51: push   r15
    0x2d21f53: push   r14
    0x2d21f55: push   r12
    0x2d21f57: push   rbx
    0x2d21f58: mov    r14,rdx
    0x2d21f5b: mov    r15,rsi
    0x2d21f5e: mov    rbx,rdi
    0x2d21f61: mov    r12d,DWORD PTR [rbx+0x18]
    0x2d21f65: mov    ebp,DWORD PTR [rbx+0x1c]
    0x2d21f68: mov    edi,ebp
    0x2d21f6a: call   2d21fb0 <GameCore::Messages::GetCivicsCommandName(GameCore::Messages::CivicsCommand::CivicsCommandType)>
    0x2d21f6f: mov    r8,rax
    0x2d21f72: mov    r10d,DWORD PTR [rbx+0x20]
    0x2d21f76: mov    ebx,DWORD PTR [rbx+0x24]
    0x2d21f79: lea    rdx,[rip+0x262882]        # 2f84802 <typeinfo name for GameCore::Messages::CivicsCommand+0x32>
    0x2d21f80: mov    eax,0x0
    0x2d21f85: mov    rdi,r15
    0x2d21f88: mov    rsi,r14
    0x2d21f8b: mov    ecx,r12d
    0x2d21f8e: mov    r9d,ebp
    0x2d21f91: push   rbx
    0x2d21f92: push   r10
    0x2d21f94: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d21f99: add    rsp,0x10
    0x2d21f9d: pop    rbx
    0x2d21f9e: pop    r12
    0x2d21fa0: pop    r14
    0x2d21fa2: pop    r15
    0x2d21fa4: pop    rbp
    0x2d21fa5: ret
    */
    throw "TODO: reconstruct 0x2d21f50";
}
#endif // XP2 scaffold
