#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Requirements/PlayerIsSuzerainOfX.hpp"
#include "GameEffects/Requirements/Envoy.hpp"

#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Stats.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bd290
bool PlayerHasGivenInfluenceTokens::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = envoys_.token.Subscribe(
        // Linux XP2 RVA 0x2414160
        [this](View a, View b, Int, Int, bool) { OnPlayerGaveInfluenceToken(a, b); });
    return true;
}

// Linux XP2 RVA 0x23bd440
GameEffects::RequirementState PlayerHasGivenInfluenceTokens::Test() {
    auto* receiver = ResolvePlayer(GetContext());
    auto* sender = ResolvePlayer(GetSubject());
    return receiver && sender &&
           envoys_.orders.GetTokensReceived(receiver->player.id, sender->player.id) >= minimum_
        ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bd4e0
void PlayerHasGivenInfluenceTokens::OnPlayerGaveInfluenceToken(View, View receiver) {
    auto* p = ResolvePlayer(GetContext());
    if (p && p->player.id == receiver.player.id) Invalidate();
}

// Linux XP2 RVA 0x23c0630
bool PlayerIsSuzerain::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = envoys_.token.Subscribe(
        // Linux XP2 RVA 0x24153d0
        [this](View a, View b, Int, Int, bool) { OnPlayerGaveInfluenceToken(a, b); });
    // Linux XP2 RVA 0x24154b0
    auto changed = [this](View a, View b, Int) { OnAllianceChanged(a.player.id, b.player.id); };
    handles_[1] = world_.ended.Subscribe(changed);
    handles_[2] = world_.allied.Subscribe(changed);
    handles_[3] = world_.leveled.Subscribe(
        // Linux XP2 RVA 0x24155b0
        [this](View a, View b, Int) { OnAllianceChanged(a.player.id, b.player.id); });
    return true;
}

// Linux XP2 RVA 0x23c0960
GameEffects::RequirementState PlayerIsSuzerain::Test() {
    auto* city = ResolvePlayer(GetContext());
    auto* subject = ResolvePlayer(GetSubject());
    if (!city || !subject) return GameEffects::RequirementState::NeverMet;
    const Int player = subject->player.id;
    if (envoys_.orders.players.at(player).kind != Simulation::Influence::Kind::major) return GameEffects::RequirementState::NeverMet;
    const Int suzerain = envoys_.orders.GetSuzerain(city->player.id);
    if (suzerain == -1) return GameEffects::RequirementState::NotMet;
    return suzerain == player || world_.relations.SharesSuzerain(suzerain, player) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c0a50
void PlayerIsSuzerain::OnPlayerGaveInfluenceToken(View, View receiver) {
    if (queries_.interface_id(GetContext()) == receiver.player.id) Invalidate();
}

// Linux XP2 RVA 0x23c0aa0
void PlayerIsSuzerain::OnAllianceChanged(Int a, Int b) {
    const auto* p = ResolvePlayer(GetContext());
    if (!p) return;
    const Int id = envoys_.orders.GetSuzerain(p->player.id);
    if (id == a || id == b) Invalidate();
}

// Linux XP2 RVA 0x23c0b20
bool PlayerIsSuzerainXType::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = envoys_.token.Subscribe(
        // Linux XP2 RVA 0x24156b0
        [this](View a, View b, Int, Int, bool) { OnPlayerGaveInfluenceToken(a, b); });
    return true;
}

// Linux XP2 RVA 0x23c0d20
GameEffects::RequirementState PlayerIsSuzerainXType::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    if (!p) return GameEffects::RequirementState::NotMet;
    Int count = 0;
    for (Int id : envoys_.orders.alive) {
        if (envoys_.orders.players.at(id).kind != Simulation::Influence::Kind::minor ||
            envoys_.orders.GetSuzerain(id) != p->player.id) continue;
        if (queries_.configuration && envoys_.inherited_leader) {
            const auto leader = queries_.configuration->GetPlayerConfiguration(id).leader;
            if (envoys_.inherited_leader(leader) == leader_) ++count;
        }
        // Even a zero threshold is checked only inside the suzerain branch.
        if (count >= amount_) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c0e50
void PlayerIsSuzerainXType::OnPlayerGaveInfluenceToken(View, View) {
    Invalidate();
}

// Linux XP2 RVA 0x23f3c70
bool PlayerIsSuzerainBonusEnabled::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = envoys_.disabled.Subscribe(
        // Linux XP2 RVA 0x241a980
        [this](const Simulation::Requirements::PlayerView* p, bool) { OnPlayerSuzerainUniqueBonusDisableChanged(p, false); });
    return true;
}

// Linux XP2 RVA 0x23f3da0
GameEffects::RequirementState PlayerIsSuzerainBonusEnabled::Test() {
    const auto* p = ResolvePlayer(GetContext());
    if (!p) return GameEffects::RequirementState::NeverMet;
    return envoys_.orders.IsSuzerainUniqueBonusDisabled(p->player.id) ? GameEffects::RequirementState::NotMet : GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x23f3de0
void PlayerIsSuzerainBonusEnabled::OnPlayerSuzerainUniqueBonusDisableChanged(const Simulation::Requirements::PlayerView* p, bool) {
    if (p && queries_.interface_id(GetContext()) == p->player.id) Invalidate();
}

// Linux XP2 RVA 0x237c380
bool PlayerCityStateProtector::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2400190
        [this](const Simulation::Requirements::PlayerView* p) { if (p) OnTurnStarted(*p); });
    return true;
}

// Linux XP2 RVA 0x237c5e0
GameEffects::RequirementState PlayerCityStateProtector::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b || a->player.id == b->player.id || !envoys_.statistics) return GameEffects::RequirementState::NotMet;
    const auto* stats = envoys_.statistics(a->player.id);
    if (!stats) return GameEffects::RequirementState::NotMet;
    const Int count = stats->GetMetCityStateWarCounts(b->player.id);
    if (!bounds_.no_lower && count < (bounds_.lower_q8 >> 8)) return GameEffects::RequirementState::NotMet;
    if (!bounds_.no_upper && count > (bounds_.upper_q8 >> 8)) return GameEffects::RequirementState::NotMet;
    return GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x237c6a0
void PlayerCityStateProtector::OnTurnStarted(View player) {
    const auto* p = ResolvePlayer(GetContext());
    if (p && p->player.id == player.player.id) Invalidate();
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

// Linux XP2 RVA 0x2aacc20
bool EnvoyQueries::HasConqueredMinor(Int subject) const {
    const auto& src = world.relations.sources.at(subject);
    if (!src.cities) return false;
    auto taken = [this](const GameCore::City::Instance& city) {
        const Int original = city.identity.original_owner;
        if (city.key.owner == original) return false;
        const auto kind = orders.players.at(original).kind;
        return kind != Influence::Kind::major && kind != Influence::Kind::barbarian;
    };
    if (src.roster) {
        for (Int id : src.roster->city_order)
            if (taken(src.cities->cities.at(id))) return true;
    } else {
        for (const auto& [id, city] : src.cities->cities)
            if (taken(city)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2aacd00
bool EnvoyQueries::HasActiveDOWOnMinor(Int subject) const {
    for (Int other : orders.alive) {
        if (subject == other || !world.IsAtWarWith(subject, other)) continue;
        const auto kind = orders.players.at(other).kind;
        if (kind != Influence::Kind::barbarian && kind != Influence::Kind::major &&
            kind != Influence::Kind::free_cities) return true;
    }
    return false;
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b8c40
bool PlayerCompetingMinors::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = envoys_.token.Subscribe(
        // Linux XP2 RVA 0x2412250
        [this](View a, View b, Int amount, Int, bool) { OnPlayerGaveInfluenceToken(a, b, amount); });
    return true;
}

// Linux XP2 RVA 0x23b8df0
GameEffects::RequirementState PlayerCompetingMinors::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const Int player = subject->player.id;
    const auto& orders = envoys_.orders;
    for (Int id : orders.alive) {
        if (id == context->player.id || orders.players.at(id).kind != Simulation::Influence::Kind::minor) continue;
        const Int tokens = orders.GetTokensReceived(id, context->player.id);
        if (!tokens) continue;
        const auto product = static_cast<Int>(static_cast<std::uint32_t>(tokens) * percent_);
        if (orders.GetTokensReceived(id, player) > product / 100) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b8f20
void PlayerCompetingMinors::OnPlayerGaveInfluenceToken(View sender, View, Int) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && &subject->player == &sender.player) Invalidate();
}

// Linux XP2 RVA 0x23c1720
bool PlayerNotCompetingMinors::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = envoys_.token.Subscribe(
        // Linux XP2 RVA 0x2415a30
        [this](View a, View b, Int amount, Int, bool) { OnPlayerGaveInfluenceToken(a, b, amount); });
    return true;
}

// Linux XP2 RVA 0x23c1850
GameEffects::RequirementState PlayerNotCompetingMinors::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const Int player = subject->player.id;
    const auto& orders = envoys_.orders;
    for (Int id : orders.alive) {
        const auto kind = orders.players.at(id).kind;
        if (kind == Simulation::Influence::Kind::major || kind == Simulation::Influence::Kind::barbarian) continue;
        if (orders.GetTokensReceived(id, context->player.id) && orders.GetTokensReceived(id, player) > 0)
            return GameEffects::RequirementState::NotMet;
    }
    return GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x23c1980
void PlayerNotCompetingMinors::OnPlayerGaveInfluenceToken(View sender, View, Int) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && &subject->player == &sender.player) Invalidate();
}

// Linux XP2 RVA 0x23b8f80
bool PlayerConqueringAllyingMinors::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x2412330
        [this](View a, View b, Int type, bool) { OnWarDeclared(a, b, type); });
    handles_[1] = world_.peace.Subscribe(
        // Linux XP2 RVA 0x2412410
        [this](View a, View b) { OnPeaceDeclared(a, b); });
    handles_[2] = envoys_.token.Subscribe(
        // Linux XP2 RVA 0x24124f0
        [this](View a, View b, Int amount, Int, bool) { OnPlayerGaveInfluenceToken(a, b, amount); });
    return true;
}

// Linux XP2 RVA 0x23b9220
GameEffects::RequirementState PlayerConqueringAllyingMinors::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const Int player = subject->player.id;
    const auto& orders = envoys_.orders;
    if (envoys_.HasActiveDOWOnMinor(player) || envoys_.HasConqueredMinor(player)) return GameEffects::RequirementState::Met;
    for (Int id : orders.alive) {
        const auto kind = orders.players.at(id).kind;
        if (kind == Simulation::Influence::Kind::major || kind == Simulation::Influence::Kind::barbarian) continue;
        if (orders.GetSuzerain(id) == player) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b9340
void PlayerConqueringAllyingMinors::OnWarDeclared(View a, View b, Int) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23b9390
void PlayerConqueringAllyingMinors::OnPeaceDeclared(View a, View b) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23b93e0
void PlayerConqueringAllyingMinors::OnPlayerGaveInfluenceToken(View sender, View, Int) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && &subject->player == &sender.player) Invalidate();
}

// Linux XP2 RVA 0x23c19e0
bool PlayerNotInvolvedMinors::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = world_.war.Subscribe(
        // Linux XP2 RVA 0x2415b10
        [this](View a, View b, Int type, bool) { OnWarDeclared(a, b, type); });
    handles_[1] = world_.peace.Subscribe(
        // Linux XP2 RVA 0x2415bf0
        [this](View a, View b) { OnPeaceDeclared(a, b); });
    handles_[2] = envoys_.token.Subscribe(
        // Linux XP2 RVA 0x2415cd0
        [this](View a, View b, Int amount, Int, bool) { OnPlayerGaveInfluenceToken(a, b, amount); });
    return true;
}

// Linux XP2 RVA 0x23c1c80
GameEffects::RequirementState PlayerNotInvolvedMinors::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return GameEffects::RequirementState::NotMet;
    const Int player = subject->player.id;
    const auto& orders = envoys_.orders;
    if (envoys_.HasActiveDOWOnMinor(player) || envoys_.HasConqueredMinor(player)) return GameEffects::RequirementState::NotMet;
    for (Int id : orders.alive) {
        const auto kind = orders.players.at(id).kind;
        if (kind == Simulation::Influence::Kind::major || kind == Simulation::Influence::Kind::barbarian) continue;
        if (orders.GetSuzerain(id) == player) return GameEffects::RequirementState::NotMet;
    }
    return GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x23c1d90
void PlayerNotInvolvedMinors::OnWarDeclared(View a, View b, Int) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23c1de0
void PlayerNotInvolvedMinors::OnPeaceDeclared(View a, View b) {
    if (SubjectInPair(a, b)) Invalidate();
}

// Linux XP2 RVA 0x23c1e30
void PlayerNotInvolvedMinors::OnPlayerGaveInfluenceToken(View sender, View, Int) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && &subject->player == &sender.player) Invalidate();
}

// Linux XP2 RVA 0x2386cd0
bool PlayerIsSuzerainOfX::OnInitialize(const Simulation::Requirements::Parameters& p) {
    GameEffects::ArgumentProcessor args(p.definition->GetArguments(), {});
    std::string leader;
    m_eLeaderType = -1;
    if (queries_.configuration && args.TryGetValue("LeaderType", leader)) {
        const auto& rows = queries_.configuration->leaders;
        auto it = rows.find(GameCore::Utilities::MakeHash(leader.c_str()));
        if (it != rows.end()) m_eLeaderType = it->second;
    }
    Disconnect();
    handles_[0] = envoys_.token.Subscribe(
        // Linux XP2 RVA 0x24047a0
        [this](View a, View b, Int, Int, bool) { OnPlayerGaveInfluenceToken(a, b); });
    return true;
}

// Linux XP2 RVA 0x2386e70
GameEffects::RequirementState PlayerIsSuzerainOfX::Test() {
    auto id = queries_.interface_id(GetSubject());
    if (!id) id = queries_.interface_id(GetContext());
    const auto* player = id ? queries_.player(*id) : nullptr;
    if (!player || !queries_.configuration) return GameEffects::RequirementState::NotMet;
    const auto& config = *queries_.configuration;
    for (Int minor : envoys_.orders.alive) {
        if (envoys_.orders.players.at(minor).kind != Simulation::Influence::Kind::minor ||
            envoys_.orders.GetSuzerain(minor) != player->player.id) continue;
        const auto leader = config.GetPlayerConfiguration(minor).leader;
        const auto it = config.leaders.find(leader);
        if (it != config.leaders.end() && it->second == m_eLeaderType) return GameEffects::RequirementState::Met;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2386fa0
void PlayerIsSuzerainOfX::OnPlayerGaveInfluenceToken(View, View) {
    Invalidate();
}

// Linux XP2 RVA 0x237c360
const char* PlayerCityStateProtector::GetTypeName() { return "REQUIREMENT_PLAYER_CITY_STATE_PROTECTOR"; }

// Linux XP2 RVA 0x237c370
void PlayerCityStateProtector::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b8c20
const char* PlayerCompetingMinors::GetTypeName() { return "REQUIREMENT_PLAYER_COMPETING_MINORS"; }

// Linux XP2 RVA 0x23b8c30
void PlayerCompetingMinors::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b8f60
const char* PlayerConqueringAllyingMinors::GetTypeName() { return "REQUIREMENT_PLAYER_CONQUERING_ALLYING_MINORS"; }

// Linux XP2 RVA 0x23b8f70
void PlayerConqueringAllyingMinors::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bd270
const char* PlayerHasGivenInfluenceTokens::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GIVEN_INFLUENCE_TOKENS"; }

// Linux XP2 RVA 0x23bd280
void PlayerHasGivenInfluenceTokens::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c0610
const char* PlayerIsSuzerain::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SUZERAIN"; }

// Linux XP2 RVA 0x23c0620
void PlayerIsSuzerain::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23f3c50
const char* PlayerIsSuzerainBonusEnabled::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SUZERAIN_BONUS_ENABLED"; }

// Linux XP2 RVA 0x23f3c60
void PlayerIsSuzerainBonusEnabled::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c0b00
const char* PlayerIsSuzerainXType::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SUZERAIN_X_TYPE"; }

// Linux XP2 RVA 0x23c0b10
void PlayerIsSuzerainXType::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c1700
const char* PlayerNotCompetingMinors::GetTypeName() { return "REQUIREMENT_PLAYER_NOT_COMPETING_MINORS"; }

// Linux XP2 RVA 0x23c1710
void PlayerNotCompetingMinors::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c19c0
const char* PlayerNotInvolvedMinors::GetTypeName() { return "REQUIREMENT_PLAYER_NOT_INVOLVED_MINORS"; }

// Linux XP2 RVA 0x23c19d0
void PlayerNotInvolvedMinors::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
