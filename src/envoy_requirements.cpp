#include "c6/starting_grants.hpp"
#include "c6/modifier_arguments.hpp"
#include "c6/requirements/game_effects_requirements_player_is_suzerain_of_x.hpp"
#include "c6/envoy_requirements.hpp"

#include "c6/envoy_orders.hpp"
#include "c6/found_city.hpp"
#include "c6/relations.hpp"
#include "c6/stats.hpp"

namespace c6::requirements {

// Linux XP2 RVA 0x23bd290
bool PlayerHasGivenInfluenceTokens::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = envoys_.token.Subscribe(
        // Linux XP2 RVA 0x2414160
        [this](View a, View b, Int, Int, bool) { OnPlayerGaveInfluenceToken(a, b); });
    return true;
}

// Linux XP2 RVA 0x23bd440
State PlayerHasGivenInfluenceTokens::Test() {
    auto* receiver = ResolvePlayer(GetContext());
    auto* sender = ResolvePlayer(GetSubject());
    return receiver && sender &&
           envoys_.orders.GetTokensReceived(receiver->player.id, sender->player.id) >= minimum_
        ? Met : NotMet;
}

// Linux XP2 RVA 0x23bd4e0
void PlayerHasGivenInfluenceTokens::OnPlayerGaveInfluenceToken(View, View receiver) {
    auto* p = ResolvePlayer(GetContext());
    if (p && p->player.id == receiver.player.id) Invalidate();
}

// Linux XP2 RVA 0x23c0630
bool PlayerIsSuzerain::OnInitialize(const Parameters&) {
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
State PlayerIsSuzerain::Test() {
    auto* city = ResolvePlayer(GetContext());
    auto* subject = ResolvePlayer(GetSubject());
    if (!city || !subject) return NeverMet;
    const Int player = subject->player.id;
    if (envoys_.orders.players.at(player).kind != influence::Kind::major) return NeverMet;
    const Int suzerain = envoys_.orders.GetSuzerain(city->player.id);
    if (suzerain == -1) return NotMet;
    return suzerain == player || world_.relations.SharesSuzerain(suzerain, player) ? Met : NotMet;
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
bool PlayerIsSuzerainXType::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = envoys_.token.Subscribe(
        // Linux XP2 RVA 0x24156b0
        [this](View a, View b, Int, Int, bool) { OnPlayerGaveInfluenceToken(a, b); });
    return true;
}

// Linux XP2 RVA 0x23c0d20
State PlayerIsSuzerainXType::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    if (!p) return NotMet;
    Int count = 0;
    for (Int id : envoys_.orders.alive) {
        if (envoys_.orders.players.at(id).kind != influence::Kind::minor ||
            envoys_.orders.GetSuzerain(id) != p->player.id) continue;
        if (queries_.configuration && envoys_.inherited_leader) {
            const auto leader = queries_.configuration->GetPlayerConfiguration(id).leader;
            if (envoys_.inherited_leader(leader) == leader_) ++count;
        }
        // Even a zero threshold is checked only inside the suzerain branch.
        if (count >= amount_) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23c0e50
void PlayerIsSuzerainXType::OnPlayerGaveInfluenceToken(View, View) {
    Invalidate();
}

// Linux XP2 RVA 0x23f3c70
bool PlayerIsSuzerainBonusEnabled::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = envoys_.disabled.Subscribe(
        // Linux XP2 RVA 0x241a980
        [this](const PlayerView* p, bool) { OnPlayerSuzerainUniqueBonusDisableChanged(p, false); });
    return true;
}

// Linux XP2 RVA 0x23f3da0
State PlayerIsSuzerainBonusEnabled::Test() {
    const auto* p = ResolvePlayer(GetContext());
    if (!p) return NeverMet;
    return envoys_.orders.IsSuzerainUniqueBonusDisabled(p->player.id) ? NotMet : Met;
}

// Linux XP2 RVA 0x23f3de0
void PlayerIsSuzerainBonusEnabled::OnPlayerSuzerainUniqueBonusDisableChanged(const PlayerView* p, bool) {
    if (p && queries_.interface_id(GetContext()) == p->player.id) Invalidate();
}

// Linux XP2 RVA 0x237c380
bool PlayerCityStateProtector::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = world_.started.Subscribe(
        // Linux XP2 RVA 0x2400190
        [this](const PlayerView* p) { if (p) OnTurnStarted(*p); });
    return true;
}

// Linux XP2 RVA 0x237c5e0
State PlayerCityStateProtector::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    if (!a || !b || a->player.id == b->player.id || !envoys_.statistics) return NotMet;
    const auto* stats = envoys_.statistics(a->player.id);
    if (!stats) return NotMet;
    const Int count = stats->GetMetCityStateWarCounts(b->player.id);
    if (!bounds_.no_lower && count < (bounds_.lower_q8 >> 8)) return NotMet;
    if (!bounds_.no_upper && count > (bounds_.upper_q8 >> 8)) return NotMet;
    return Met;
}

// Linux XP2 RVA 0x237c6a0
void PlayerCityStateProtector::OnTurnStarted(View player) {
    const auto* p = ResolvePlayer(GetContext());
    if (p && p->player.id == player.player.id) Invalidate();
}

// Linux XP2 RVA 0x2aacc20
bool EnvoyQueries::HasConqueredMinor(Int subject) const {
    const auto& src = world.relations.sources.at(subject);
    if (!src.cities) return false;
    auto taken = [this](const found_city::Record& city) {
        const Int original = city.identity.original_owner;
        if (city.key.owner == original) return false;
        const auto kind = orders.players.at(original).kind;
        return kind != influence::Kind::major && kind != influence::Kind::barbarian;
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
        if (kind != influence::Kind::barbarian && kind != influence::Kind::major &&
            kind != influence::Kind::free_cities) return true;
    }
    return false;
}

// Linux XP2 RVA 0x23b8c40
bool PlayerCompetingMinors::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = envoys_.token.Subscribe(
        // Linux XP2 RVA 0x2412250
        [this](View a, View b, Int amount, Int, bool) { OnPlayerGaveInfluenceToken(a, b, amount); });
    return true;
}

// Linux XP2 RVA 0x23b8df0
State PlayerCompetingMinors::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const Int player = subject->player.id;
    const auto& orders = envoys_.orders;
    for (Int id : orders.alive) {
        if (id == context->player.id || orders.players.at(id).kind != influence::Kind::minor) continue;
        const Int tokens = orders.GetTokensReceived(id, context->player.id);
        if (!tokens) continue;
        const auto product = static_cast<Int>(static_cast<std::uint32_t>(tokens) * percent_);
        if (orders.GetTokensReceived(id, player) > product / 100) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x23b8f20
void PlayerCompetingMinors::OnPlayerGaveInfluenceToken(View sender, View, Int) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && &subject->player == &sender.player) Invalidate();
}

// Linux XP2 RVA 0x23c1720
bool PlayerNotCompetingMinors::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = envoys_.token.Subscribe(
        // Linux XP2 RVA 0x2415a30
        [this](View a, View b, Int amount, Int, bool) { OnPlayerGaveInfluenceToken(a, b, amount); });
    return true;
}

// Linux XP2 RVA 0x23c1850
State PlayerNotCompetingMinors::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const Int player = subject->player.id;
    const auto& orders = envoys_.orders;
    for (Int id : orders.alive) {
        const auto kind = orders.players.at(id).kind;
        if (kind == influence::Kind::major || kind == influence::Kind::barbarian) continue;
        if (orders.GetTokensReceived(id, context->player.id) && orders.GetTokensReceived(id, player) > 0)
            return NotMet;
    }
    return Met;
}

// Linux XP2 RVA 0x23c1980
void PlayerNotCompetingMinors::OnPlayerGaveInfluenceToken(View sender, View, Int) {
    const auto* subject = ResolvePlayer(GetSubject());
    if (subject && &subject->player == &sender.player) Invalidate();
}

// Linux XP2 RVA 0x23b8f80
bool PlayerConqueringAllyingMinors::OnInitialize(const Parameters&) {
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
State PlayerConqueringAllyingMinors::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const Int player = subject->player.id;
    const auto& orders = envoys_.orders;
    if (envoys_.HasActiveDOWOnMinor(player) || envoys_.HasConqueredMinor(player)) return Met;
    for (Int id : orders.alive) {
        const auto kind = orders.players.at(id).kind;
        if (kind == influence::Kind::major || kind == influence::Kind::barbarian) continue;
        if (orders.GetSuzerain(id) == player) return Met;
    }
    return NotMet;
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
bool PlayerNotInvolvedMinors::OnInitialize(const Parameters&) {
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
State PlayerNotInvolvedMinors::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject) return NotMet;
    const Int player = subject->player.id;
    const auto& orders = envoys_.orders;
    if (envoys_.HasActiveDOWOnMinor(player) || envoys_.HasConqueredMinor(player)) return NotMet;
    for (Int id : orders.alive) {
        const auto kind = orders.players.at(id).kind;
        if (kind == influence::Kind::major || kind == influence::Kind::barbarian) continue;
        if (orders.GetSuzerain(id) == player) return NotMet;
    }
    return Met;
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
bool PlayerIsSuzerainOfX::OnInitialize(const Parameters& p) {
    modifiers::ArgumentProcessor args(p.definition->GetArguments(), {});
    std::string leader;
    m_eLeaderType = -1;
    if (queries_.configuration && args.TryGetValue("LeaderType", leader)) {
        const auto& rows = queries_.configuration->leaders;
        auto it = rows.find(initialization::MakeHash(leader.c_str()));
        if (it != rows.end()) m_eLeaderType = it->second;
    }
    Disconnect();
    handles_[0] = envoys_.token.Subscribe(
        // Linux XP2 RVA 0x24047a0
        [this](View a, View b, Int, Int, bool) { OnPlayerGaveInfluenceToken(a, b); });
    return true;
}

// Linux XP2 RVA 0x2386e70
State PlayerIsSuzerainOfX::Test() {
    auto id = queries_.interface_id(GetSubject());
    if (!id) id = queries_.interface_id(GetContext());
    const auto* player = id ? queries_.player(*id) : nullptr;
    if (!player || !queries_.configuration) return NotMet;
    const auto& config = *queries_.configuration;
    for (Int minor : envoys_.orders.alive) {
        if (envoys_.orders.players.at(minor).kind != influence::Kind::minor ||
            envoys_.orders.GetSuzerain(minor) != player->player.id) continue;
        const auto leader = config.GetPlayerConfiguration(minor).leader;
        const auto it = config.leaders.find(leader);
        if (it != config.leaders.end() && it->second == m_eLeaderType) return Met;
    }
    return NotMet;
}

// Linux XP2 RVA 0x2386fa0
void PlayerIsSuzerainOfX::OnPlayerGaveInfluenceToken(View, View) {
    Invalidate();
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCityStateProtector
// XP2 pending 0x237c560
c6::requirements::PlayerCityStateProtector::~PlayerCityStateProtector() {
    throw "TODO: reconstruct 0x237c560";
}
// XP2 pending 0x237c5c0
c6::requirements::PlayerCityStateProtector::~PlayerCityStateProtector() {
    throw "TODO: reconstruct 0x237c5c0";
}
// XP2 pending 0x237c360
const char * c6::requirements::PlayerCityStateProtector::GetTypeName() {
    throw "TODO: reconstruct 0x237c360";
}
// XP2 pending 0x237c370
void c6::requirements::PlayerCityStateProtector::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x237c370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCompetingMinors
// XP2 pending 0x23b8d70
c6::requirements::PlayerCompetingMinors::~PlayerCompetingMinors() {
    throw "TODO: reconstruct 0x23b8d70";
}
// XP2 pending 0x23b8dd0
c6::requirements::PlayerCompetingMinors::~PlayerCompetingMinors() {
    throw "TODO: reconstruct 0x23b8dd0";
}
// XP2 pending 0x23b8c20
const char * c6::requirements::PlayerCompetingMinors::GetTypeName() {
    throw "TODO: reconstruct 0x23b8c20";
}
// XP2 pending 0x23b8c30
void c6::requirements::PlayerCompetingMinors::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b8c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerConqueringAllyingMinors
// XP2 pending 0x23b9150
c6::requirements::PlayerConqueringAllyingMinors::~PlayerConqueringAllyingMinors() {
    throw "TODO: reconstruct 0x23b9150";
}
// XP2 pending 0x23b9200
c6::requirements::PlayerConqueringAllyingMinors::~PlayerConqueringAllyingMinors() {
    throw "TODO: reconstruct 0x23b9200";
}
// XP2 pending 0x23b8f60
const char * c6::requirements::PlayerConqueringAllyingMinors::GetTypeName() {
    throw "TODO: reconstruct 0x23b8f60";
}
// XP2 pending 0x23b8f70
void c6::requirements::PlayerConqueringAllyingMinors::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23b8f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasGivenInfluenceTokens
// XP2 pending 0x23bd3c0
c6::requirements::PlayerHasGivenInfluenceTokens::~PlayerHasGivenInfluenceTokens() {
    throw "TODO: reconstruct 0x23bd3c0";
}
// XP2 pending 0x23bd420
c6::requirements::PlayerHasGivenInfluenceTokens::~PlayerHasGivenInfluenceTokens() {
    throw "TODO: reconstruct 0x23bd420";
}
// XP2 pending 0x23bd270
const char * c6::requirements::PlayerHasGivenInfluenceTokens::GetTypeName() {
    throw "TODO: reconstruct 0x23bd270";
}
// XP2 pending 0x23bd280
void c6::requirements::PlayerHasGivenInfluenceTokens::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23bd280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerain
// XP2 pending 0x23c0870
c6::requirements::PlayerIsSuzerain::~PlayerIsSuzerain() {
    throw "TODO: reconstruct 0x23c0870";
}
// XP2 pending 0x23c0940
c6::requirements::PlayerIsSuzerain::~PlayerIsSuzerain() {
    throw "TODO: reconstruct 0x23c0940";
}
// XP2 pending 0x23c0610
const char * c6::requirements::PlayerIsSuzerain::GetTypeName() {
    throw "TODO: reconstruct 0x23c0610";
}
// XP2 pending 0x23c0620
void c6::requirements::PlayerIsSuzerain::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c0620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerainBonusEnabled
// XP2 pending 0x23f3d20
c6::requirements::PlayerIsSuzerainBonusEnabled::~PlayerIsSuzerainBonusEnabled() {
    throw "TODO: reconstruct 0x23f3d20";
}
// XP2 pending 0x23f3d80
c6::requirements::PlayerIsSuzerainBonusEnabled::~PlayerIsSuzerainBonusEnabled() {
    throw "TODO: reconstruct 0x23f3d80";
}
// XP2 pending 0x23f3c50
const char * c6::requirements::PlayerIsSuzerainBonusEnabled::GetTypeName() {
    throw "TODO: reconstruct 0x23f3c50";
}
// XP2 pending 0x23f3c60
void c6::requirements::PlayerIsSuzerainBonusEnabled::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f3c60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerainXType
// XP2 pending 0x23c0c90
c6::requirements::PlayerIsSuzerainXType::~PlayerIsSuzerainXType() {
    throw "TODO: reconstruct 0x23c0c90";
}
// XP2 pending 0x23c0d00
c6::requirements::PlayerIsSuzerainXType::~PlayerIsSuzerainXType() {
    throw "TODO: reconstruct 0x23c0d00";
}
// XP2 pending 0x23c0b00
const char * c6::requirements::PlayerIsSuzerainXType::GetTypeName() {
    throw "TODO: reconstruct 0x23c0b00";
}
// XP2 pending 0x23c0b10
void c6::requirements::PlayerIsSuzerainXType::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c0b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerNotCompetingMinors
// XP2 pending 0x23c17d0
c6::requirements::PlayerNotCompetingMinors::~PlayerNotCompetingMinors() {
    throw "TODO: reconstruct 0x23c17d0";
}
// XP2 pending 0x23c1830
c6::requirements::PlayerNotCompetingMinors::~PlayerNotCompetingMinors() {
    throw "TODO: reconstruct 0x23c1830";
}
// XP2 pending 0x23c1700
const char * c6::requirements::PlayerNotCompetingMinors::GetTypeName() {
    throw "TODO: reconstruct 0x23c1700";
}
// XP2 pending 0x23c1710
void c6::requirements::PlayerNotCompetingMinors::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c1710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerNotInvolvedMinors
// XP2 pending 0x23c1bb0
c6::requirements::PlayerNotInvolvedMinors::~PlayerNotInvolvedMinors() {
    throw "TODO: reconstruct 0x23c1bb0";
}
// XP2 pending 0x23c1c60
c6::requirements::PlayerNotInvolvedMinors::~PlayerNotInvolvedMinors() {
    throw "TODO: reconstruct 0x23c1c60";
}
// XP2 pending 0x23c19c0
const char * c6::requirements::PlayerNotInvolvedMinors::GetTypeName() {
    throw "TODO: reconstruct 0x23c19c0";
}
// XP2 pending 0x23c19d0
void c6::requirements::PlayerNotInvolvedMinors::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c19d0";
}
#endif // XP2 scaffold
