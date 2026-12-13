#include "c6/envoy_requirements.hpp"

#include "c6/envoy_orders.hpp"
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

} // namespace c6::requirements
