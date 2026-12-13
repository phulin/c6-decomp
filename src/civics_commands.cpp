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
    throw "TODO: reconstruct 0x27ca080";
}
// XP2 pending 0x27ca0b0
c6::civics_commands::Cache::~Cache() {
    throw "TODO: reconstruct 0x27ca0b0";
}
// XP2 pending 0x27ca0d0
void c6::civics_commands::Cache::Initialize(const GameCore::Player::Culture * pkCulture, bool bInitailizeChildObjects) {
    throw "TODO: reconstruct 0x27ca0d0";
}
// XP2 pending 0x27ca140
void c6::civics_commands::Cache::Uninitialize() {
    throw "TODO: reconstruct 0x27ca140";
}
// XP2 pending 0x27ca0e0
void c6::civics_commands::Cache::Update(const GameCore::Player::Culture * pkCulture, bool bUpdateChildObjects, bool bSyncCheck) {
    throw "TODO: reconstruct 0x27ca0e0";
}
// XP2 pending 0x27ca470
void c6::civics_commands::Cache::Update(const GameCore::Cache::PlayerCulture::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    throw "TODO: reconstruct 0x27ca470";
}
// XP2 pending 0x27ca580
GameCore::FixedPoint c6::civics_commands::Cache::GetCultureYield() const {
    throw "TODO: reconstruct 0x27ca580";
}
// XP2 pending 0x27ca5a0
std::__1::string c6::civics_commands::Cache::GetCultureYieldToolTip() const {
    throw "TODO: reconstruct 0x27ca5a0";
}
// XP2 pending 0x27ca5c0
GameCore::FixedPoint c6::civics_commands::Cache::GetLifetimeCulture() const {
    throw "TODO: reconstruct 0x27ca5c0";
}
// XP2 pending 0x27ca5e0
int c6::civics_commands::Cache::GetStaycationers() const {
    throw "TODO: reconstruct 0x27ca5e0";
}
// XP2 pending 0x27ca5f0
int c6::civics_commands::Cache::GetTouristsTo() const {
    throw "TODO: reconstruct 0x27ca5f0";
}
// XP2 pending 0x27ca600
int c6::civics_commands::Cache::GetTouristsFrom(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x27ca600";
}
// XP2 pending 0x27ca630
Localization::String c6::civics_commands::Cache::GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x27ca630";
}
// XP2 pending 0x27ca670
int c6::civics_commands::Cache::GetTurnsUntilDominant(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x27ca670";
}
// XP2 pending 0x27ca6a0
int c6::civics_commands::Cache::GetTurnsUntilVictory() const {
    throw "TODO: reconstruct 0x27ca6a0";
}
// XP2 pending 0x27ca6d0
int c6::civics_commands::Cache::GetCurrentGovernment() const {
    throw "TODO: reconstruct 0x27ca6d0";
}
// XP2 pending 0x27ca6e0
bool c6::civics_commands::Cache::IsInAnarchy() const {
    throw "TODO: reconstruct 0x27ca6e0";
}
// XP2 pending 0x27ca6f0
int c6::civics_commands::Cache::GetNumPolicySlots() const {
    throw "TODO: reconstruct 0x27ca6f0";
}
// XP2 pending 0x27ca700
int c6::civics_commands::Cache::GetNumPolicySlotsOpen() const {
    throw "TODO: reconstruct 0x27ca700";
}
// XP2 pending 0x27ca710
int c6::civics_commands::Cache::GetNumPoliciesUnlocked() const {
    throw "TODO: reconstruct 0x27ca710";
}
// XP2 pending 0x27ca8e0
GameCore::GovernmentSlotTypes c6::civics_commands::Cache::GetSlotType(int iSlotIndex) const {
    throw "TODO: reconstruct 0x27ca8e0";
}
// XP2 pending 0x27ca920
GameCore::PolicyTypes c6::civics_commands::Cache::GetSlotPolicy(int iSlotIndex) const {
    throw "TODO: reconstruct 0x27ca920";
}
// XP2 pending 0x27ca720
bool c6::civics_commands::Cache::IsPolicyUnlocked(GameCore::HashID ePolicyHash) const {
    throw "TODO: reconstruct 0x27ca720";
}
// XP2 pending 0x27ca780
bool c6::civics_commands::Cache::CanPolicyBeSlotted(GameCore::HashID ePolicyHash) const {
    throw "TODO: reconstruct 0x27ca780";
}
// XP2 pending 0x27ca840
bool c6::civics_commands::Cache::IsPolicyActive(GameCore::HashID ePolicyHash) const {
    throw "TODO: reconstruct 0x27ca840";
}
// XP2 pending 0x27ca890
bool c6::civics_commands::Cache::IsPolicyBanned(GameCore::HashID ePolicyHash) const {
    throw "TODO: reconstruct 0x27ca890";
}
// XP2 pending 0x27caaf0
int c6::civics_commands::Cache::GetEnactPolicyCost(GameCore::HashID ePolicyHash) const {
    throw "TODO: reconstruct 0x27caaf0";
}
// XP2 pending 0x27cab90
bool c6::civics_commands::Cache::IsGovernmentUnlocked(GameCore::HashID governmentHash) const {
    throw "TODO: reconstruct 0x27cab90";
}
// XP2 pending 0x27cac50
int c6::civics_commands::Cache::GetPolicyToUnlock(GameCore::BuildingTypes eBuilding) const {
    throw "TODO: reconstruct 0x27cac50";
}
// XP2 pending 0x27cada0
int c6::civics_commands::Cache::GetProgressingCivic() const {
    throw "TODO: reconstruct 0x27cada0";
}
// XP2 pending 0x27a1050
int c6::civics_commands::Cache::GetTurnsLeft() const {
    throw "TODO: reconstruct 0x27a1050";
}
// XP2 pending 0x27cadb0
int c6::civics_commands::Cache::GetTurnsLeft(GameCore::CivicTypes eCivic) const {
    throw "TODO: reconstruct 0x27cadb0";
}
// XP2 pending 0x27a1470
GameCore::FixedPoint c6::civics_commands::Cache::GetCulturalProgress(GameCore::CivicTypes eCivic) const {
    throw "TODO: reconstruct 0x27a1470";
}
// XP2 pending 0x27a1070
bool c6::civics_commands::Cache::HasCivic(GameCore::CivicTypes eCivic) const {
    throw "TODO: reconstruct 0x27a1070";
}
// XP2 pending 0x27a18b0
bool c6::civics_commands::Cache::IsCivicRevealed(GameCore::CivicTypes eCivic) const {
    throw "TODO: reconstruct 0x27a18b0";
}
// XP2 pending 0x27cade0
int c6::civics_commands::Cache::GetCultureCost(GameCore::CivicTypes eCivic) const {
    throw "TODO: reconstruct 0x27cade0";
}
// XP2 pending 0x27a1530
bool c6::civics_commands::Cache::CanTriggerBoost(GameCore::CivicTypes eCivic) const {
    throw "TODO: reconstruct 0x27a1530";
}
// XP2 pending 0x27a15e0
bool c6::civics_commands::Cache::HasBoostBeenTriggered(GameCore::TechTypes eCivic) const {
    throw "TODO: reconstruct 0x27a15e0";
}
// XP2 pending 0x27cafd0
int c6::civics_commands::Cache::GetFlatBonus(GameCore::GovernmentBonusTypes eBonus) const {
    throw "TODO: reconstruct 0x27cafd0";
}
// XP2 pending 0x27caff0
int c6::civics_commands::Cache::GetIncrementingBonus(GameCore::GovernmentBonusTypes eBonus) const {
    throw "TODO: reconstruct 0x27caff0";
}
// XP2 pending 0x27cb000
int c6::civics_commands::Cache::GetIncrementingBonusInterval(GameCore::GovernmentBonusTypes eBonus) const {
    throw "TODO: reconstruct 0x27cb000";
}
// XP2 pending 0x27cb010
int c6::civics_commands::Cache::GetIncrementingBonusIncrement(GameCore::GovernmentBonusTypes eBonus) const {
    throw "TODO: reconstruct 0x27cb010";
}
// XP2 pending 0x27cb020
int c6::civics_commands::Cache::GetIncrementingBonusTurnsUntilNext(GameCore::GovernmentBonusTypes eBonus) const {
    throw "TODO: reconstruct 0x27cb020";
}
// XP2 pending 0x27a12e0
int c6::civics_commands::Cache::GetExtraTradeRouteTourismModifier() const {
    throw "TODO: reconstruct 0x27a12e0";
}
// XP2 pending 0x27cb030
bool c6::civics_commands::Cache::DoesLockExist(GameCore::PolicyTypes ePolicy) const {
    throw "TODO: reconstruct 0x27cb030";
}
// XP2 pending 0x27cb040
bool c6::civics_commands::Cache::DoesLockExist(GameCore::GovernmentTypes eGovernment) const {
    throw "TODO: reconstruct 0x27cb040";
}
// XP2 pending 0x27cb050
int c6::civics_commands::Cache::GetTouristsAt(int iPlotIndex) const {
    throw "TODO: reconstruct 0x27cb050";
}
// XP2 pending 0x27cb080
Localization::String c6::civics_commands::Cache::GetTourismTooltipAt(int iPlotIndex) const {
    throw "TODO: reconstruct 0x27cb080";
}
// XP2 pending 0x27cb0c0
int c6::civics_commands::Cache::GetTourismAt(int iPlotIndex) const {
    throw "TODO: reconstruct 0x27cb0c0";
}
// XP2 pending 0x27cb0f0
bool c6::civics_commands::Cache::IsDominantOver(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x27cb0f0";
}
// XP2 pending 0x27cb120
GameCore::BuildingTypes c6::civics_commands::Cache::GetAutoThemedBuilding() const {
    throw "TODO: reconstruct 0x27cb120";
}
// XP2 pending 0x27cb150
bool c6::civics_commands::Cache::IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const {
    throw "TODO: reconstruct 0x27cb150";
}
// XP2 pending 0x27a10b0
const GameCore::Analysis::Civic::CivicPath & c6::civics_commands::Cache::GetResearchQueue() const {
    throw "TODO: reconstruct 0x27a10b0";
}
// XP2 pending 0x27cb180
void c6::civics_commands::Cache::GetGreatWorksInCity(uint cityID, GameCore::Player::Culture::GreatWorkList & kList) {
    throw "TODO: reconstruct 0x27cb180";
}
// XP2 pending 0x27ca4d0
void c6::civics_commands::Cache::Fill(const GameCore::Player::Culture * pkCulture, GameCore::PlayerCulture::Reflection::Variants1 * pkBuffer) {
    throw "TODO: reconstruct 0x27ca4d0";
}
// XP2 pending 0x27ca1f0
void c6::civics_commands::Cache::Fill(const GameCore::Player::Culture * pkCulture, c6::civics_commands::Cache::Values & kValues) {
    throw "TODO: reconstruct 0x27ca1f0";
}
// XP2 pending 0x27ca150
void c6::civics_commands::Cache::Check(const GameCore::Player::Culture * pkCulture, const c6::civics_commands::Cache::Values & kValues) {
    throw "TODO: reconstruct 0x27ca150";
}
// XP2 pending 0x27ca3f0
void c6::civics_commands::Cache::GetTurnsLeftForCivics(const GameCore::Player::Culture * pkCulture, std::__1::vector<int, std::__1::allocator<int> > & rTurnsLeftForCivic, GameCore::FixedPoint xCultureYield) {
    throw "TODO: reconstruct 0x27ca3f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Culture::Values
// XP2 pending 0x27cb1c0
GameCore::Cache::Player::Culture::Values::Values() {
    throw "TODO: reconstruct 0x27cb1c0";
}
// XP2 pending 0x27cb300
GameCore::Cache::Player::Culture::Values::~Values() {
    throw "TODO: reconstruct 0x27cb300";
}
// XP2 pending 0x27cb360
GameCore::Cache::Player::Culture::Values & GameCore::Cache::Player::Culture::Values::operator=(const GameCore::Cache::Player::Culture::Values &) {
    throw "TODO: reconstruct 0x27cb360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::CivicsCommand
// XP2 pending 0x203baa0
c6::civics_commands::Message::~Message() {
    throw "TODO: reconstruct 0x203baa0";
}
// XP2 pending 0x2d220f0
c6::civics_commands::Message::~Message() {
    throw "TODO: reconstruct 0x2d220f0";
}
// XP2 pending 0x2d21f50
void c6::civics_commands::Message::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d21f50";
}
#endif // XP2 scaffold
