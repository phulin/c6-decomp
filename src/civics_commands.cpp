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

// Linux XP2 RVA 0x27cab40
bool Cache::CanSlotPolicy(Hash value, Id slot) const {
    const auto& target = world.Get(turn.owner);
    const auto id = target.context.rules.GetPolicyIndex(value);
    return id != -1 && target.state.CanSlotPolicy(target.context, id, slot);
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
        auto& player = turns.players.at(id);
        if (auto* n = world.effects.notifications[id]) {
            auto decisions = n->decisions;
            decisions.player = id;
            decisions.human = player.human;
            decisions.turn = turns.turn;
            decisions.strategic_commands = turns.IsAllowStrategicCommands(id);
            decisions.tactical_commands = turns.IsAllowTacticalCommands(id);
            auto update = n->update;
            update.local_player = turns.local_player;
            update.turn_active = player.IsTurnActive();
            update.network = turns.network_multiplayer;
            n->manager.UpdateEndTurnBlockingState(player.blocking_state, !player.IsTurnComplete(),
                                                  decisions, update, n->effects);
        } else {
            player.blocking_state = world.effects.EndTurnBlockingState(id, !player.IsTurnComplete());
        }
    });
}

void Bind(messages::Manager& manager, const World& world) {
    std::shared_ptr<Message> message = Message::CreateMessage();
    manager.Bind(Message::type, {
        [message](std::istream& in) { wire::SetFromBuffer(in, messages::Codec{}, *message); },
        [message, &world] { message->Execute(world); }
    });
}

} // namespace c6::civics_commands
