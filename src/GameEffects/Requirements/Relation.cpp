#include "GameEffects/Requirements/Relation.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Player/EventManager.hpp"

#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

namespace Simulation::Requirements {

RelationRequirement::RelationRequirement(PlayerQueries queries, RelationQueries& relations)
    : PlayerRequirement(std::move(queries)), world_(relations) {}

Initialization::Initializer* RelationGame(const Object& object) {
    const auto* context = dynamic_cast<const Modifiers::Events::GameContext*>(object.get());
    return context ? context->GetInitializer() : nullptr;
}

const GameEffects::IPlayerInterface* RelationPlayerInterface(const Object& object) {
    auto* target = const_cast<GameEffects::IModifierObject*>(object.get());
    return target ? target->QueryInterface<GameEffects::IPlayerInterface>() : nullptr;
}

const GameCore::Player::Instance* RelationPlayer(const Object& object) {
    const auto* view = RelationPlayerInterface(object);
    return view ? view->GetPlayer() : nullptr;
}

GameEffects::PlayerReference SignalPlayer(Initialization::Initializer* game, int id) {
    return game && unsigned(id) < game->players.size() ? game->GetPlayer(id) : nullptr;
}

namespace {
bool Member(const PlayerView* p, const PlayerView& first, const PlayerView& second) {
    return p && (&p->player == &first.player || &p->player == &second.player);
}
}

// Linux XP2 RVA 0x2b31740
bool RelationQueries::IsAtWarWith(Int player, Int other) const {
    return relations.valid(other) && alive(other) && relations.IsAtWar(player, other);
}

// Linux XP2 RVA 0x2aa4cb0
bool RelationQueries::IsAtWarWithAnyMajorCiv(Int player) const {
    for (Int other : majors)
        if (other != player && IsAtWarWith(player, other)) return true;
    return false;
}

// Linux XP2 RVA 0x2aab1c0
std::int32_t RelationQueries::GetNumAlliances(Int player) const {
    Int count = 0;
    for (Int other : majors)
        if (other != player && relations.GetAllianceType(player, other) != -1) ++count;
    return count;
}

bool RelationRequirement::BothInPair(View a, View b) const {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    return Member(context, a, b) && Member(subject, a, b);
}

bool RelationRequirement::ContextInPair(View a, View b) const {
    return Member(ResolvePlayer(GetContext()), a, b);
}

bool RelationRequirement::SubjectInPair(View a, View b) const {
    return Member(ResolvePlayer(GetSubject()), a, b);
}

}

namespace GameEffects::Requirements {

namespace {
using Simulation::Requirements::RelationGame;
using Simulation::Requirements::RelationPlayer;
using Simulation::Requirements::RelationPlayerInterface;
using Simulation::Requirements::SignalPlayer;

const GameCore::Game::DiplomaticRelations* RelationsFor(Simulation::Initialization::Initializer* game) {
    if (!game) return nullptr;
    if (auto* state = game->player_lifecycle.diplomacy) return &state->contacts.relations;
    if (auto* orders = game->GetSignals().envoys) return &orders->relations;
    return game->components ? GameCore::Game::DiplomaticRelations::Get(*game->components) : nullptr;
}

bool HasMajorWar(Simulation::Initialization::Initializer& game, const GameCore::Game::DiplomaticRelations& relations,
                 int player) {
    const auto& alive = game.GetAliveIDs();
    const Simulation::Requirements::RelationQueries world{relations, game.processor.turn, game.GetAliveMajorIDs(),
        [&](int id) { return std::ranges::find(alive, id) != alive.end(); }};
    return world.IsAtWarWithAnyMajorCiv(player);
}
}

// Linux XP2 RVA 0x25088a0
CultureBombed::CultureBombed(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations)
    : Simulation::Requirements::RelationRequirement(std::move(queries), relations) {}

// Linux XP2 RVA 0x25265a0
PlayerHasMet::PlayerHasMet() = default;

// Linux XP2 RVA 0x2383650
// Linux XP2 RVA 0x23836b0
PlayerHasMet::~PlayerHasMet() {
    m_OnHasMetEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2533f40
PlayerMetXTurnsAgo::PlayerMetXTurnsAgo(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& world, Int turns_q8)
    : Simulation::Requirements::RelationRequirement(std::move(queries), world), turns_(turns_q8 >> 8) {}

// Linux XP2 RVA 0x25b9b00
PlayerAtWarAndHaveMet::PlayerAtWarAndHaveMet(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations)
    : Simulation::Requirements::RelationRequirement(std::move(queries), relations) {}

// Linux XP2 RVA 0x25c8560
PlayerIsAtPeaceWithAllMajors::PlayerIsAtPeaceWithAllMajors() = default;

// Linux XP2 RVA 0x23bee00
// Linux XP2 RVA 0x23beeb0
PlayerIsAtPeaceWithAllMajors::~PlayerIsAtPeaceWithAllMajors() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnPlayerMetHandle.Unsubscribe();
}

// Linux XP2 RVA 0x25c8db0
PlayerIsAtWar::PlayerIsAtWar() = default;

// Linux XP2 RVA 0x23bf1a0
// Linux XP2 RVA 0x23bf220
PlayerIsAtWar::~PlayerIsAtWar() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x25c0ec0
PlayerHasActiveAllianceOfAtLeastLevel::PlayerHasActiveAllianceOfAtLeastLevel(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& world, Int level_q8)
    : Simulation::Requirements::RelationRequirement(std::move(queries), world), level_(level_q8 >> 8) {}

// Linux XP2 RVA 0x25b86b0
PlayerAllianceLevelWithPlayer::PlayerAllianceLevelWithPlayer(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& world, Int level_q8)
    : Simulation::Requirements::RelationRequirement(std::move(queries), world), level_(level_q8 >> 8) {}

// Linux XP2 RVA 0x25c6cc0
PlayerHasManyAlliances::PlayerHasManyAlliances(
    Simulation::Requirements::PlayerQueries queries,
    Simulation::Requirements::RelationQueries& world,
    Int min_owner_q8,
    bool fewer)
    : Simulation::Requirements::RelationRequirement(std::move(queries), world), minimum_(min_owner_q8 >> 8), fewer_(fewer) {}

// Linux XP2 RVA 0x252f510
PlayerIsNeighbor::PlayerIsNeighbor(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::WarQueries& data)
    : Simulation::Requirements::RelationRequirement(std::move(queries), data.world), data_(data) {}

// Linux XP2 RVA 0x25bab70
PlayerAtWarWithNeighbor::PlayerAtWarWithNeighbor(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::WarQueries& data)
    : Simulation::Requirements::RelationRequirement(std::move(queries), data.world), data_(data) {}

// Linux XP2 RVA 0x25bdcc0
PlayerDeclaredWar::PlayerDeclaredWar() = default;

// Linux XP2 RVA 0x23b9730
// Linux XP2 RVA 0x23b97b0
PlayerDeclaredWar::~PlayerDeclaredWar() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2519570
PlayerDealEnacted::PlayerDealEnacted(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations)
    : Simulation::Requirements::RelationRequirement(std::move(queries), relations) {}

// Linux XP2 RVA 0x2537a10
PlayerTurnStarted::PlayerTurnStarted(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations)
    : Simulation::Requirements::RelationRequirement(std::move(queries), relations) {}

// Linux XP2 RVA 0x2538a20
PlayerWithShieldOrOnIt::PlayerWithShieldOrOnIt(
    Simulation::Requirements::PlayerQueries queries, Simulation::Requirements::RelationQueries& relations,
    Int agreement_value_q8)
    : Simulation::Requirements::RelationRequirement(std::move(queries), relations), minimum_(agreement_value_q8 >> 8) {}

// Linux XP2 RVA 0x2378190
bool CultureBombed::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.culture_bombed.Subscribe(
        // Linux XP2 RVA 0x23fedf0
        [this](Int owner, const Simulation::PlotCoord&, const Simulation::PlotCoord&, Int, Int, Int previous) {
            OnCultureBombed(owner, previous);
        });
    return true;
}

// Linux XP2 RVA 0x23782c0
GameEffects::RequirementState CultureBombed::Test() {
    const auto context = queries_.interface_id(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    return context && subject && world_.relations.player(subject->player.id).GetNumTilesCultureBombed(*context) > 0
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2378330
void CultureBombed::OnCultureBombed(Int owner, Int previous) {
    const auto* context = ResolvePlayer(GetContext());
    const auto subject = queries_.interface_id(GetSubject());
    if (context && subject && *subject == owner && context->player.id == previous) Invalidate();
}

// Linux XP2 RVA 0x23835a0
bool PlayerHasMet::OnInitialize(const RequirementParameters& parameters) {
    auto* game = RelationGame(GetContext());
    m_OnHasMetEventHandle.Unsubscribe();
    m_OnHasMetEventHandle = parameters.GameEffects.GetSignals().players_met.SubscribeHandle(
        // Linux XP2 RVA 0x2403330
        [this, game](int a, int b) { OnPlayersMet(SignalPlayer(game, a), SignalPlayer(game, b)); });
    return true;
}

// Linux XP2 RVA 0x23836d0
RequirementState PlayerHasMet::Test() {
    const auto* context = RelationPlayer(GetContext());
    const auto* subject = RelationPlayerInterface(GetSubject());
    const auto* relations = RelationsFor(RelationGame(GetContext()));
    if (!context || !subject || !relations || !relations->valid(context->GetID())) return RequirementState::NotMet;
    return relations->player(context->GetID()).HasMet(int(subject->GetPlayerId()), *relations)
        ? RequirementState::AlwaysMet : RequirementState::NotMet;
}

// Linux XP2 RVA 0x2383750
void PlayerHasMet::OnPlayersMet(PlayerReference a, PlayerReference b) {
    const auto* context = RelationPlayer(GetContext());
    const auto* subject = RelationPlayer(GetSubject());
    if (context && subject && ((context == a && subject == b) || (context == b && subject == a))) Invalidate();
}

// Linux XP2 RVA 0x2387a90
bool PlayerMetXTurnsAgo::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.met.Subscribe(
        // Linux XP2 RVA 0x2404a60
        [this](View a, View b) { OnPlayersMet(a, b); });
    handles_[1] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2404b40
        [this](const Simulation::Requirements::PlayerView* player) { OnPlayerTurnStarted(player); });
    return true;
}

// Linux XP2 RVA 0x2387d00
GameEffects::RequirementState PlayerMetXTurnsAgo::Test() {
    auto* context = ResolvePlayer(GetContext());
    auto other = queries_.interface_id(GetSubject());
    if (!context || !other) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.relations;
    const auto& owner = game.player(context->player.id);
    if (!owner.HasMet(*other, game)) return GameEffects::RequirementState::NotMet;
    const auto met = static_cast<std::uint32_t>(owner.GetMetTurn(*other, game));
    return static_cast<Int>(met + turns_) <= world_.turn ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2387dc0
void PlayerMetXTurnsAgo::OnPlayersMet(View a, View b) {
    if (BothInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x2387e40
void PlayerMetXTurnsAgo::OnPlayerTurnStarted(const Simulation::Requirements::PlayerView* p) {
    auto* a = ResolvePlayer(GetContext());
    auto* b = ResolvePlayer(GetSubject());
    const auto& game = world_.relations;
    if (p && a && b && &p->player == &a->player &&
        game.player(a->player.id).HasMet(b->player.id, game)) Invalidate();
}

// Linux XP2 RVA 0x23b73b0
bool PlayerAtWarAndHaveMet::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x24118b0
        [this](View a, View b, Int type, bool) { OnWarDeclared(a, b, type); });
    handles_[1] = world_.peace.Subscribe(
        // Linux XP2 RVA 0x2411990
        [this](View a, View b) { OnPeaceDeclared(a, b); });
    handles_[2] = world_.met.Subscribe(
        // Linux XP2 RVA 0x2411a70
        [this](View a, View b) { OnPlayerMet(a, b); });
    return true;
}

// Linux XP2 RVA 0x23b7660
GameEffects::RequirementState PlayerAtWarAndHaveMet::Test() {
    const auto* subject = ResolvePlayer(GetSubject());
    const auto* context = ResolvePlayer(GetContext());
    if (!subject || !context) return GameEffects::RequirementState::NotMet;
    const auto pair = std::pair{context->player.id, subject->player.id};
    if (world_.met_at_war.contains(pair)) return GameEffects::RequirementState::AlwaysMet;
    if (!world_.relations.HasMet(pair.first, pair.second)) return GameEffects::RequirementState::NotMet;
    for (Int id : world_.majors) {
        if (world_.relations.IsAtWar(pair.second, id)) {
            world_.met_at_war.insert(pair);
            return GameEffects::RequirementState::AlwaysMet;
        }
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b77a0
void PlayerAtWarAndHaveMet::OnPlayerMet(View a, View b) {
    if (BothInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23b7820
void PlayerAtWarAndHaveMet::OnWarDeclared(View a, View b, Int) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23b7870
void PlayerAtWarAndHaveMet::OnPeaceDeclared(View a, View b) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23be670
bool PlayerIsAtPeace::OnInitialize(const RequirementParameters& parameters) {
    using Simulation::Requirements::SignalPlayer;
    m_minNumberTurns = GameCore::FixedPoint::AsInt(ArgumentProcessor(parameters).GetNumericValue("Min Turns", -256));
    auto& signals = parameters.GameEffects.GetSignals();
    auto* game = Simulation::Requirements::RelationGame(GetContext());
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnPlayerMetHandle.Unsubscribe();
    m_OnPlayerTurnStartedHandle.Unsubscribe();
    m_OnWarDeclaredHandle = signals.war_declared.SubscribeHandle(
        // Linux XP2 RVA 0x2414940
        [this, game](int a, int b, std::uint32_t type, bool) {
            OnWarDeclared(SignalPlayer(game, a), SignalPlayer(game, b), GameCore::WarTypes(type));
        });
    // Linux XP2 RVA 0x2414a20
    auto peace = [this, game](int a, int b) { OnPeaceDeclared(SignalPlayer(game, a), SignalPlayer(game, b)); };
    m_OnPeaceDeclaredHandle = signals.peace_declared.SubscribeHandle(peace);
    m_OnPlayerMetHandle = signals.players_met.SubscribeHandle(peace);
    if (m_minNumberTurns > 0)
        m_OnPlayerTurnStartedHandle = signals.player_turn_start.SubscribeHandle(
            // Linux XP2 RVA 0x2414b00
            [this, game](int player) { OnTurnStarted(SignalPlayer(game, player)); });
    return true;
}

// Linux XP2 RVA 0x23be940
// Linux XP2 RVA 0x23bea10
PlayerIsAtPeace::~PlayerIsAtPeace() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnPlayerMetHandle.Unsubscribe();
    m_OnPlayerTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bea30
RequirementState PlayerIsAtPeace::Test() {
    const auto* a = Simulation::Requirements::RelationPlayer(GetContext());
    const auto* b = Simulation::Requirements::RelationPlayer(GetSubject());
    auto* game = Simulation::Requirements::RelationGame(GetContext());
    if (!a || !b || !game) return RequirementState::NotMet;
    const auto* state = game->player_lifecycle.diplomacy;
    const auto* orders = game->GetSignals().envoys;
    const auto* relations = state ? &state->contacts.relations :
        orders ? &orders->relations :
        game->components ? GameCore::Game::DiplomaticRelations::Get(*game->components) : nullptr;
    const int other = b->GetID();
    if (!relations || !relations->valid(a->GetID()) || !relations->valid(other)) return RequirementState::NotMet;
    const auto& alive = orders ? orders->alive : game->GetAliveIDs();
    const Simulation::Requirements::RelationQueries world{*relations, game->processor.turn, game->GetAliveMajorIDs(),
        [&](int id) { return std::ranges::find(alive, id) != alive.end(); }};
    if (world.IsAtWarWith(a->GetID(), other)) return RequirementState::NotMet;
    const auto& owner = relations->player(a->GetID());
    if (!owner.HasMet(other, *relations)) return RequirementState::NotMet;
    if (m_minNumberTurns < 0) return RequirementState::Met;
    const auto turn = static_cast<std::uint32_t>(game->GetCurrentGameTurn());
    const auto elapsed = static_cast<int>(turn - owner.GetAtWarChangeTurn(other, *relations));
    return elapsed >= m_minNumberTurns ? RequirementState::Met : RequirementState::NotMet;
}

namespace {
bool BothPlayers(const SimpleRequirement& requirement, PlayerReference a, PlayerReference b) {
    const auto* context = Simulation::Requirements::RelationPlayer(requirement.GetContext());
    const auto* subject = Simulation::Requirements::RelationPlayer(requirement.GetSubject());
    return context && subject && (context == a || context == b) && (subject == a || subject == b);
}
}

// Linux XP2 RVA 0x23beb00
void PlayerIsAtPeace::OnWarDeclared(const PlayerReference& a, const PlayerReference& b, GameCore::WarTypes) {
    if (BothPlayers(*this, a, b)) Invalidate();
}

// Linux XP2 RVA 0x23beb80
void PlayerIsAtPeace::OnPeaceDeclared(const PlayerReference& a, const PlayerReference& b) {
    if (BothPlayers(*this, a, b)) Invalidate();
}

// Linux XP2 RVA 0x23bec00
void PlayerIsAtPeace::OnTurnStarted(const PlayerReference& player) {
    if (player && Simulation::Requirements::RelationPlayer(GetContext()) == player) Invalidate();
}

// Linux XP2 RVA 0x23bec60
bool PlayerIsAtPeaceWithAllMajors::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    auto* game = RelationGame(GetContext());
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnPlayerMetHandle.Unsubscribe();
    m_OnWarDeclaredHandle = signals.war_declared.SubscribeHandle(
        // Linux XP2 RVA 0x2414be0
        [this, game](int a, int b, std::uint32_t type, bool) {
            OnWarDeclared(SignalPlayer(game, a), SignalPlayer(game, b), GameCore::WarTypes(type));
        });
    // Linux XP2 RVA 0x2414cc0
    auto peace = [this, game](int a, int b) { OnPeaceDeclared(SignalPlayer(game, a), SignalPlayer(game, b)); };
    m_OnPeaceDeclaredHandle = signals.peace_declared.SubscribeHandle(peace);
    m_OnPlayerMetHandle = signals.players_met.SubscribeHandle(peace);
    return true;
}

// Linux XP2 RVA 0x23beed0
RequirementState PlayerIsAtPeaceWithAllMajors::Test() {
    const auto* context = RelationPlayer(GetContext());
    auto* game = RelationGame(GetContext());
    const auto* relations = RelationsFor(game);
    if (!context || !relations || !relations->valid(context->GetID())) return RequirementState::NotMet;
    return HasMajorWar(*game, *relations, context->GetID()) ? RequirementState::NotMet : RequirementState::Met;
}

// Linux XP2 RVA 0x23bef60
void PlayerIsAtPeaceWithAllMajors::OnWarDeclared(const PlayerReference& a, const PlayerReference& b, GameCore::WarTypes) {
    const auto* context = RelationPlayer(GetContext());
    if (context && (context == a || context == b)) Invalidate();
}

// Linux XP2 RVA 0x23befb0
void PlayerIsAtPeaceWithAllMajors::OnPeaceDeclared(const PlayerReference& a, const PlayerReference& b) {
    const auto* context = RelationPlayer(GetContext());
    if (context && (context == a || context == b)) Invalidate();
}

// Linux XP2 RVA 0x23bf020
bool PlayerIsAtWar::OnInitialize(const RequirementParameters& parameters) {
    const auto* subject = RelationPlayerInterface(GetSubject());
    m_Player = subject ? subject->GetPlayerId() : GameCore::PlayerTypes(-1);
    auto& signals = parameters.GameEffects.GetSignals();
    auto* game = RelationGame(GetSubject());
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnWarDeclaredHandle = signals.war_declared.SubscribeHandle(
        // Linux XP2 RVA 0x2414da0
        [this, game](int a, int b, std::uint32_t, bool) { OnWar(SignalPlayer(game, a), SignalPlayer(game, b)); });
    m_OnPeaceDeclaredHandle = signals.peace_declared.SubscribeHandle(
        // Linux XP2 RVA 0x2414e80
        [this, game](int a, int b) { OnWar(SignalPlayer(game, a), SignalPlayer(game, b)); });
    return true;
}

// Linux XP2 RVA 0x23bf240
RequirementState PlayerIsAtWar::Test() {
    auto* game = RelationGame(GetSubject());
    const auto* relations = RelationsFor(game);
    return relations && relations->valid(int(m_Player)) && HasMajorWar(*game, *relations, int(m_Player))
        ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bf270
void PlayerIsAtWar::OnWar(const PlayerReference& a, const PlayerReference& b) {
    if ((a && a->GetID() == int(m_Player)) || (b && b->GetID() == int(m_Player))) Invalidate();
}

// Linux XP2 RVA 0x23bbca0
bool PlayerHasActiveAllianceOfAtLeastLevel::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.ended.Subscribe(
        // Linux XP2 RVA 0x2413750
        [this](View a, View b, Int) { OnAllianceUpdated(a.player.id, b.player.id); });
    handles_[1] = world_.allied.Subscribe(
        // Linux XP2 RVA 0x2413850
        [this](View a, View b, Int) { OnAllianceUpdated(a.player.id, b.player.id); });
    handles_[2] = world_.leveled.Subscribe(
        // Linux XP2 RVA 0x2413950
        [this](View a, View b, Int) { OnAllianceUpdated(a.player.id, b.player.id); });
    return true;
}

// Linux XP2 RVA 0x23bbef0
GameEffects::RequirementState PlayerHasActiveAllianceOfAtLeastLevel::Test() {
    const auto* subject = ResolvePlayer(GetSubject());
    if (!subject) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.relations;
    const auto& owner = game.player(subject->player.id);
    for (Int id : world_.majors) {
        if (owner.GetAllianceLevelWithPlayer(id, game) >= level_ && owner.HasAllied(id, game)) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bbfb0
void PlayerHasActiveAllianceOfAtLeastLevel::OnAllianceUpdated(Int a, Int b) {
    const auto* p = ResolvePlayer(GetSubject());
    if (p && (p->player.id == a || p->player.id == b)) Invalidate();
}

// Linux XP2 RVA 0x23b6f00
bool PlayerAllianceLevelWithPlayer::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.leveled.Subscribe(
        // Linux XP2 RVA 0x24116d0
        [this](View a, View b, Int level) { OnAllianceLevelIncreased(a.player.id, b.player.id, level); });
    return true;
}

// Linux XP2 RVA 0x23b7030
GameEffects::RequirementState PlayerAllianceLevelWithPlayer::Test() {
    const auto* emergency = world_.emergency ? world_.emergency(GetContext()) : nullptr;
    const auto* subject = ResolvePlayer(GetSubject());
    if (!emergency || !subject) return GameEffects::RequirementState::NotMet;
    const auto& game = world_.relations;
    const auto& owner = game.player(subject->player.id);
    for (auto id : emergency->GetData(1))
        if (owner.GetAllianceLevelWithPlayer(static_cast<Int>(id), game) >= level_) return GameEffects::RequirementState::Met;
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b7100
void PlayerAllianceLevelWithPlayer::OnAllianceLevelIncreased(Int a, Int b, Int) {
    const auto owner = queries_.interface_id(GetContext());
    if (queries_.interface_id(GetSubject()) == b && owner == a) Invalidate();
}

// Linux XP2 RVA 0x23be120
bool PlayerHasManyAlliances::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    if (minimum_ < 0) minimum_ = -minimum_;
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2414780
        [this](const Simulation::Requirements::PlayerView* player) { if (player) OnTurnStarted(*player); });
    return true;
}

// Linux XP2 RVA 0x23be310
GameEffects::RequirementState PlayerHasManyAlliances::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b) return GameEffects::RequirementState::NotMet;
    const Int owner = world_.GetNumAlliances(a->player.id);
    if (owner < minimum_) return GameEffects::RequirementState::NotMet;
    return (world_.GetNumAlliances(b->player.id) < owner) == fewer_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23be3b0
void PlayerHasManyAlliances::OnTurnStarted(View player) {
    const auto* a = ResolvePlayer(GetContext());
    if (a && a->player.id == player.player.id) Invalidate();
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

// Linux XP2 RVA 0x2aaba30
std::int32_t WarQueries::IsFightingJointWarAgainst(Int actor, Int target) const {
    for (Int id : wars.treaties().alive) {
        if (id == actor || id == target || !world.alive(id)) continue;
        if (world.relations.GetJointWarTarget(actor, id) == target) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x2aabb80
bool WarQueries::IsFightingAnyJointWarWith(const GameCore::Game::DiplomaticRelations& relations, Int actor, Int other) {
    return relations.GetJointWarTarget(actor, other) != -1;
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23865e0
bool PlayerIsNeighbor::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.built.Subscribe(
        // Linux XP2 RVA 0x2404420
        [this](const Simulation::WorkerCityID* city, bool) { if (city) OnCityChanged(*city); });
    handles_[1] = queries_.signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2404510
        [this](const Simulation::WorkerCityID* city) { if (city) OnCityChanged(*city); });
    return true;
}

// Linux XP2 RVA 0x2386720
GameEffects::RequirementState PlayerIsNeighbor::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    return context && subject && data_.wars.AreAdjacentEmpires(context->player.id, subject->player.id)
        ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2386790
void PlayerIsNeighbor::OnCityChanged(const Simulation::WorkerCityID& city) {
    if (Involves(city.owner)) Invalidate();
}

// Linux XP2 RVA 0x23b7ba0
bool PlayerAtWarWithNeighbor::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x2411c30
        [this](View a, View b, Int, bool) { OnWarStateChanged(a, b); });
    handles_[1] = world_.peace.Subscribe(
        // Linux XP2 RVA 0x2411d10
        [this](View a, View b) { OnWarStateChanged(a, b); });
    return true;
}

// Linux XP2 RVA 0x23b7d80
GameEffects::RequirementState PlayerAtWarWithNeighbor::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const Int player = subject->player.id;
    for (Int other : world_.majors) {
        if (!world_.IsAtWarWith(player, other) || !data_.wars.AreAdjacentEmpires(player, other)) continue;
        if (data_.IsFightingJointWarAgainst(player, other) == context->player.id) continue;
        const auto* e = data_.emergencies.GetEmergency(other, -1);
        if (!e || !e->ContainsPlayerID(context->player.id)) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b7ec0
void PlayerAtWarWithNeighbor::OnWarStateChanged(View a, View b) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23b9440
bool PlayerDeclaredWar::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_mustHaveMet = args.GetBooleanValue("WhileMet", false);
    m_excludeJointEmergencies = args.GetBooleanValue("ExcludeEmergencies", false);
    m_neededWarType = GameCore::WarTypes(-1);
    const auto war = args.GetStringValue("WarType", "");
    if (war == "SURPRISE_WAR") m_neededWarType = GameCore::WarTypes(Simulation::Diplomacy::War::surprise);
    else if (war == "JOINT_WAR") m_neededWarType = GameCore::WarTypes(Simulation::Diplomacy::War::joint);
    m_localPlayerWatch = GameCore::PlayerTypes(-1);
    auto& signals = parameters.GameEffects.GetSignals();
    auto* game = RelationGame(GetContext());
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
    m_OnWarDeclaredHandle = signals.war_declared.SubscribeHandle(
        // Linux XP2 RVA 0x24125d0
        [this, game](int a, int b, std::uint32_t type, bool) {
            OnWarDeclared(SignalPlayer(game, a), SignalPlayer(game, b), GameCore::WarTypes(type));
        });
    m_OnPeaceDeclaredHandle = signals.peace_declared.SubscribeHandle(
        // Linux XP2 RVA 0x24126b0
        [this, game](int a, int b) { OnPeaceDeclared(SignalPlayer(game, a), SignalPlayer(game, b)); });
    return true;
}

// Linux XP2 RVA 0x23b97d0
RequirementState PlayerDeclaredWar::Test() {
    const auto* context = RelationPlayer(GetContext());
    const auto* subject = RelationPlayer(GetSubject());
    auto* game = RelationGame(GetContext());
    const auto* relations = RelationsFor(game);
    if (!context || !subject || !relations) return RequirementState::NotMet;
    const int observer = context->GetID(), player = subject->GetID();
    if (observer == player) return RequirementState::NeverMet;
    const int filter = int(std::exchange(m_localPlayerWatch, GameCore::PlayerTypes(-1)));
    if (!relations->valid(observer) || !relations->valid(player)) return RequirementState::NotMet;
    if (m_mustHaveMet && !relations->player(observer).HasMet(player, *relations)) return RequirementState::NotMet;
    const int type = int(m_neededWarType);
    for (int other : game->GetAliveIDs()) {
        if (other == player || (filter != -1 && filter != other)) continue;
        if (type != -1 && relations->GetWarType(player, other) != type) continue;
        if (type == Simulation::Diplomacy::War::joint) {
            if (other != observer && Simulation::Requirements::WarQueries::IsFightingAnyJointWarWith(
                    *relations, observer, player)) return RequirementState::Met;
        } else if (relations->StartedWarWith(player, other) &&
                   (type == -1 || relations->GetWarType(player, other) == type)) {
            return RequirementState::Met;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b9990
void PlayerDeclaredWar::OnWarDeclared(const PlayerReference& actor, const PlayerReference& target, GameCore::WarTypes type) {
    if ((int(m_neededWarType) != -1 && type != m_neededWarType) ||
        !actor || !target || RelationPlayer(GetSubject()) != actor) return;
    m_localPlayerWatch = GameCore::PlayerTypes(target->GetID());
    if (m_excludeJointEmergencies) {
        auto* game = RelationGame(GetContext());
        const auto* manager = game && game->components ? GameCore::Emergency::Manager::Get(*game->components) : nullptr;
        const auto* event = manager ? manager->Session().emergencies.GetEmergency(target->GetID(), -1) : nullptr;
        const auto* context = RelationPlayer(GetContext());
        if (event && event->ContainsPlayerID(actor->GetID()) && context && event->ContainsPlayerID(context->GetID()))
            return;
    }
    Invalidate();
}

// Linux XP2 RVA 0x23b9a80
void PlayerDeclaredWar::OnPeaceDeclared(const PlayerReference& a, const PlayerReference& b) {
    const auto* subject = RelationPlayer(GetSubject());
    if (!subject || !a || !b) return;
    if (subject == a) m_localPlayerWatch = GameCore::PlayerTypes(b->GetID());
    else if (subject == b) m_localPlayerWatch = GameCore::PlayerTypes(a->GetID());
    else return;
    Invalidate();
}

// Linux XP2 RVA 0x237d0d0
std::string_view PlayerDealEnacted::GetTypeName() { return "REQUIREMENT_PLAYER_DEAL_ENACTED"; }

// Linux XP2 RVA 0x237d0f0
bool PlayerDealEnacted::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.deal_enacted.Subscribe(
        // Linux XP2 RVA 0x2400430
        [this](Int a, Int b, const GameCore::Diplomacy::Deal::Instance& terms) { OnDealEnacted(a, b, terms); });
    return true;
}

// Linux XP2 RVA 0x237d220
GameEffects::RequirementState PlayerDealEnacted::Test() { return GameEffects::RequirementState::Met; }

// Linux XP2 RVA 0x237d230
void PlayerDealEnacted::OnDealEnacted(Int first, Int second, const GameCore::Diplomacy::Deal::Instance&) {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    const Int a = context ? context->player.id : -1;
    const Int b = subject ? subject->player.id : -1;
    if (a != b && (a == first || a == second) && (b == first || b == second)) Invalidate();
}

// Linux XP2 RVA 0x23892a0
std::string_view PlayerTurnStarted::GetTypeName() { return "REQUIREMENT_PLAYER_TURN_STARTED"; }

// Linux XP2 RVA 0x23892c0
bool PlayerTurnStarted::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2405240
        [this](const Simulation::Requirements::PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x23893f0
GameEffects::RequirementState PlayerTurnStarted::Test() { return GameEffects::RequirementState::Met; }

// Linux XP2 RVA 0x2389400
void PlayerTurnStarted::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    (void)ResolvePlayer(GetSubject());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23895c0
std::string_view PlayerWithShieldOrOnIt::GetTypeName() { return "REQUIREMENT_PLAYER_WITH_SHIELD_OR_ON_IT"; }

// Linux XP2 RVA 0x23895e0
bool PlayerWithShieldOrOnIt::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.deal_enacted.Subscribe(
        // Linux XP2 RVA 0x2405320
        [this](Int a, Int b, const GameCore::Diplomacy::Deal::Instance& terms) { OnDealEnacted(a, b, terms); });
    handles_[1] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2405400
        [this](const Simulation::Requirements::PlayerView* p) { OnPlayerTurnStart(p); });
    return true;
}

// Linux XP2 RVA 0x2389840
GameEffects::RequirementState PlayerWithShieldOrOnIt::Test() { return GameEffects::RequirementState::Met; }

// Linux XP2 RVA 0x2389850
void PlayerWithShieldOrOnIt::OnPlayerTurnStart(const Simulation::Requirements::PlayerView* player) {
    const auto* context = ResolvePlayer(GetContext());
    (void)ResolvePlayer(GetSubject());
    if (context && player && context->player.id == player->player.id) Invalidate();
}

// Linux XP2 RVA 0x23898c0
void PlayerWithShieldOrOnIt::OnDealEnacted(Int first, Int second, const GameCore::Diplomacy::Deal::Instance& terms) {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return;
    const Int player = subject->player.id;
    if (player != first && player != second) return;
    bool peace = false;
    Int value = 0;
    for (const auto& item : terms.GetItems()) {
        if (item->GetSubType() == GameCore::Diplomacy::Deal::Item::Agreements::peace) peace = true;
        else if (item->GetFromPlayer() == player) value = 10;
    }
    if (peace && value > minimum_ && world_.add_incursion)
        world_.add_incursion(context->player.id, player, 0xc704ab6bu, world_.turn);
}

// Linux XP2 RVA 0x2378170
const char* CultureBombed::GetTypeName() { return "REQUIREMENT_CULTURE_BOMBED"; }

// Linux XP2 RVA 0x2378180
void CultureBombed::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b6ee0
const char* PlayerAllianceLevelWithPlayer::GetTypeName() { return "REQUIREMENT_PLAYER_IS_AT_LEAST_ALLIANCE_LEVEL_WITH_EMERGENCY_PLAYER"; }

// Linux XP2 RVA 0x23b6ef0
void PlayerAllianceLevelWithPlayer::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b7390
const char* PlayerAtWarAndHaveMet::GetTypeName() { return "REQUIREMENT_PLAYER_AT_WAR_AND_HAS_MET"; }

// Linux XP2 RVA 0x23b73a0
void PlayerAtWarAndHaveMet::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b7b80
const char* PlayerAtWarWithNeighbor::GetTypeName() { return "REQUIREMENT_PLAYER_AT_WAR_WITH_NEIGHBOR"; }

// Linux XP2 RVA 0x23b7b90
void PlayerAtWarWithNeighbor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x237d0e0
void PlayerDealEnacted::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b9420
const char* PlayerDeclaredWar::GetTypeName() { return "REQUIREMENT_PLAYER_DECLARED_WAR"; }

// Linux XP2 RVA 0x23b9430
void PlayerDeclaredWar::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bbc80
const char* PlayerHasActiveAllianceOfAtLeastLevel::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_ACTIVE_ALLIANCE_OF_AT_LEAST_LEVEL"; }

// Linux XP2 RVA 0x23bbc90
void PlayerHasActiveAllianceOfAtLeastLevel::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23be100
const char* PlayerHasManyAlliances::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MANY_ALLIANCES"; }

// Linux XP2 RVA 0x23be110
void PlayerHasManyAlliances::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2383580
const char* PlayerHasMet::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MET"; }

// Linux XP2 RVA 0x2383590
void PlayerHasMet::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23be650
const char* PlayerIsAtPeace::GetTypeName() { return "REQUIREMENT_PLAYER_IS_AT_PEACE"; }

// Linux XP2 RVA 0x23be660
void PlayerIsAtPeace::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bec40
const char* PlayerIsAtPeaceWithAllMajors::GetTypeName() { return "REQUIREMENT_PLAYER_IS_AT_PEACE_WITH_ALL_MAJORS"; }

// Linux XP2 RVA 0x23bec50
void PlayerIsAtPeaceWithAllMajors::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bf000
const char* PlayerIsAtWar::GetTypeName() { return "REQUIREMENT_PLAYER_IS_AT_WAR"; }

// Linux XP2 RVA 0x23bf010
void PlayerIsAtWar::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2386520
const char* PlayerIsNeighbor::GetTypeName() { return "REQUIREMENT_PLAYER_IS_NEIGHBOR"; }

// Linux XP2 RVA 0x23865d0
void PlayerIsNeighbor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2387a70
const char* PlayerMetXTurnsAgo::GetTypeName() { return "REQUIREMENT_PLAYER_MET_X_TURNS_AGO"; }

// Linux XP2 RVA 0x2387a80
void PlayerMetXTurnsAgo::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23892b0
void PlayerTurnStarted::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23895d0
void PlayerWithShieldOrOnIt::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
