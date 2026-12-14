#include "GameCore/Messages/CivicsCommand.hpp"

namespace Simulation::CivicsCommands {

namespace wire = MessageStream;

Player& World::Get(Id id) const {
    auto* player = players.at(id);
    if (!player) throw std::logic_error("unbound player culture");
    return *player;
}

// Linux XP2 RVA 0x27a1030
SlotValuePair::SlotValuePair(Hash value, Id index) : policy(value), slot(index) {}

}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d21990
CivicsCommand::CivicsCommand() = default;

// Linux XP2 RVA 0x2d21a00
CivicsCommand::CivicsCommand(Simulation::CivicsCommands::Id owner, Simulation::CivicsCommands::Command kind, Simulation::CivicsCommands::Id a, Simulation::CivicsCommands::Id b)
    : player(owner), command(kind), first(a), second(b) {}

// Linux XP2 RVA 0x2d21a90
CivicsCommand::CivicsCommand(Simulation::CivicsCommands::Id owner, Simulation::CivicsCommands::Command kind, const std::vector<Simulation::CivicsCommands::Id>& slots,
                 const std::vector<Simulation::CivicsCommands::SlotValuePair>& pairs)
    : player(owner), command(kind), clear(slots), assign(pairs) {}

// Linux XP2 RVA 0x2d21fd0
std::string_view CivicsCommand::GetInstanceName() { return "CivicsCommand"; }

// Linux XP2 RVA 0x2d22110
std::unique_ptr<CivicsCommand> CivicsCommand::CreateMessage() { return std::make_unique<CivicsCommand>(); }

// Linux XP2 RVA 0x2d22180
bool CivicsCommand::GetUnreadiesTurn() const { return true; }

} // namespace GameCore::Messages

namespace Simulation::CivicsCommands {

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

}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d21cc0
void CivicsCommand::PutInBufferBody(std::ostream& out) const {
    Simulation::MessageStream::Write(out, player);
    Simulation::CivicsCommands::WriteCommand(out, command);
    Simulation::MessageStream::Write(out, first);
    Simulation::MessageStream::Write(out, second);
    Simulation::MessageStream::Write(out, Simulation::CivicsCommands::Hash(clear.size()));
    for (auto slot : clear) Simulation::MessageStream::Write(out, slot);
    Simulation::MessageStream::Write(out, Simulation::CivicsCommands::Hash(assign.size()));
    for (const auto& pair : assign) {
        Simulation::MessageStream::Write(out, pair.policy);
        Simulation::MessageStream::Write(out, pair.slot);
    }
}

// Linux XP2 RVA 0x2d21de0
void CivicsCommand::SetFromBufferBody(std::istream& in) {
    Simulation::MessageStream::Read(in, player);
    Simulation::CivicsCommands::ReadCommand(in, command);
    Simulation::MessageStream::Read(in, first);
    Simulation::MessageStream::Read(in, second);
    clear.clear();
    Simulation::CivicsCommands::Hash count;
    Simulation::MessageStream::Read(in, count);
    for (; count; --count) {
        Simulation::CivicsCommands::Id slot;
        Simulation::MessageStream::Read(in, slot);
        clear.push_back(slot);
    }
    assign.clear();
    Simulation::MessageStream::Read(in, count);
    for (; count; --count) {
        Simulation::CivicsCommands::Hash policy;
        Simulation::CivicsCommands::Id slot;
        Simulation::MessageStream::Read(in, policy);
        Simulation::MessageStream::Read(in, slot);
        assign.emplace_back(policy, slot);
    }
}

// Linux XP2 RVA 0x2d21b20
void CivicsCommand::Execute(const Simulation::CivicsCommands::World& world) const {
    if (Simulation::CivicsCommands::Hash(player) >= world.players.size()) return;
    auto& target = world.Get(player);
    auto& state = target.state;
    auto context = target.context;
    context.turn = world.turns.turn;
    const auto& signal = target.signal;
    const auto& report = target.report;
    bool changed = false;
    switch (command) {
    case Simulation::CivicsCommands::Command::enact_policy:
        state.SlotPolicy(context, first, second, signal, report);
        changed = true;
        break;
    case Simulation::CivicsCommands::Command::change_government:
        state.SetCurrentGovernment(context, first, signal, report);
        break;
    case Simulation::CivicsCommands::Command::clear_policy_slot:
        state.ClearPolicySlot(first, signal, report);
        changed = true;
        break;
    case Simulation::CivicsCommands::Command::multi_policy_change: {
        constexpr auto event = Simulation::Civics::Report::policies_changed;
        if (target.block) target.block(Simulation::CivicsCommands::Hash(event), true);
        for (auto slot : clear) state.ClearPolicySlot(slot, signal, report);
        changed = !clear.empty();
        for (auto [policy, slot] : assign) {
            if (state.SlotPolicy(context, Simulation::CivicsCommands::Id(policy), slot, signal, report)) changed = true;
        }
        if (target.block) target.block(Simulation::CivicsCommands::Hash(event), false);
        if (report) report(event, -1);
        break;
    }
    }
    if (changed) state.SetPolicyChangeMade(true, world.turns.turn);
    if (world.turns.players[player].human) world.turns.UpdatePlayer(player, world.effects);
}

} // namespace GameCore::Messages

namespace Simulation::CivicsCommands {

// Linux XP2 RVA 0x27ca960
bool Cache::RequestEnactPolicy(Hash value, Id slot) const {
    const auto& rules = world.Get(turn.Owner()).context.rules;
    const auto policy = rules.GetPolicyIndex(value);
    if (policy == -1 || !turn.IsTurnActive()) return false;
    broadcast(GameCore::Messages::CivicsCommand{turn.Owner(), Command::enact_policy, policy, slot});
    return true;
}

// Linux XP2 RVA 0x27ca9f0
bool Cache::RequestPolicyChanges(const std::vector<Id>& clear, const std::vector<SlotValuePair>& assign) const {
    if (!turn.IsTurnActive()) return false;
    broadcast(GameCore::Messages::CivicsCommand{turn.Owner(), Command::multi_policy_change, clear, assign});
    return true;
}

// Linux XP2 RVA 0x27caa70
bool Cache::RequestClearSlot(Id slot) const {
    if (!turn.IsTurnActive()) return false;
    broadcast(GameCore::Messages::CivicsCommand{turn.Owner(), Command::clear_policy_slot, slot, -1});
    return true;
}

// Linux XP2 RVA 0x27cad00
bool Cache::RequestChangeGovernment(Hash value) const {
    const auto& rules = world.Get(turn.Owner()).context.rules;
    const auto government = rules.GetGovernmentIndex(value);
    if (government == -1 || !turn.IsTurnActive()) return false;
    broadcast(GameCore::Messages::CivicsCommand{turn.Owner(), Command::change_government, government, -1});
    return true;
}

// Linux XP2 RVA 0x27ca7f0
bool Cache::IsPolicyObsolete(Hash value) const {
    const auto& target = world.Get(turn.Owner());
    const auto id = target.context.rules.GetPolicyIndex(value);
    return id != -1 && target.state.IsPolicyObsolete(target.context, id);
}

// Linux XP2 RVA 0x27cab40
bool Cache::CanSlotPolicy(Hash value, Id slot) const {
    const auto& target = world.Get(turn.Owner());
    const auto id = target.context.rules.GetPolicyIndex(value);
    return id != -1 && target.state.CanSlotPolicy(target.context, id, slot);
}

// Linux XP2 RVA 0x27cabf0
Id Cache::GetAnarchyTurns(Id government) const {
    const auto& target = world.Get(turn.Owner());
    return target.state.GetAnarchyTurns(target.context.rules, government);
}

// Linux XP2 RVA 0x27cac20
Id Cache::GetAnarchyEndTurn() const {
    return world.Get(turn.Owner()).state.GetAnarchyEndTurn();
}

// Linux XP2 RVA 0x27cac80
bool Cache::CanChangeGovernment(Hash value) const {
    const auto& target = world.Get(turn.Owner());
    const auto id = target.context.rules.GetGovernmentIndex(value);
    return id != -1 && target.state.CanChangeGovernment(target.context, id);
}

// Linux XP2 RVA 0x27cacd0
bool Cache::CanChangeGovernmentAtAll() const {
    const auto& target = world.Get(turn.Owner());
    return target.state.CanChangeGovernmentAtAll(target.context);
}

// Linux XP2 RVA 0x27cae20
bool Cache::CanProgress(Id civic) const {
    if (civic == -1) return false;
    const auto& c = world.Get(turn.Owner()).context;
    return c.player.CanProgress(c.culture, civic);
}

// Linux XP2 RVA 0x27cae50
bool Cache::CivicCompletedThisTurn() const {
    return world.Get(turn.Owner()).context.player.CivicCompletedThisTurn();
}

// Linux XP2 RVA 0x27cae80
Id Cache::GetCivicCompletedThisTurn() const {
    return world.Get(turn.Owner()).context.player.GetCivicCompletedThisTurn();
}

// Linux XP2 RVA 0x27caeb0
bool Cache::CivicUnlocksGovernment(Id civic) const {
    const auto& target = world.Get(turn.Owner());
    return target.state.CivicUnlocksGovernment(target.context.rules, civic);
}

// Linux XP2 RVA 0x27caee0
bool Cache::PolicyChangeMade() const {
    return world.Get(turn.Owner()).state.PolicyChangeMade(world.turns.turn);
}

// Linux XP2 RVA 0x27caf10
bool Cache::GovernmentChangeMade() const {
    return world.Get(turn.Owner()).state.GovernmentChangeMade(world.turns.turn);
}

// Linux XP2 RVA 0x27caf40
Id Cache::GetCostToUnlockPolicies() const {
    const auto& target = world.Get(turn.Owner());
    auto context = target.context;
    context.turn = world.turns.turn;
    return target.state.GetCostToUnlockPolicies(context);
}

// Linux XP2 RVA 0x27caf70
bool Cache::GovernmentChangeConsidered() const {
    return world.Get(turn.Owner()).context.player.GovernmentChangeConsidered();
}

// Linux XP2 RVA 0x27cafa0
void Cache::SetGovernmentChangeConsidered(bool value) {
    const auto id = turn.Owner();
    auto& turns = world.turns;
    world.Get(id).context.player.SetGovernmentChangeConsidered(value, [&] {
        turns.UpdateEndTurnBlockingState(id, world.effects);
    });
}

void Bind(Messages::Manager& manager, const World& world) {
    manager.BindMessage<GameCore::Messages::CivicsCommand>(GameCore::Messages::CivicsCommand::type, Messages::Codec{},
        [&world](const auto& message) { message.Execute(world); });
}

} // namespace Simulation::CivicsCommands

namespace GameCore::Messages {

// XP2 pending 0x203baa0
// XP2 pending 0x2d220f0
void CivicsCommand::Destruct() {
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
    /* XP2 assembly
    0x2d220f0: push   rbx
    0x2d220f1: mov    rbx,rdi
    0x2d220f4: call   1e4e6e0 <GameCore::Messages::CivicsCommand::~CivicsCommand()@plt>
    0x2d220f9: mov    rdi,rbx
    0x2d220fc: pop    rbx
    0x2d220fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x203baa0);
}

// XP2 pending 0x2d21f50
void CivicsCommand::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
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
    ::xp2::unimplemented(0x2d21f50);
}

} // namespace GameCore::Messages
