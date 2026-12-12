#include "c6/quests.hpp"

#include "c6/civics.hpp"
#include "c6/research.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace c6::quests {
namespace {

bool valid(const auto& values, Id id) {
    return id >= 0 && static_cast<std::size_t>(id) < values.size();
}

bool any_valid(std::size_t count, auto predicate) {
    for (std::size_t i = 0; i < count; ++i)
        if (predicate(static_cast<Id>(i))) return true;
    return false;
}

std::vector<Id> collect(std::size_t count, auto predicate) {
    std::vector<Id> result;
    for (std::size_t i = 0; i < count; ++i)
        if (predicate(static_cast<Id>(i))) result.push_back(static_cast<Id>(i));
    return result;
}

Id select_target(std::vector<Id> choices, Random& gameplay) {
    return choices.empty() ? none : RemoveAtRandom(choices, gameplay);
}

bool matches(const Quest& q, Id type, Id actor, Id target) {
    return q.type == type && q.actor == actor && q.primary == target;
}

} // namespace

// Linux XP2 RVA 0x2b5cc30
void PlayerQuests::Initialize(const influence::Player& owner, bool participant) {
    parent = &owner;
    archive_id = participant ? 0x1e0000u | static_cast<std::uint16_t>(GetPlayer().id) : 0xffffffffu;
}

// Linux XP2 RVA 0x2b5cd20
void PlayerQuests::Reset() {}

// Linux XP2 RVA 0x2b5cd30
void PlayerQuests::Uninitialize() {
    archive_id = 0xffffffffu;
}

// Linux XP2 RVA 0x2b5cdb0
const influence::Player& PlayerQuests::GetPlayer() const {
    if (!parent) throw std::logic_error("unbound player quests");
    return *parent;
}

// Linux XP2 RVA 0x2b5cd40
void PlayerQuests::DoTurn() {}

// Linux XP2 RVA 0x2b5cd50
bool PlayerQuests::CanProposeQuests() const {
    return influence::CanReceiveInfluence(GetPlayer());
}

// Linux XP2 RVA 0x2b5cd70
bool PlayerQuests::CanCompleteQuests() const {
    return influence::CanGiveInfluence(GetPlayer());
}

// Linux XP2 RVA 0x2c9aa60
Quest NewQuest() {
    return {0, none, none, none, none, none, none, none, none};
}

// Linux XP2 RVA 0x26a8d20
Id RemoveAtRandom(std::vector<Id>& choices, Random& gameplay) {
    if (choices.empty()) throw std::invalid_argument("empty quest choices");
    const auto i = gameplay.Get(static_cast<std::uint16_t>(choices.size()));
    const auto choice = choices[i];
    choices.erase(choices.begin() + i);
    return choice;
}

// Partial. The host supplies the resolved definition collection and delivers signals.
// Linux XP2 RVA 0x26a7280
void Manager::Initialize(std::vector<Kind> collection) {
    Reset();
    definitions = std::move(collection);
    SubscribeToSignals();
}

// Linux XP2 RVA 0x26a7400
void Manager::Reset() {
    assigned = 0;
    records.current.clear();
    records.completed.clear();
    definitions.clear();
}

// Linux XP2 RVA 0x26a7460
void Manager::SubscribeToSignals() {
    if (world_builder || !game_present) return;
    meeting_signal = true;
    era_signal = game_eras ? EraSignal::game : EraSignal::player;
}

// Linux XP2 RVA 0x2c94d00
Id Manager::GetType(Kind kind) const {
    const auto it = std::ranges::find(definitions, kind);
    return it == definitions.end() ? none : static_cast<Id>(it - definitions.begin());
}

// Linux XP2 RVA 0x26a77d0
bool Manager::HasActiveQuestFromPlayer(Id actor, Id client, Id type) const {
    return std::ranges::any_of(records.current, [&](const Quest& q) {
        return q.state == 1 && q.actor == actor && q.client == client && q.type == type;
    });
}

// Linux XP2 RVA 0x26a7850
Id Manager::CountActiveQuestsFromPlayer(Id actor, Id client) const {
    return static_cast<Id>(std::ranges::count_if(records.current, [&](const Quest& q) {
        return q.state == 1 && q.actor == actor && q.client == client;
    }));
}

// Linux XP2 RVA 0x26a7cb0
void Manager::AttemptNewQuests(Id client, Id actor) {
    if (CountActiveQuestsFromPlayer(actor, client) >= 1) return;
    Id latest = std::numeric_limits<Id>::min();
    Id previous = none;
    for (const auto& q : records.completed) {
        if (q.client == client && q.actor == actor && q.completed > latest) {
            latest = q.completed;
            previous = q.type;
        }
    }
    std::vector<Id> choices;
    for (const auto kind : definitions) {
        const auto type = GetType(kind);
        if (type != previous && IsValidToStartQuest(kind, client, actor)) choices.push_back(type);
    }
    if (choices.empty()) return;
    const auto type = RemoveAtRandom(choices, gameplay);
    auto q = NewQuest();
    const auto id = assigned;
    assigned = static_cast<Id>(static_cast<std::uint32_t>(assigned) + 1u);
    StartQuest(definitions.at(type), q, client, actor, id);
    records.current.push_back(q);
}

// Linux XP2 RVA 0x26a7fc0
void Manager::OnPlayersMet(Id first, Id second) {
    if (first == none || second == none) return;
    AttemptNewQuests(first, second);
    AttemptNewQuests(second, first);
}

// Linux XP2 RVA 0x26a8030
void Manager::OnGameEraChanged(Id, Id) {
    for (const auto client : ever_alive)
        for (const auto actor : ever_alive) AttemptNewQuests(client, actor);
}

// Linux XP2 RVA 0x26a80e0
void Manager::OnPlayerChangeEra(Id actor, Id, Id) {
    for (const auto client : ever_alive) AttemptNewQuests(client, actor);
}

// Linux XP2 RVA 0x2c95230
bool Manager::IsValidToStartQuest(Kind kind, Id client, Id actor) const {
    if (GetType(kind) == none || client == actor || client == none || actor == none) return false;
    const auto& giver = players.at(client);
    const auto& receiver = players.at(actor);
    if (!giver.quests.GetPlayer().alive || !receiver.quests.GetPlayer().alive ||
        !giver.quests.CanProposeQuests() || !receiver.quests.CanCompleteQuests() ||
        !giver.met.test(actor) || giver.at_war.test(actor)) return false;
    switch (kind) {
    case Kind::conversion: return IsConversionValid(client, actor);
    case Kind::trade_route: return IsTradeRouteValid(client, actor);
    case Kind::clear_camp: return IsAnyCampNearClient(client);
    case Kind::train_unit: return IsAnyUnitValid(actor);
    case Kind::district: return IsAnyDistrictValid(actor);
    case Kind::tech_boost: return IsAnyTechBoostValid(actor);
    case Kind::civic_boost: return IsAnyCivicBoostValid(actor);
    case Kind::great_person: return IsAnyClassValid(actor);
    }
    return false;
}

// Linux XP2 RVA 0x2c95310
void Manager::StartQuest(Kind kind, Quest& q, Id client, Id actor, Id id) {
    if (q.state != 0 || !IsValidToStartQuest(kind, client, actor)) return;
    q.state = 1;
    q.client = client;
    q.actor = actor;
    q.type = GetType(kind);
    q.id = id;
    q.started = turn;
    switch (kind) {
    case Kind::conversion: StartConversion(q, actor); break;
    case Kind::trade_route:
    case Kind::clear_camp: break;
    case Kind::train_unit: StartTrainUnit(q, actor); break;
    case Kind::district: StartDistrict(q, actor); break;
    case Kind::tech_boost: StartTechBoost(q, actor); break;
    case Kind::civic_boost: StartCivicBoost(q, actor); break;
    case Kind::great_person: StartGreatPerson(q, actor); break;
    }
    if (report) report(q);
    if (notify) notify(q);
}

// All eight CompleteQuest_Impl methods give one free token through the actor.
// Linux XP2 RVA 0x2c97a70
void Manager::GiveQuestReward(const Quest& q) {
    const auto& actor = players.at(q.actor);
    const auto& client = players.at(q.client);
    if (!actor.influence) throw std::logic_error("missing quest actor influence");
    const influence::Recipient recipient{
        client.quests.GetPlayer(), client.blocked_from, actor.met.test(q.client)};
    (void)actor.influence->GiveFreeTokenToPlayer(actor.quests.GetPlayer(), recipient, envoys);
}

// Linux XP2 RVA 0x2c95530
bool Manager::CompleteQuest(Quest& q) {
    if (q.state != 1) return false;
    q.state = 2;
    q.completed = turn;
    if (report) report(q);
    if (notify) notify(q);
    GiveQuestReward(q);
    return true;
}

// Linux XP2 RVA 0x2c95710
void Manager::CancelQuest(Quest& q) {
    if (q.state != 1) return;
    q.state = 3;
    // Each registered CancelQuest_Impl immediately returns.
    if (report) report(q);
}

// Linux XP2 RVA 0x2c950f0
void Manager::OnWarDeclared(Kind kind, Id first, Id second) {
    const auto type = GetType(kind);
    for (auto& q : records.current) {
        if (q.type == type && ((q.actor == first && q.client == second) ||
                               (q.client == first && q.actor == second))) CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c951a0
void Manager::OnPlayerDestroyed(Kind kind, Id player) {
    const auto type = GetType(kind);
    for (auto& q : records.current)
        if (q.type == type && (q.actor == player || q.client == player)) CancelQuest(q);
}

// Linux XP2 RVA 0x2c97a20
bool Manager::IsTradeRouteValid(Id client, Id actor) const {
    return game_present && (!outgoing_routes || outgoing_routes(actor, client) == 0);
}

// Linux XP2 RVA 0x2c97960
void Manager::OnTradeRouteStarted(Id origin_owner, Id destination_owner) {
    if (origin_owner == none || destination_owner == none) return;
    const auto type = GetType(Kind::trade_route);
    for (auto& q : records.current)
        if (q.type == type && q.actor == origin_owner && q.client == destination_owner)
            CompleteQuest(q);
}

// Linux XP2 RVA 0x2c966f0
bool Manager::IsConversionValid(Id client, Id actor) const {
    const auto& p = players.at(actor);
    const auto& capital = players.at(client).capital;
    return p.created_religion && p.religion != none && capital && capital->majority != p.religion;
}

// Linux XP2 RVA 0x2c96770
void Manager::StartConversion(Quest& q, Id actor) const {
    const auto religion = players.at(actor).religion;
    if (religion != none) q.primary = religion;
}

// Linux XP2 RVA 0x2c96650
void Manager::OnCityChangesReligion(Id owner, bool capital, Id religion) {
    const auto type = GetType(Kind::conversion);
    for (auto& q : records.current)
        if (q.type == type && q.client == owner && capital && q.primary == religion)
            CompleteQuest(q);
}

// Linux XP2 RVA 0x2c961a0
Id Manager::GetMaximumCampDistance() const {
    return 5;
}

// Linux XP2 RVA 0x2c961b0
PlotCoord Manager::GetClientLocation(Id client) const {
    const auto& capital = players.at(client).capital;
    return capital ? capital->location : PlotCoord{-9999, -9999};
}

// Linux XP2 RVA 0x2c96030
bool Manager::IsAnyCampNearClient(Id client) const {
    if (!map || camp == none) return false;
    const auto center = GetClientLocation(client);
    if (!center.IsValid()) return false;
    bool found = false;
    map->IterateNeighbors(center.x, center.y, GetMaximumCampDistance(), [&](const Map::Plot* plot) {
        if (valid(improvements, plot->index) && improvements[plot->index] == camp) found = true;
    });
    return found;
}

// Linux XP2 RVA 0x2c96130
bool Manager::IsCampNearClient(Id client, PlotCoord location) const {
    if (!map || camp == none) return false;
    const auto center = GetClientLocation(client);
    return center.IsValid() && map->GetPlotDistance(map->GetPlotIndex(center),
        map->GetPlotIndex(location)) <= GetMaximumCampDistance();
}

// Linux XP2 RVA 0x2c95ef0
void Manager::OnImprovementDestroyedByUnit(Id improvement, Id owner, PlotCoord location) {
    if (camp == none || improvement != camp || !location.IsValid()) return;
    const auto type = GetType(Kind::clear_camp);
    for (auto& q : records.current) {
        if (q.type != type) continue;
        if (q.actor == owner && IsCampNearClient(q.client, location)) CompleteQuest(q);
        else if (!IsAnyCampNearClient(q.client)) CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c99d10
bool Manager::IsTechBoostValid(Id actor, Id technology) const {
    const auto& p = players.at(actor);
    if (!techs || !p.techs || p.techs->HasTech(*techs, technology) ||
        p.techs->HasBoostBeenTriggered(*techs, technology) ||
        !valid(techs->definitions, technology) ||
        std::ranges::find(techs->boosts, technology, &research::Boost::technology) ==
            techs->boosts.end()) return false;
    const auto era = techs->definitions[technology].era;
    return era != none && era == p.era;
}

// Linux XP2 RVA 0x2c99b50
bool Manager::IsAnyTechBoostValid(Id actor) const {
    return techs && any_valid(techs->definitions.size(),
        [&](Id id) { return IsTechBoostValid(actor, id); });
}

// Linux XP2 RVA 0x2c99c50
std::vector<Id> Manager::FindValidTechBoosts(Id actor) const {
    return collect(techs ? techs->definitions.size() : 0,
        [&](Id id) { return IsTechBoostValid(actor, id); });
}

// Linux XP2 RVA 0x2c99bb0
void Manager::StartTechBoost(Quest& q, Id actor) {
    q.primary = select_target(FindValidTechBoosts(actor), gameplay);
}

// Linux XP2 RVA 0x2c99a80
void Manager::OnTechnologyBoosted(Id actor, Id technology) {
    const auto type = GetType(Kind::tech_boost);
    // This subscriber reacquires the current list after each successful award.
    std::size_t i = 0;
    while (i < records.current.size()) {
        auto& q = records.current[i];
        if (matches(q, type, actor, technology) && CompleteQuest(q)) i = 0;
        else ++i;
    }
}

// Linux XP2 RVA 0x2c999f0
void Manager::OnTechnologyResearched(Id actor, Id technology) {
    const auto type = GetType(Kind::tech_boost);
    for (auto& q : records.current)
        if (matches(q, type, actor, technology)) CancelQuest(q);
}

// Linux XP2 RVA 0x2c993b0
bool Manager::IsCivicBoostValid(Id actor, Id civic) const {
    const auto& p = players.at(actor);
    if (!culture || !p.culture || p.culture->HasCivic(*culture, civic) ||
        p.culture->HasBoostBeenTriggered(*culture, civic) ||
        !valid(culture->definitions, civic) ||
        std::ranges::find(culture->boosts, civic, &civics::Boost::civic) ==
            culture->boosts.end()) return false;
    const auto era = culture->definitions[civic].era;
    return era != none && era == p.era;
}

// Linux XP2 RVA 0x2c991f0
bool Manager::IsAnyCivicBoostValid(Id actor) const {
    return culture && any_valid(culture->definitions.size(),
        [&](Id id) { return IsCivicBoostValid(actor, id); });
}

// Linux XP2 RVA 0x2c992f0
std::vector<Id> Manager::FindValidCivicBoosts(Id actor) const {
    return collect(culture ? culture->definitions.size() : 0,
        [&](Id id) { return IsCivicBoostValid(actor, id); });
}

// Linux XP2 RVA 0x2c99250
void Manager::StartCivicBoost(Quest& q, Id actor) {
    q.primary = select_target(FindValidCivicBoosts(actor), gameplay);
}

// Linux XP2 RVA 0x2c99150
void Manager::OnCivicBoosted(Id actor, Id civic) {
    const auto type = GetType(Kind::civic_boost);
    for (auto& q : records.current)
        if (matches(q, type, actor, civic)) CompleteQuest(q);
}

// Linux XP2 RVA 0x2c990c0
void Manager::OnCivicCulturevated(Id actor, Id civic) {
    const auto type = GetType(Kind::civic_boost);
    for (auto& q : records.current)
        if (matches(q, type, actor, civic)) CancelQuest(q);
}

// Linux XP2 RVA 0x2c984b0
bool Manager::IsUnitUpgradeAvailable(Id actor, Id unit) const {
    if (!valid(units, unit)) return false;
    const auto& p = players.at(actor);
    for (const auto upgrade : units[unit].upgrades) {
        if (!valid(units, upgrade)) continue;
        const auto& u = units[upgrade];
        const bool has_tech = u.tech == none || (p.techs && techs && p.techs->HasTech(*techs, u.tech));
        const bool has_civic = u.civic == none ||
            (p.culture && culture && p.culture->HasCivic(*culture, u.civic));
        if (has_tech && has_civic && valid(p.trainable, upgrade) && p.trainable[upgrade])
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c98630
bool Manager::IsUnitValid(Id actor, Id unit) const {
    const auto& p = players.at(actor);
    if (!valid(p.trainable, unit) || !p.trainable[unit] || !valid(units, unit)) return false;
    const auto& u = units[unit];
    return u.can_train && (u.combat > 0 || u.ranged > 0 || u.bombard > 0) &&
        !IsUnitUpgradeAvailable(actor, unit) && u.prereq_era == p.era;
}

// Linux XP2 RVA 0x2c982f0
bool Manager::IsAnyUnitValid(Id actor) const {
    return any_valid(units.size(), [&](Id id) { return IsUnitValid(actor, id); });
}

// Linux XP2 RVA 0x2c983f0
std::vector<Id> Manager::FindValidUnits(Id actor) const {
    return collect(units.size(), [&](Id id) { return IsUnitValid(actor, id); });
}

// Linux XP2 RVA 0x2c98350
void Manager::StartTrainUnit(Quest& q, Id actor) {
    q.primary = select_target(FindValidUnits(actor), gameplay);
}

// Linux XP2 RVA 0x2c980e0
void Manager::OnUnitCreated(Id actor, Id unit) {
    const auto type = GetType(Kind::train_unit);
    for (auto& q : records.current)
        if (matches(q, type, actor, unit)) CompleteQuest(q);
}

void Manager::cancel_upgraded_units(Id actor) {
    if (actor == none) return;
    const auto type = GetType(Kind::train_unit);
    for (auto& q : records.current)
        if (q.type == type && q.actor == actor && IsUnitUpgradeAvailable(actor, q.primary))
            CancelQuest(q);
}

// Linux XP2 RVA 0x2c98180
void Manager::OnTrainUnitTechnologyResearched(Id actor, Id) {
    cancel_upgraded_units(actor);
}

// Linux XP2 RVA 0x2c98230
void Manager::OnTrainUnitCivicCulturevated(Id actor, Id) {
    cancel_upgraded_units(actor);
}

// Linux XP2 RVA 0x2c9a550
bool Manager::IsDistrictValid(Id actor, Id district) const {
    const auto& p = players.at(actor);
    if (!valid(p.zoneable, district) || !p.zoneable[district] || !valid(districts, district))
        return false;
    const auto& d = districts[district];
    if (!d.specialty || d.prereq_era == none ||
        great_people::GetMaxEra(eras, d.prereq_era, p.era) != p.era) return false;
    return d.max_per_player < 0 ||
        static_cast<float>(p.district_counts.at(district)) < d.max_per_player;
}

// Linux XP2 RVA 0x2c9a390
bool Manager::IsAnyDistrictValid(Id actor) const {
    return any_valid(districts.size(), [&](Id id) { return IsDistrictValid(actor, id); });
}

// Linux XP2 RVA 0x2c9a490
std::vector<Id> Manager::FindValidDistricts(Id actor) const {
    return collect(districts.size(), [&](Id id) { return IsDistrictValid(actor, id); });
}

// Linux XP2 RVA 0x2c9a3f0
void Manager::StartDistrict(Quest& q, Id actor) {
    q.primary = select_target(FindValidDistricts(actor), gameplay);
}

// Linux XP2 RVA 0x2c9a2e0
void Manager::OnDistrictConstructed(Id actor, Id district) {
    const auto type = GetType(Kind::district);
    for (auto& q : records.current)
        if (matches(q, type, actor, district)) CompleteQuest(q);
}

// Linux XP2 RVA 0x2c96fa0
bool Manager::IsClassValid(Id actor, Id person_class) const {
    const auto& p = players.at(actor);
    if (!game_present || !people || !valid(people->classes, person_class) || !p.points ||
        !people->CanEverEarnClass(*p.points, person_class, true)) return false;
    const auto era = people->GetAvailablePersonEraByClass(person_class);
    return p.era != none && era != none &&
        (great_people::GetMaxEra(people->eras, p.era, era) == p.era ||
         people->GetNextEra(p.era) == era);
}

// Linux XP2 RVA 0x2c96dd0
bool Manager::IsAnyClassValid(Id actor) const {
    return people && any_valid(people->classes.size(),
        [&](Id id) { return IsClassValid(actor, id); });
}

// Linux XP2 RVA 0x2c96ed0
std::vector<Id> Manager::FindValidClasses(Id actor) const {
    return collect(people ? people->classes.size() : 0,
        [&](Id id) { return IsClassValid(actor, id); });
}

// Linux XP2 RVA 0x2c96e30
void Manager::StartGreatPerson(Quest& q, Id actor) {
    q.primary = select_target(FindValidClasses(actor), gameplay);
}

// Linux XP2 RVA 0x2c96ce0
void Manager::OnGreatPersonCreated(Id owner, bool great_person, Id person_class) {
    if (owner == none || !great_person || !game_present || !people) return;
    const auto type = GetType(Kind::great_person);
    for (auto& q : records.current) {
        if (q.type != type) continue;
        if (q.actor == owner && q.primary == person_class) CompleteQuest(q);
        else if (!people->IsClassAvailable(q.primary)) CancelQuest(q);
    }
}

} // namespace c6::quests
