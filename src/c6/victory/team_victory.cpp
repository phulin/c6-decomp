#include "c6/initialization/make_hash.hpp"
#include "GameCore/Definition/i_properties.hpp"
#include "c6/initialization/starting_grants.hpp"
#include "c6/victory/team_victory.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/quests/upkeep.hpp"

#include <map>
#include <stdexcept>

namespace c6::victory {
using requirements::State;
using found_city::Record;

namespace {
void Disconnect(std::span<Unsubscribe> handles) {
    for (auto& remove : handles) if (remove) std::exchange(remove, {})();
}

Id AddScore(Id sum_q8, Id points) {
    return static_cast<Id>(static_cast<unsigned>(sum_q8) + points * 256u);
}
}

// Linux XP2 RVA 0x2525550
Id TieBreaker::GetTieBreakerPriority() const { return priority; }

// Linux XP2 RVA 0x2427bd0
const score::Scoring& TeamWorld::GetScoring(Id player) const {
    const auto* upkeep = game.players.at(player).active_upkeep();
    const auto* component = upkeep ? upkeep->scoring : nullptr;
    if (!component) throw std::logic_error("missing scoring component for living major");
    return *component;
}

// Linux XP2 RVA 0x2b31760
Id TeamWorld::GetScore(Id player) const {
    return GetScoring(player).GetScore(game.processor.turn);
}

const std::vector<Id>& TeamWorld::GetWasEverAliveMajorIDs() const {
    return game.GetWasEverAliveMajorIDs();
}

// Linux XP2 RVA 0x242a020
bool TeamWorld::HasEverBuiltACity(Id player) const {
    const auto& players = transfers.cities.players;
    const auto it = players.find(player);
    return it != players.end() && it->second.peak != 0;
}

bool TeamWorld::CountsForDomination(const Record& city) const {
    const auto& states = transfers.states.at(city.key.owner);
    const auto it = states.find(city.key.id);
    if (city.queue.effects.delayed_death && (it == states.end() || !it->second.transferring))
        return false;
    return city_transfer::IsOriginalCapital(city);
}

// Linux XP2 RVA 0x2393470
TeamHasHighestScore::~TeamHasHighestScore() {
    Disconnect(handles_);
}

// Linux XP2 RVA 0x23932d0
bool TeamHasHighestScore::OnInitialize(const requirements::Parameters&) {
    Disconnect(handles_);
    auto& signals = world_.game.GetSignals();
    handles_[0] = signals.player_turn_start.Subscribe(
        // Linux XP2 RVA 0x2408320
        [this](Id) { OnGameTurnIncremented(); });
    // Linux XP2 RVA 0x2408400
    auto changed = [this](std::uint32_t) { OnGameTurnIncremented(); };
    handles_[1] = signals.turn_started.Subscribe(changed);
    handles_[2] = signals.turn_ended.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2393ad0
void TeamHasHighestScore::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x23939e0
void TeamHasHighestScore::FilterByHighestScore(std::vector<TeamScore>& scores) {
    const auto best = std::ranges::max_element(scores,
        // Linux XP2 RVA 0x23f9040
        [](TeamScore a, TeamScore b) { return a.score_q8 < b.score_q8; });
    if (best == scores.end()) return;
    std::erase_if(scores,
        // Linux XP2 RVA 0x2408d60
        [high = best->score_q8](TeamScore score) { return score.score_q8 != high; });
}

// Linux XP2 RVA 0x2393a70
bool TeamHasHighestScore::ContainsTeam(std::span<const TeamScore> scores, Id team) {
    return std::ranges::any_of(scores,
        // Linux XP2 RVA 0x2408d70
        [team](TeamScore score) { return score.team == team; });
}

// Linux XP2 RVA 0x2393540
State TeamHasHighestScore::Test() {
    if (!game_interface_ || team_ == none) return requirements::NotMet;
    const auto& game = world_.game;
    const auto& majors = game.GetAliveMajors();
    if (!std::ranges::any_of(majors,
        // Linux XP2 RVA 0x2408410
        [&](Id player) { return game.GetTeam(player) == team_; })) return requirements::NotMet;

    std::map<Id, Id> totals;
    for (Id player : majors) totals.try_emplace(game.GetTeam(player), 0);
    for (Id player : majors) {
        const auto points = world_.GetScore(player);
        auto& total = totals[game.GetTeam(player)];
        total = AddScore(total, points);
    }
    std::vector<TeamScore> tied;
    tied.reserve(totals.size());
    std::ranges::transform(totals, std::back_inserter(tied),
        // Linux XP2 RVA 0x2408430
        [](const auto& entry) { return TeamScore{entry.first, entry.second}; });
    FilterByHighestScore(tied);
    if (!ContainsTeam(tied, team_)) return requirements::NotMet;
    if (tied.size() == 1) return requirements::Met;

    std::vector<TieBreaker> items(world_.tie_breakers.begin(), world_.tie_breakers.end());
    std::ranges::sort(items,
        // Linux XP2 RVA 0x2408970
        [](const TieBreaker& a, const TieBreaker& b) {
            return a.GetTieBreakerPriority() > b.GetTieBreakerPriority();
        });
    for (const auto& item : items) {
        // XP2 captures the subject team at 0x239387a. Each tuple keeps its
        // original ID but receives the subject's raw subtotal for this item.
        std::ranges::transform(tied, tied.begin(),
            // Linux XP2 RVA 0x2408c90
            [&](TeamScore score) {
                score.score_q8 = 0;
                for (Id player : majors) {
                    if (game.GetTeam(player) == team_) {
                        const Id raw = world_.GetScoring(player).GetRawScore(item);
                        score.score_q8 = AddScore(score.score_q8, raw);
                    }
                }
                return score;
            });
        FilterByHighestScore(tied);
        if (!ContainsTeam(tied, team_)) return requirements::NotMet;
        if (tied.size() == 1) return requirements::Met;
    }
    const auto first = std::ranges::min_element(tied,
        // Linux XP2 RVA 0x23f9030
        [](TeamScore a, TeamScore b) { return a.team < b.team; });
    return first != tied.end() && first->team == team_ ? requirements::Met : requirements::NotMet;
}

// Linux XP2 RVA 0x23c9500
TeamDominationVictory::~TeamDominationVictory() {
    Disconnect(handles_);
}

// Linux XP2 RVA 0x23c9260
bool TeamDominationVictory::OnInitialize(const requirements::Parameters&) {
    Disconnect(handles_);
    if (team_ == none) return true;
    handles_[0] = world_.built.Subscribe(
        // Linux XP2 RVA 0x2419100
        [this](const Record* city, bool) { OnCityBuiltOrDestroyed(city); });
    handles_[1] = world_.destroyed.Subscribe(
        // Linux XP2 RVA 0x24191e0
        [this](const Record* city) { OnCityBuiltOrDestroyed(city); });
    handles_[2] = world_.razed.Subscribe(
        // Linux XP2 RVA 0x24192c0
        [this](Id player, const Record* city) { OnCityRazed(player, city); });
    handles_[3] = world_.player_destroyed.Subscribe(
        // Linux XP2 RVA 0x24193a0
        [this](Id player) { OnPlayerRemoved(player); });
    return true;
}

// Linux XP2 RVA 0x23c9060
bool TeamDominationVictory::GetProgress(Id& current, Id& total) const {
    if (team_ == none) return false;
    const auto& majors = world_.GetWasEverAliveMajorIDs();
    const auto& alive = world_.game.GetAlive();
    if (alive.empty()) return false;
    current = total = 0;
    for (Id player : alive) {
        if (world_.game.IsMajor(player) && !world_.HasEverBuiltACity(player)) ++total;
        const auto& roster = world_.transfers.cities.players;
        const auto it = roster.find(player);
        if (it == roster.end()) continue;
        for (const auto& [id, city] : it->second.cities) {
            if (!world_.CountsForDomination(city)) continue;
            const auto owner = city_transfer::GetOriginalOwner(city);
            if (!std::ranges::any_of(majors,
                // Linux XP2 RVA 0x2419020
                [owner](Id major) { return major == owner; })) continue;
            if (world_.game.GetTeam(player) == team_) ++current;
            ++total;
        }
    }
    return true;
}

// Linux XP2 RVA 0x23c95f0
State TeamDominationVictory::Test() {
    if (team_ == none) return requirements::NeverMet;
    const auto& majors = world_.GetWasEverAliveMajorIDs();
    const auto& game = world_.game;
    const auto& alive = game.GetAlive();
    if (alive.empty()) return requirements::NeverMet;
    if (std::ranges::all_of(alive,
        // Linux XP2 RVA 0x24193b0
        [&](Id p) { return !game.turn_state(p).IsAlive() || game.GetTeam(p) == team_; }))
        return requirements::AlwaysMet;

    for (Id player : alive) {
        if (game.IsMajor(player) && !world_.HasEverBuiltACity(player)) return requirements::NotMet;
        const auto& roster = world_.transfers.cities.players;
        const auto it = roster.find(player);
        if (it == roster.end()) continue;
        for (const auto& [id, city] : it->second.cities) {
            if (!world_.CountsForDomination(city)) continue;
            const auto owner = city_transfer::GetOriginalOwner(city);
            if (std::ranges::any_of(majors,
                // Linux XP2 RVA 0x24193f0
                [owner](Id major) { return major == owner; }) && game.GetTeam(player) != team_)
                return requirements::NotMet;
        }
    }
    return requirements::AlwaysMet;
}

// Linux XP2 RVA 0x23c9820
void TeamDominationVictory::OnCityBuiltOrDestroyed(const Record*) {
    Invalidate();
}

// Linux XP2 RVA 0x23c9830
void TeamDominationVictory::OnCityRazed(Id, const Record* city) {
    if (city && city_transfer::IsOriginalCapital(*city)) Invalidate();
}

// Linux XP2 RVA 0x23c9850
void TeamDominationVictory::OnPlayerRemoved(Id player) {
    if (world_.game.GetTeam(player) != team_) Invalidate();
}

} // namespace c6::victory

namespace c6::victory {

// Linux XP2 RVA 0x22172a0
void TieBreaker::SetCategory(const char* value) {
    category = value ? value : "";
}

// Linux XP2 RVA 0x22172c0
void TieBreaker::SetLineItemType(const char* value) {
    m_LineItemType = value ? value : "";
    line_item_type_hash = value ? c6::initialization::MakeHash(m_LineItemType.c_str()) : 0;
}

// Linux XP2 RVA 0x2217300
void TieBreaker::SetName(const char* value) {
    name = value ? value : "";
}

// XP2 pending 0x226de60
void TieBreaker::Construct() {
    /* XP2 assembly
    0x226de60: push   r15
    0x226de62: push   r14
    0x226de64: push   r12
    0x226de66: push   rbx
    0x226de67: push   rax
    0x226de68: mov    rbx,rdi
    0x226de6b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226de70: mov    rax,QWORD PTR [rip+0x18a8391]        # 3b16208 <vtable for GameCore::Definition::ScoringLineItem+0xeeca0>
    0x226de77: add    rax,0x10
    0x226de7b: mov    QWORD PTR [rbx],rax
    0x226de7e: lea    r14,[rbx+0x28]
    0x226de82: mov    rdi,r14
    0x226de85: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226de8a: lea    r12,[rbx+0x30]
    0x226de8e: mov    rdi,r12
    0x226de91: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226de96: lea    rdi,[rbx+0x38]
    0x226de9a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226de9f: add    rsp,0x8
    0x226dea3: pop    rbx
    0x226dea4: pop    r12
    0x226dea6: pop    r14
    0x226dea8: pop    r15
    0x226deaa: ret
    0x226deab: mov    r15,rax
    0x226deae: mov    rdi,r12
    0x226deb1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226deb6: jmp    226debb
    0x226deb8: mov    r15,rax
    0x226debb: mov    rdi,r14
    0x226debe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226dec3: jmp    226dec8
    0x226dec5: mov    r15,rax
    0x226dec8: mov    rdi,rbx
    0x226decb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226ded0: mov    rdi,r15
    0x226ded3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226de60);
}

// Linux XP2 RVA 0x226dee0
void TieBreaker::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x226def0
void TieBreaker::SetIsBuildings(bool value) {
    if (value) flags |= score::buildings;
    else flags &= ~score::buildings;
}

// Linux XP2 RVA 0x226df00
void TieBreaker::SetIsCities(bool value) {
    if (value) flags |= score::cities;
    else flags &= ~score::cities;
}

// Linux XP2 RVA 0x226df10
void TieBreaker::SetIsCivics(bool value) {
    if (value) flags |= score::civics;
    else flags &= ~score::civics;
}

// Linux XP2 RVA 0x226df20
void TieBreaker::SetIsConverted(bool value) {
    if (value) flags |= score::converted;
    else flags &= ~score::converted;
}

// Linux XP2 RVA 0x226df30
void TieBreaker::SetIsDistricts(bool value) {
    if (value) flags |= score::districts;
    else flags &= ~score::districts;
}

// Linux XP2 RVA 0x226df40
void TieBreaker::SetIsEraScore(bool value) {
    if (value) flags |= score::era_score;
    else flags &= ~score::era_score;
}

// Linux XP2 RVA 0x226df50
void TieBreaker::SetIsGoldPerTurn(bool value) {
    if (value) flags |= score::gold_per_turn;
    else flags &= ~score::gold_per_turn;
}

// Linux XP2 RVA 0x226df60
void TieBreaker::SetIsGreatPeople(bool value) {
    if (value) flags |= score::great_people;
    else flags &= ~score::great_people;
}

// Linux XP2 RVA 0x226df80
void TieBreaker::SetMultiplier(float value) {
    multiplier = value;
}

// Linux XP2 RVA 0x226df90
void TieBreaker::SetIsPillage(bool value) {
    if (value) flags |= score::pillage;
    else flags &= ~score::pillage;
}

// Linux XP2 RVA 0x226dfb0
void TieBreaker::SetIsPopulation(bool value) {
    if (value) flags |= score::population;
    else flags &= ~score::population;
}

// Linux XP2 RVA 0x226dfd0
void TieBreaker::SetIsReligion(bool value) {
    if (value) flags |= score::religion;
    else flags &= ~score::religion;
}

// Linux XP2 RVA 0x226dff0
void TieBreaker::SetIsScaleByCost(bool value) {
    if (value) flags |= score::scale_by_cost;
    else flags &= ~score::scale_by_cost;
}

// Linux XP2 RVA 0x226e010
void TieBreaker::SetIsScoringScenario1(bool value) {
    if (value) flags |= score::scenario1;
    else flags &= ~score::scenario1;
}

// Linux XP2 RVA 0x226e030
void TieBreaker::SetIsScoringScenario2(bool value) {
    if (value) flags |= score::scenario2;
    else flags &= ~score::scenario2;
}

// Linux XP2 RVA 0x226e050
void TieBreaker::SetIsScoringScenario3(bool value) {
    if (value) flags |= score::scenario3;
    else flags &= ~score::scenario3;
}

// Linux XP2 RVA 0x226e070
void TieBreaker::SetIsTechs(bool value) {
    if (value) flags |= score::techs;
    else flags &= ~score::techs;
}

// Linux XP2 RVA 0x226e090
void TieBreaker::SetTieBreakerPriority(std::int32_t value) {
    priority = value;
}

// Linux XP2 RVA 0x226e0a0
void TieBreaker::SetIsTrade(bool value) {
    if (value) flags |= score::trade;
    else flags &= ~score::trade;
}

// Linux XP2 RVA 0x226e0c0
void TieBreaker::SetIsWonders(bool value) {
    if (value) flags |= score::wonders;
    else flags &= ~score::wonders;
}

// XP2 pending 0x22802c0
// XP2 pending 0x2280300
void TieBreaker::Destruct() {
    /* XP2 assembly
    0x22802c0: push   rbx
    0x22802c1: mov    rbx,rdi
    0x22802c4: mov    rax,QWORD PTR [rip+0x1895f3d]        # 3b16208 <vtable for GameCore::Definition::ScoringLineItem+0xeeca0>
    0x22802cb: add    rax,0x10
    0x22802cf: mov    QWORD PTR [rbx],rax
    0x22802d2: lea    rdi,[rbx+0x38]
    0x22802d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22802db: lea    rdi,[rbx+0x30]
    0x22802df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22802e4: lea    rdi,[rbx+0x28]
    0x22802e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22802ed: mov    rdi,rbx
    0x22802f0: pop    rbx
    0x22802f1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280300: push   rbx
    0x2280301: mov    rbx,rdi
    0x2280304: call   1f5c110 <GameCore::Definition::ScoringLineItem::~ScoringLineItem()@plt>
    0x2280309: mov    rdi,rbx
    0x228030c: pop    rbx
    0x228030d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22802c0);
}

// Linux XP2 RVA 0x2303420
void TieBreaker::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x2303950
std::uint32_t TieBreaker::GetTypeHash() const {
    return line_item_type_hash;
}

// Linux XP2 RVA 0x231e2b0
void TieBreaker::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

// Linux XP2 RVA 0x231e2e0
const char* TieBreaker::GetTypeName() const {
    return m_LineItemType.c_str();
}

// Linux XP2 RVA 0x2320be0
std::int32_t TieBreaker::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x2320f30
void TieBreaker::SetCategoryReference(const GameCore::Definition::ScoringCategory * categoryReference) {
    category_reference = categoryReference;
}

} // namespace c6::victory

namespace c6::victory {

// Linux XP2 RVA 0x23c9040
const char* TeamDominationVictory::GetTypeName() { return "REQUIREMENT_TEAM_DOMINATION_VICTORY"; }

// Linux XP2 RVA 0x23c9050
void TeamDominationVictory::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23c95d0
void TeamDominationVictory::Destruct() {
    /* XP2 assembly
    0x23c95d0: push   rbx
    0x23c95d1: mov    rbx,rdi
    0x23c95d4: call   1e573f0 <GameEffects::Requirements::TeamDominationVictory::~TeamDominationVictory()@plt>
    0x23c95d9: mov    rdi,rbx
    0x23c95dc: pop    rbx
    0x23c95dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23c95d0);
}

} // namespace c6::victory

namespace c6::victory {

// Linux XP2 RVA 0x23932b0
const char* TeamHasHighestScore::GetTypeName() { return "REQUIREMENT_TEAM_HAS_HIGHEST_SCORE"; }

// Linux XP2 RVA 0x23932c0
void TeamHasHighestScore::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2393520
void TeamHasHighestScore::Destruct() {
    /* XP2 assembly
    0x2393520: push   rbx
    0x2393521: mov    rbx,rdi
    0x2393524: call   1f88800 <GameEffects::Requirements::TeamHasHighestScore::~TeamHasHighestScore()@plt>
    0x2393529: mov    rdi,rbx
    0x239352c: pop    rbx
    0x239352d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2393520);
}

} // namespace c6::victory
