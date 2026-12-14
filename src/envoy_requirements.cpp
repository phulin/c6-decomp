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
    /* XP2 assembly
    0x237c560: push   r15
    0x237c562: push   r14
    0x237c564: push   rbx
    0x237c565: mov    rbx,rdi
    0x237c568: mov    rax,QWORD PTR [rip+0x1791079]        # 3b0d5e8 <vtable for GameEffects::Requirements::PlayerCityStateProtector+0xe1ba8>
    0x237c56f: add    rax,0x10
    0x237c573: mov    QWORD PTR [rbx],rax
    0x237c576: lea    r14,[rbx+0x98]
    0x237c57d: mov    rdi,r14
    0x237c580: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237c585: mov    rdi,r14
    0x237c588: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237c58d: mov    rdi,rbx
    0x237c590: pop    rbx
    0x237c591: pop    r14
    0x237c593: pop    r15
    0x237c595: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237c59a: mov    r15,rax
    0x237c59d: mov    rdi,r14
    0x237c5a0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237c5a5: mov    rdi,rbx
    0x237c5a8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237c5ad: mov    rdi,r15
    0x237c5b0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237c560";
}
// XP2 pending 0x237c5c0
c6::requirements::PlayerCityStateProtector::~PlayerCityStateProtector() {
    /* XP2 assembly
    0x237c5c0: push   rbx
    0x237c5c1: mov    rbx,rdi
    0x237c5c4: call   1e61470 <GameEffects::Requirements::PlayerCityStateProtector::~PlayerCityStateProtector()@plt>
    0x237c5c9: mov    rdi,rbx
    0x237c5cc: pop    rbx
    0x237c5cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237c5c0";
}
// XP2 pending 0x237c360
const char * c6::requirements::PlayerCityStateProtector::GetTypeName() {
    /* XP2 assembly
    0x237c360: lea    rax,[rip+0xb1fd43]        # 2e9c0aa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x697a>
    0x237c367: ret
    */
    throw "TODO: reconstruct 0x237c360";
}
// XP2 pending 0x237c370
void c6::requirements::PlayerCityStateProtector::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237c370: ret
    */
    throw "TODO: reconstruct 0x237c370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCompetingMinors
// XP2 pending 0x23b8d70
c6::requirements::PlayerCompetingMinors::~PlayerCompetingMinors() {
    /* XP2 assembly
    0x23b8d70: push   r15
    0x23b8d72: push   r14
    0x23b8d74: push   rbx
    0x23b8d75: mov    rbx,rdi
    0x23b8d78: mov    rax,QWORD PTR [rip+0x1769221]        # 3b21fa0 <vtable for GameEffects::Requirements::PlayerCompetingMinors+0xeef30>
    0x23b8d7f: add    rax,0x10
    0x23b8d83: mov    QWORD PTR [rbx],rax
    0x23b8d86: lea    r14,[rbx+0x90]
    0x23b8d8d: mov    rdi,r14
    0x23b8d90: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b8d95: mov    rdi,r14
    0x23b8d98: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8d9d: mov    rdi,rbx
    0x23b8da0: pop    rbx
    0x23b8da1: pop    r14
    0x23b8da3: pop    r15
    0x23b8da5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b8daa: mov    r15,rax
    0x23b8dad: mov    rdi,r14
    0x23b8db0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b8db5: mov    rdi,rbx
    0x23b8db8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b8dbd: mov    rdi,r15
    0x23b8dc0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b8d70";
}
// XP2 pending 0x23b8dd0
c6::requirements::PlayerCompetingMinors::~PlayerCompetingMinors() {
    /* XP2 assembly
    0x23b8dd0: push   rbx
    0x23b8dd1: mov    rbx,rdi
    0x23b8dd4: call   1f7dad0 <GameEffects::Requirements::PlayerCompetingMinors::~PlayerCompetingMinors()@plt>
    0x23b8dd9: mov    rdi,rbx
    0x23b8ddc: pop    rbx
    0x23b8ddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b8dd0";
}
// XP2 pending 0x23b8c20
const char * c6::requirements::PlayerCompetingMinors::GetTypeName() {
    /* XP2 assembly
    0x23b8c20: lea    rax,[rip+0xae737c]        # 2e9ffa3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa873>
    0x23b8c27: ret
    */
    throw "TODO: reconstruct 0x23b8c20";
}
// XP2 pending 0x23b8c30
void c6::requirements::PlayerCompetingMinors::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b8c30: ret
    */
    throw "TODO: reconstruct 0x23b8c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerConqueringAllyingMinors
// XP2 pending 0x23b9150
c6::requirements::PlayerConqueringAllyingMinors::~PlayerConqueringAllyingMinors() {
    /* XP2 assembly
    0x23b9150: push   r15
    0x23b9152: push   r14
    0x23b9154: push   r12
    0x23b9156: push   rbx
    0x23b9157: push   rax
    0x23b9158: mov    r12,rdi
    0x23b915b: mov    rax,QWORD PTR [rip+0x1755ace]        # 3b0ec30 <vtable for GameEffects::Requirements::PlayerConqueringAllyingMinors+0xdbaf0>
    0x23b9162: add    rax,0x10
    0x23b9166: mov    QWORD PTR [r12],rax
    0x23b916a: lea    r14,[r12+0x88]
    0x23b9172: mov    rdi,r14
    0x23b9175: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b917a: lea    r15,[r12+0x98]
    0x23b9182: mov    rdi,r15
    0x23b9185: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b918a: lea    rbx,[r12+0xa8]
    0x23b9192: mov    rdi,rbx
    0x23b9195: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b919a: mov    rdi,rbx
    0x23b919d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b91a2: mov    rdi,r15
    0x23b91a5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b91aa: mov    rdi,r14
    0x23b91ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b91b2: mov    rdi,r12
    0x23b91b5: add    rsp,0x8
    0x23b91b9: pop    rbx
    0x23b91ba: pop    r12
    0x23b91bc: pop    r14
    0x23b91be: pop    r15
    0x23b91c0: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b91c5: mov    rbx,rax
    0x23b91c8: lea    rdi,[r12+0xa8]
    0x23b91d0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b91d5: lea    rdi,[r12+0x98]
    0x23b91dd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b91e2: mov    rdi,r14
    0x23b91e5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b91ea: mov    rdi,r12
    0x23b91ed: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b91f2: mov    rdi,rbx
    0x23b91f5: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b9150";
}
// XP2 pending 0x23b9200
c6::requirements::PlayerConqueringAllyingMinors::~PlayerConqueringAllyingMinors() {
    /* XP2 assembly
    0x23b9200: push   rbx
    0x23b9201: mov    rbx,rdi
    0x23b9204: call   1ea8ed0 <GameEffects::Requirements::PlayerConqueringAllyingMinors::~PlayerConqueringAllyingMinors()@plt>
    0x23b9209: mov    rdi,rbx
    0x23b920c: pop    rbx
    0x23b920d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b9200";
}
// XP2 pending 0x23b8f60
const char * c6::requirements::PlayerConqueringAllyingMinors::GetTypeName() {
    /* XP2 assembly
    0x23b8f60: lea    rax,[rip+0xae7071]        # 2e9ffd8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa8a8>
    0x23b8f67: ret
    */
    throw "TODO: reconstruct 0x23b8f60";
}
// XP2 pending 0x23b8f70
void c6::requirements::PlayerConqueringAllyingMinors::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b8f70: ret
    */
    throw "TODO: reconstruct 0x23b8f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasGivenInfluenceTokens
// XP2 pending 0x23bd3c0
c6::requirements::PlayerHasGivenInfluenceTokens::~PlayerHasGivenInfluenceTokens() {
    /* XP2 assembly
    0x23bd3c0: push   r15
    0x23bd3c2: push   r14
    0x23bd3c4: push   rbx
    0x23bd3c5: mov    rbx,rdi
    0x23bd3c8: mov    rax,QWORD PTR [rip+0x174d0e9]        # 3b0a4b8 <vtable for GameEffects::Requirements::PlayerHasGivenInfluenceTokens+0xd6818>
    0x23bd3cf: add    rax,0x10
    0x23bd3d3: mov    QWORD PTR [rbx],rax
    0x23bd3d6: lea    r14,[rbx+0x88]
    0x23bd3dd: mov    rdi,r14
    0x23bd3e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bd3e5: mov    rdi,r14
    0x23bd3e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd3ed: mov    rdi,rbx
    0x23bd3f0: pop    rbx
    0x23bd3f1: pop    r14
    0x23bd3f3: pop    r15
    0x23bd3f5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bd3fa: mov    r15,rax
    0x23bd3fd: mov    rdi,r14
    0x23bd400: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd405: mov    rdi,rbx
    0x23bd408: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bd40d: mov    rdi,r15
    0x23bd410: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bd3c0";
}
// XP2 pending 0x23bd420
c6::requirements::PlayerHasGivenInfluenceTokens::~PlayerHasGivenInfluenceTokens() {
    /* XP2 assembly
    0x23bd420: push   rbx
    0x23bd421: mov    rbx,rdi
    0x23bd424: call   1e2b290 <GameEffects::Requirements::PlayerHasGivenInfluenceTokens::~PlayerHasGivenInfluenceTokens()@plt>
    0x23bd429: mov    rdi,rbx
    0x23bd42c: pop    rbx
    0x23bd42d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bd420";
}
// XP2 pending 0x23bd270
const char * c6::requirements::PlayerHasGivenInfluenceTokens::GetTypeName() {
    /* XP2 assembly
    0x23bd270: lea    rax,[rip+0xa56ff8]        # 2e1426f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x27bf>
    0x23bd277: ret
    */
    throw "TODO: reconstruct 0x23bd270";
}
// XP2 pending 0x23bd280
void c6::requirements::PlayerHasGivenInfluenceTokens::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bd280: ret
    */
    throw "TODO: reconstruct 0x23bd280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerain
// XP2 pending 0x23c0870
c6::requirements::PlayerIsSuzerain::~PlayerIsSuzerain() {
    /* XP2 assembly
    0x23c0870: push   r15
    0x23c0872: push   r14
    0x23c0874: push   r13
    0x23c0876: push   r12
    0x23c0878: push   rbx
    0x23c0879: mov    r13,rdi
    0x23c087c: mov    rax,QWORD PTR [rip+0x174d385]        # 3b0dc08 <vtable for GameEffects::Requirements::PlayerIsSuzerain+0xd94d8>
    0x23c0883: add    rax,0x10
    0x23c0887: mov    QWORD PTR [r13+0x0],rax
    0x23c088b: lea    r14,[r13+0x88]
    0x23c0892: mov    rdi,r14
    0x23c0895: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c089a: lea    r15,[r13+0xa8]
    0x23c08a1: mov    rdi,r15
    0x23c08a4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c08a9: lea    r12,[r13+0x98]
    0x23c08b0: mov    rdi,r12
    0x23c08b3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c08b8: lea    rbx,[r13+0xb8]
    0x23c08bf: mov    rdi,rbx
    0x23c08c2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c08c7: mov    rdi,rbx
    0x23c08ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c08cf: mov    rdi,r15
    0x23c08d2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c08d7: mov    rdi,r12
    0x23c08da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c08df: mov    rdi,r14
    0x23c08e2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c08e7: mov    rdi,r13
    0x23c08ea: pop    rbx
    0x23c08eb: pop    r12
    0x23c08ed: pop    r13
    0x23c08ef: pop    r14
    0x23c08f1: pop    r15
    0x23c08f3: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c08f8: mov    rbx,rax
    0x23c08fb: lea    rdi,[r13+0xb8]
    0x23c0902: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0907: lea    rdi,[r13+0xa8]
    0x23c090e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0913: lea    rdi,[r13+0x98]
    0x23c091a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c091f: mov    rdi,r14
    0x23c0922: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0927: mov    rdi,r13
    0x23c092a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c092f: mov    rdi,rbx
    0x23c0932: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c0870";
}
// XP2 pending 0x23c0940
c6::requirements::PlayerIsSuzerain::~PlayerIsSuzerain() {
    /* XP2 assembly
    0x23c0940: push   rbx
    0x23c0941: mov    rbx,rdi
    0x23c0944: call   1e45c90 <GameEffects::Requirements::PlayerIsSuzerain::~PlayerIsSuzerain()@plt>
    0x23c0949: mov    rdi,rbx
    0x23c094c: pop    rbx
    0x23c094d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c0940";
}
// XP2 pending 0x23c0610
const char * c6::requirements::PlayerIsSuzerain::GetTypeName() {
    /* XP2 assembly
    0x23c0610: lea    rax,[rip+0xadfe99]        # 2ea04b0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xad80>
    0x23c0617: ret
    */
    throw "TODO: reconstruct 0x23c0610";
}
// XP2 pending 0x23c0620
void c6::requirements::PlayerIsSuzerain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c0620: ret
    */
    throw "TODO: reconstruct 0x23c0620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerainBonusEnabled
// XP2 pending 0x23f3d20
c6::requirements::PlayerIsSuzerainBonusEnabled::~PlayerIsSuzerainBonusEnabled() {
    /* XP2 assembly
    0x23f3d20: push   r15
    0x23f3d22: push   r14
    0x23f3d24: push   rbx
    0x23f3d25: mov    rbx,rdi
    0x23f3d28: mov    rax,QWORD PTR [rip+0x171d5d1]        # 3b11300 <vtable for GameEffects::Requirements::PlayerIsSuzerainBonusEnabled+0xd9090>
    0x23f3d2f: add    rax,0x10
    0x23f3d33: mov    QWORD PTR [rbx],rax
    0x23f3d36: lea    r14,[rbx+0x88]
    0x23f3d3d: mov    rdi,r14
    0x23f3d40: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f3d45: mov    rdi,r14
    0x23f3d48: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f3d4d: mov    rdi,rbx
    0x23f3d50: pop    rbx
    0x23f3d51: pop    r14
    0x23f3d53: pop    r15
    0x23f3d55: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f3d5a: mov    r15,rax
    0x23f3d5d: mov    rdi,r14
    0x23f3d60: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f3d65: mov    rdi,rbx
    0x23f3d68: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f3d6d: mov    rdi,r15
    0x23f3d70: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23f3d20";
}
// XP2 pending 0x23f3d80
c6::requirements::PlayerIsSuzerainBonusEnabled::~PlayerIsSuzerainBonusEnabled() {
    /* XP2 assembly
    0x23f3d80: push   rbx
    0x23f3d81: mov    rbx,rdi
    0x23f3d84: call   1f9fb60 <GameEffects::Requirements::PlayerIsSuzerainBonusEnabled::~PlayerIsSuzerainBonusEnabled()@plt>
    0x23f3d89: mov    rdi,rbx
    0x23f3d8c: pop    rbx
    0x23f3d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23f3d80";
}
// XP2 pending 0x23f3c50
const char * c6::requirements::PlayerIsSuzerainBonusEnabled::GetTypeName() {
    /* XP2 assembly
    0x23f3c50: lea    rax,[rip+0xab197c]        # 2ea55d3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfea3>
    0x23f3c57: ret
    */
    throw "TODO: reconstruct 0x23f3c50";
}
// XP2 pending 0x23f3c60
void c6::requirements::PlayerIsSuzerainBonusEnabled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f3c60: ret
    */
    throw "TODO: reconstruct 0x23f3c60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSuzerainXType
// XP2 pending 0x23c0c90
c6::requirements::PlayerIsSuzerainXType::~PlayerIsSuzerainXType() {
    /* XP2 assembly
    0x23c0c90: push   r15
    0x23c0c92: push   r14
    0x23c0c94: push   rbx
    0x23c0c95: mov    rbx,rdi
    0x23c0c98: mov    rax,QWORD PTR [rip+0x174a7a1]        # 3b0b440 <vtable for GameEffects::Requirements::PlayerIsSuzerainXType+0xd6c40>
    0x23c0c9f: add    rax,0x10
    0x23c0ca3: mov    QWORD PTR [rbx],rax
    0x23c0ca6: lea    r14,[rbx+0x88]
    0x23c0cad: mov    rdi,r14
    0x23c0cb0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c0cb5: lea    rdi,[rbx+0x98]
    0x23c0cbc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0cc1: mov    rdi,r14
    0x23c0cc4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0cc9: mov    rdi,rbx
    0x23c0ccc: pop    rbx
    0x23c0ccd: pop    r14
    0x23c0ccf: pop    r15
    0x23c0cd1: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c0cd6: mov    r15,rax
    0x23c0cd9: lea    rdi,[rbx+0x98]
    0x23c0ce0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0ce5: mov    rdi,r14
    0x23c0ce8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c0ced: mov    rdi,rbx
    0x23c0cf0: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c0cf5: mov    rdi,r15
    0x23c0cf8: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c0c90";
}
// XP2 pending 0x23c0d00
c6::requirements::PlayerIsSuzerainXType::~PlayerIsSuzerainXType() {
    /* XP2 assembly
    0x23c0d00: push   rbx
    0x23c0d01: mov    rbx,rdi
    0x23c0d04: call   1f36930 <GameEffects::Requirements::PlayerIsSuzerainXType::~PlayerIsSuzerainXType()@plt>
    0x23c0d09: mov    rdi,rbx
    0x23c0d0c: pop    rbx
    0x23c0d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c0d00";
}
// XP2 pending 0x23c0b00
const char * c6::requirements::PlayerIsSuzerainXType::GetTypeName() {
    /* XP2 assembly
    0x23c0b00: lea    rax,[rip+0xadf9c8]        # 2ea04cf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xad9f>
    0x23c0b07: ret
    */
    throw "TODO: reconstruct 0x23c0b00";
}
// XP2 pending 0x23c0b10
void c6::requirements::PlayerIsSuzerainXType::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c0b10: ret
    */
    throw "TODO: reconstruct 0x23c0b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerNotCompetingMinors
// XP2 pending 0x23c17d0
c6::requirements::PlayerNotCompetingMinors::~PlayerNotCompetingMinors() {
    /* XP2 assembly
    0x23c17d0: push   r15
    0x23c17d2: push   r14
    0x23c17d4: push   rbx
    0x23c17d5: mov    rbx,rdi
    0x23c17d8: mov    rax,QWORD PTR [rip+0x1745eb1]        # 3b07690 <vtable for GameEffects::Requirements::PlayerNotCompetingMinors+0xd2cf0>
    0x23c17df: add    rax,0x10
    0x23c17e3: mov    QWORD PTR [rbx],rax
    0x23c17e6: lea    r14,[rbx+0x88]
    0x23c17ed: mov    rdi,r14
    0x23c17f0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c17f5: mov    rdi,r14
    0x23c17f8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c17fd: mov    rdi,rbx
    0x23c1800: pop    rbx
    0x23c1801: pop    r14
    0x23c1803: pop    r15
    0x23c1805: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c180a: mov    r15,rax
    0x23c180d: mov    rdi,r14
    0x23c1810: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1815: mov    rdi,rbx
    0x23c1818: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c181d: mov    rdi,r15
    0x23c1820: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c17d0";
}
// XP2 pending 0x23c1830
c6::requirements::PlayerNotCompetingMinors::~PlayerNotCompetingMinors() {
    /* XP2 assembly
    0x23c1830: push   rbx
    0x23c1831: mov    rbx,rdi
    0x23c1834: call   1e7f9b0 <GameEffects::Requirements::PlayerNotCompetingMinors::~PlayerNotCompetingMinors()@plt>
    0x23c1839: mov    rdi,rbx
    0x23c183c: pop    rbx
    0x23c183d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c1830";
}
// XP2 pending 0x23c1700
const char * c6::requirements::PlayerNotCompetingMinors::GetTypeName() {
    /* XP2 assembly
    0x23c1700: lea    rax,[rip+0xadee24]        # 2ea052b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xadfb>
    0x23c1707: ret
    */
    throw "TODO: reconstruct 0x23c1700";
}
// XP2 pending 0x23c1710
void c6::requirements::PlayerNotCompetingMinors::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c1710: ret
    */
    throw "TODO: reconstruct 0x23c1710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerNotInvolvedMinors
// XP2 pending 0x23c1bb0
c6::requirements::PlayerNotInvolvedMinors::~PlayerNotInvolvedMinors() {
    /* XP2 assembly
    0x23c1bb0: push   r15
    0x23c1bb2: push   r14
    0x23c1bb4: push   r12
    0x23c1bb6: push   rbx
    0x23c1bb7: push   rax
    0x23c1bb8: mov    r12,rdi
    0x23c1bbb: mov    rax,QWORD PTR [rip+0x175f9b6]        # 3b21578 <vtable for GameEffects::Requirements::PlayerNotInvolvedMinors+0xecb08>
    0x23c1bc2: add    rax,0x10
    0x23c1bc6: mov    QWORD PTR [r12],rax
    0x23c1bca: lea    r14,[r12+0x88]
    0x23c1bd2: mov    rdi,r14
    0x23c1bd5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c1bda: lea    r15,[r12+0x98]
    0x23c1be2: mov    rdi,r15
    0x23c1be5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c1bea: lea    rbx,[r12+0xa8]
    0x23c1bf2: mov    rdi,rbx
    0x23c1bf5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c1bfa: mov    rdi,rbx
    0x23c1bfd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1c02: mov    rdi,r15
    0x23c1c05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1c0a: mov    rdi,r14
    0x23c1c0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1c12: mov    rdi,r12
    0x23c1c15: add    rsp,0x8
    0x23c1c19: pop    rbx
    0x23c1c1a: pop    r12
    0x23c1c1c: pop    r14
    0x23c1c1e: pop    r15
    0x23c1c20: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c1c25: mov    rbx,rax
    0x23c1c28: lea    rdi,[r12+0xa8]
    0x23c1c30: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1c35: lea    rdi,[r12+0x98]
    0x23c1c3d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1c42: mov    rdi,r14
    0x23c1c45: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c1c4a: mov    rdi,r12
    0x23c1c4d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c1c52: mov    rdi,rbx
    0x23c1c55: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c1bb0";
}
// XP2 pending 0x23c1c60
c6::requirements::PlayerNotInvolvedMinors::~PlayerNotInvolvedMinors() {
    /* XP2 assembly
    0x23c1c60: push   rbx
    0x23c1c61: mov    rbx,rdi
    0x23c1c64: call   1edac20 <GameEffects::Requirements::PlayerNotInvolvedMinors::~PlayerNotInvolvedMinors()@plt>
    0x23c1c69: mov    rdi,rbx
    0x23c1c6c: pop    rbx
    0x23c1c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c1c60";
}
// XP2 pending 0x23c19c0
const char * c6::requirements::PlayerNotInvolvedMinors::GetTypeName() {
    /* XP2 assembly
    0x23c19c0: lea    rax,[rip+0xadeb8c]        # 2ea0553 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xae23>
    0x23c19c7: ret
    */
    throw "TODO: reconstruct 0x23c19c0";
}
// XP2 pending 0x23c19d0
void c6::requirements::PlayerNotInvolvedMinors::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c19d0: ret
    */
    throw "TODO: reconstruct 0x23c19d0";
}
#endif // XP2 scaffold
