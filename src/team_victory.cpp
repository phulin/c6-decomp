#include "c6/team_victory.hpp"
#include "c6/city_transfer.hpp"
#include "c6/player_events.hpp"
#include "c6/upkeep.hpp"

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
                        const Id raw = world_.GetScoring(player).GetRawScore(item.item);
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

#if 0 // XP2 scaffold
// GameCore::Definition::ScoringLineItem
// XP2 pending 0x226de60
c6::victory::TieBreaker::TieBreaker() {
    throw "TODO: reconstruct 0x226de60";
}
// XP2 pending 0x22802c0
c6::victory::TieBreaker::~TieBreaker() {
    throw "TODO: reconstruct 0x22802c0";
}
// XP2 pending 0x2280300
c6::victory::TieBreaker::~TieBreaker() {
    throw "TODO: reconstruct 0x2280300";
}
// XP2 pending 0x2320be0
int32 c6::victory::TieBreaker::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x2320be0";
}
// XP2 pending 0x226dee0
void c6::victory::TieBreaker::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x226dee0";
}
// XP2 pending 0x2303420
void c6::victory::TieBreaker::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x2303420";
}
// XP2 pending 0x2303950
uint32 c6::victory::TieBreaker::GetTypeHash() const {
    throw "TODO: reconstruct 0x2303950";
}
// XP2 pending 0x231e2e0
const char * c6::victory::TieBreaker::GetTypeName() const {
    throw "TODO: reconstruct 0x231e2e0";
}
// XP2 pending 0x2b7c6f0
bool c6::victory::TieBreaker::IsBuildings() const {
    throw "TODO: reconstruct 0x2b7c6f0";
}
// XP2 pending 0x226def0
void c6::victory::TieBreaker::SetIsBuildings(bool buildings) {
    throw "TODO: reconstruct 0x226def0";
}
// XP2 pending 0x22172a0
void c6::victory::TieBreaker::SetCategory(const char * category) {
    throw "TODO: reconstruct 0x22172a0";
}
// XP2 pending 0x2b7c5d0
bool c6::victory::TieBreaker::IsCities() const {
    throw "TODO: reconstruct 0x2b7c5d0";
}
// XP2 pending 0x226df00
void c6::victory::TieBreaker::SetIsCities(bool cities) {
    throw "TODO: reconstruct 0x226df00";
}
// XP2 pending 0x2b7c5e0
bool c6::victory::TieBreaker::IsCivics() const {
    throw "TODO: reconstruct 0x2b7c5e0";
}
// XP2 pending 0x226df10
void c6::victory::TieBreaker::SetIsCivics(bool civics) {
    throw "TODO: reconstruct 0x226df10";
}
// XP2 pending 0x2b7c700
bool c6::victory::TieBreaker::IsConverted() const {
    throw "TODO: reconstruct 0x2b7c700";
}
// XP2 pending 0x226df20
void c6::victory::TieBreaker::SetIsConverted(bool converted) {
    throw "TODO: reconstruct 0x226df20";
}
// XP2 pending 0x2b7c5f0
bool c6::victory::TieBreaker::IsDistricts() const {
    throw "TODO: reconstruct 0x2b7c5f0";
}
// XP2 pending 0x226df30
void c6::victory::TieBreaker::SetIsDistricts(bool districts) {
    throw "TODO: reconstruct 0x226df30";
}
// XP2 pending 0x2b7c6e0
bool c6::victory::TieBreaker::IsEraScore() const {
    throw "TODO: reconstruct 0x2b7c6e0";
}
// XP2 pending 0x226df40
void c6::victory::TieBreaker::SetIsEraScore(bool eraScore) {
    throw "TODO: reconstruct 0x226df40";
}
// XP2 pending 0x2b7c670
bool c6::victory::TieBreaker::IsGoldPerTurn() const {
    throw "TODO: reconstruct 0x2b7c670";
}
// XP2 pending 0x226df50
void c6::victory::TieBreaker::SetIsGoldPerTurn(bool goldPerTurn) {
    throw "TODO: reconstruct 0x226df50";
}
// XP2 pending 0x2b7c600
bool c6::victory::TieBreaker::IsGreatPeople() const {
    throw "TODO: reconstruct 0x2b7c600";
}
// XP2 pending 0x226df60
void c6::victory::TieBreaker::SetIsGreatPeople(bool greatPeople) {
    throw "TODO: reconstruct 0x226df60";
}
// XP2 pending 0x22172c0
void c6::victory::TieBreaker::SetLineItemType(const char * lineItemType) {
    throw "TODO: reconstruct 0x22172c0";
}
// XP2 pending 0x2b7c5c0
float c6::victory::TieBreaker::GetMultiplier() const {
    throw "TODO: reconstruct 0x2b7c5c0";
}
// XP2 pending 0x226df80
void c6::victory::TieBreaker::SetMultiplier(float multiplier) {
    throw "TODO: reconstruct 0x226df80";
}
// XP2 pending 0x2217300
void c6::victory::TieBreaker::SetName(const char * name) {
    throw "TODO: reconstruct 0x2217300";
}
// XP2 pending 0x2b7c660
bool c6::victory::TieBreaker::IsPillage() const {
    throw "TODO: reconstruct 0x2b7c660";
}
// XP2 pending 0x226df90
void c6::victory::TieBreaker::SetIsPillage(bool pillage) {
    throw "TODO: reconstruct 0x226df90";
}
// XP2 pending 0x2b7c610
bool c6::victory::TieBreaker::IsPopulation() const {
    throw "TODO: reconstruct 0x2b7c610";
}
// XP2 pending 0x226dfb0
void c6::victory::TieBreaker::SetIsPopulation(bool population) {
    throw "TODO: reconstruct 0x226dfb0";
}
// XP2 pending 0x2b7c620
bool c6::victory::TieBreaker::IsReligion() const {
    throw "TODO: reconstruct 0x2b7c620";
}
// XP2 pending 0x226dfd0
void c6::victory::TieBreaker::SetIsReligion(bool religion) {
    throw "TODO: reconstruct 0x226dfd0";
}
// XP2 pending 0x226dff0
void c6::victory::TieBreaker::SetIsScaleByCost(bool scaleByCost) {
    throw "TODO: reconstruct 0x226dff0";
}
// XP2 pending 0x2b7c680
bool c6::victory::TieBreaker::IsScoringScenario1() const {
    throw "TODO: reconstruct 0x2b7c680";
}
// XP2 pending 0x226e010
void c6::victory::TieBreaker::SetIsScoringScenario1(bool scoringScenario1) {
    throw "TODO: reconstruct 0x226e010";
}
// XP2 pending 0x2b7c6a0
bool c6::victory::TieBreaker::IsScoringScenario2() const {
    throw "TODO: reconstruct 0x2b7c6a0";
}
// XP2 pending 0x226e030
void c6::victory::TieBreaker::SetIsScoringScenario2(bool scoringScenario2) {
    throw "TODO: reconstruct 0x226e030";
}
// XP2 pending 0x2b7c6c0
bool c6::victory::TieBreaker::IsScoringScenario3() const {
    throw "TODO: reconstruct 0x2b7c6c0";
}
// XP2 pending 0x226e050
void c6::victory::TieBreaker::SetIsScoringScenario3(bool scoringScenario3) {
    throw "TODO: reconstruct 0x226e050";
}
// XP2 pending 0x2b7c630
bool c6::victory::TieBreaker::IsTechs() const {
    throw "TODO: reconstruct 0x2b7c630";
}
// XP2 pending 0x226e070
void c6::victory::TieBreaker::SetIsTechs(bool techs) {
    throw "TODO: reconstruct 0x226e070";
}
// XP2 pending 0x226e090
void c6::victory::TieBreaker::SetTieBreakerPriority(int32 tieBreakerPriority) {
    throw "TODO: reconstruct 0x226e090";
}
// XP2 pending 0x2b7c650
bool c6::victory::TieBreaker::IsTrade() const {
    throw "TODO: reconstruct 0x2b7c650";
}
// XP2 pending 0x226e0a0
void c6::victory::TieBreaker::SetIsTrade(bool trade) {
    throw "TODO: reconstruct 0x226e0a0";
}
// XP2 pending 0x2b7c640
bool c6::victory::TieBreaker::IsWonders() const {
    throw "TODO: reconstruct 0x2b7c640";
}
// XP2 pending 0x226e0c0
void c6::victory::TieBreaker::SetIsWonders(bool wonders) {
    throw "TODO: reconstruct 0x226e0c0";
}
// XP2 pending 0x2320f30
void c6::victory::TieBreaker::SetCategoryReference(const GameCore::Definition::ScoringCategory * categoryReference) {
    throw "TODO: reconstruct 0x2320f30";
}
// XP2 pending 0x231e2b0
void c6::victory::TieBreaker::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231e2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamDominationVictory
// XP2 pending 0x25dba50
c6::victory::TeamDominationVictory::TeamDominationVictory() {
    throw "TODO: reconstruct 0x25dba50";
}
// XP2 pending 0x23c95d0
c6::victory::TeamDominationVictory::~TeamDominationVictory() {
    throw "TODO: reconstruct 0x23c95d0";
}
// XP2 pending 0x23c9040
const char * c6::victory::TeamDominationVictory::GetTypeName() {
    throw "TODO: reconstruct 0x23c9040";
}
// XP2 pending 0x23c9050
void c6::victory::TeamDominationVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c9050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamHasHighestScore
// XP2 pending 0x2551950
c6::victory::TeamHasHighestScore::TeamHasHighestScore() {
    throw "TODO: reconstruct 0x2551950";
}
// XP2 pending 0x2393520
c6::victory::TeamHasHighestScore::~TeamHasHighestScore() {
    throw "TODO: reconstruct 0x2393520";
}
// XP2 pending 0x23932b0
const char * c6::victory::TeamHasHighestScore::GetTypeName() {
    throw "TODO: reconstruct 0x23932b0";
}
// XP2 pending 0x23932c0
void c6::victory::TeamHasHighestScore::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23932c0";
}
#endif // XP2 scaffold
