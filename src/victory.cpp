#include "c6/victory.hpp"
#include "c6/initialization.hpp"
#include "c6/stats.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace c6::victory {
namespace {

// Linux XP2 RVA 0x2907400 (victory) and 0x295c6e0 (defeat)
template <typename Definition>
Id Find(const std::vector<Definition>& definitions, Id type) {
    const auto key = static_cast<std::uint32_t>(type);
    if (key < definitions.size()) {
        return type;
    }
    const auto it = std::ranges::find(definitions, key, &Definition::type_hash);
    return it == definitions.end() ? none : static_cast<Id>(it - definitions.begin());
}

void ReadProgress(const RequirementSet& set, std::int32_t& current, std::int32_t& total) {
    if (!set.GetProgress(current, total)) {
        current = 0;
        total = 0;
    }
}

PlotCoord DefeatLocation(const DefeatRoster* roster) {
    if (!roster) return PlotCoord::Default();
    auto location = PlotCoord::Default();
    const auto capital = std::ranges::find(roster->cities, true, &DefeatCity::capital);
    if (capital != roster->cities.end()) location = capital->location;
    // Both fallback loops are guarded by Units::GetCount, including the
    // search through cities. Delayed victims still have locations here.
    if (!location.IsValid() && !roster->units.empty()) {
        for (const auto& city : roster->cities) {
            location = city.location;
            if (location.IsValid()) break;
        }
    }
    if (!location.IsValid() && !roster->units.empty()) {
        for (const auto& unit : roster->units) {
            location = unit.location;
            if (location.IsValid()) break;
        }
    }
    return location;
}

void DetachAll(auto& entries) {
    for (const auto& entry : entries) {
        entry.unsubscribe();
    }
    while (!entries.empty()) {
        entries.pop_back();
    }
}

void DetachIf(auto& entries, auto predicate) {
    for (const auto& entry : entries) {
        if (predicate(entry)) {
            entry.unsubscribe();
        }
    }
    // Native remove_if reevaluates the predicate after the unsubscribe pass.
    std::erase_if(entries, predicate);
}

} // namespace

class PlayerDefaultDefeat::Leaf final : public requirements::SimpleRequirement {
public:
    Leaf(PlayerDefaultDefeat rule, DefeatEffects& host) : rule_(rule), host_(host) {}

    // Linux XP2 RVA 0x237d770
    ~Leaf() override {
        if (city) {
            city();
        }
        if (unit) {
            unit();
        }
    }

    Unsubscribe city;
    Unsubscribe unit;

    requirements::State Test() override {
        return static_cast<requirements::State>(rule_.Test(host_.GetRoster(rule_.owner_)));
    }

    // Linux XP2 RVA 0x237da90
    void OnCityDestroyed(const DefeatCity* victim) {
        if (victim && victim->owner == rule_.owner_) {
            Invalidate();
        }
    }

    // Linux XP2 RVA 0x237dac0
    void OnUnitDestroyed(const DefeatUnit* victim) {
        if (victim && victim->owner == rule_.owner_ &&
            (rule_.unit_type_ == none || victim->type == rule_.unit_type_)) {
            Invalidate();
        }
    }

private:
    PlayerDefaultDefeat rule_;
    DefeatEffects& host_;
};

// Linux XP2 RVA 0x2c27600
std::int32_t DefeatUnit::GetMaxDamage(std::int32_t combat_max_hit_points) const {
    return max_damage.value_or(combat_max_hit_points);
}

// Linux XP2 RVA 0x20a8dc0
bool DefeatUnit::IsDead(std::int32_t combat_max_hit_points) const {
    return damage >= GetMaxDamage(combat_max_hit_points);
}

// Linux XP2 RVA 0x237d3e0 (includes 0x2400440)
bool PlayerDefaultDefeat::OnInitialize(Id owner, std::span<const std::string_view> unit_names,
                                      DefeatArguments arguments) {
    owner_ = owner;
    if (owner_ == none) {
        return false;
    }
    ignore_units_ = arguments.ignore_units;
    ignore_cities_ = arguments.ignore_cities;
    unit_type_ = none;
    const auto name = arguments.unit_type.empty() ? "UNIT_SETTLER" : arguments.unit_type;
    if (name != "NO_UNIT") {
        const auto it = std::ranges::find(unit_names, name);
        if (it != unit_names.end()) {
            unit_type_ = static_cast<Id>(it - unit_names.begin());
        }
    }
    return true;
}

// Linux XP2 RVA 0x237d810 (includes 0x2400670, 0x2400680, 0x24006c0)
std::int32_t PlayerDefaultDefeat::Test(const DefeatRoster* subject) const {
    if (owner_ == none) {
        return 3;
    }
    if (!subject) {
        return 1;
    }
    if (!ignore_cities_ && subject->peak_cities != 0) {
        for (const auto& city : subject->cities) {
            if (!city.delayed_death) {
                return 1;
            }
        }
        return 2;
    }
    if (ignore_units_ || subject->peak_units == 0) {
        return 1;
    }
    for (const auto& unit : subject->units) {
        if (!unit.IsDead(subject->combat_max_hit_points) && !unit.delayed_death &&
            (unit_type_ == none || unit.type == unit_type_)) {
            return 1;
        }
    }
    return 2;
}

std::shared_ptr<RequirementSet> PlayerDefaultDefeat::Bind(
    DefeatEffects& host, requirements::Object subject) const {
    if (owner_ == none) {
        return {};
    }
    auto leaf = std::make_shared<Leaf>(*this, host);
    const std::weak_ptr weak = leaf;
    if (!ignore_cities_) {
        // Linux XP2 RVA 0x2400580
        leaf->city = host.SubscribeCityDestroyed([weak](const DefeatCity* city) {
            if (auto live = weak.lock()) {
                live->OnCityDestroyed(city);
            }
        });
    }
    if (!ignore_units_) {
        // Linux XP2 RVA 0x2400660
        leaf->unit = host.SubscribeUnitDestroyed([weak](const DefeatUnit* unit) {
            if (auto live = weak.lock()) {
                live->OnUnitDestroyed(unit);
            }
        });
    }
    leaf->Initialize({std::make_shared<requirements::Definition>(), subject, subject});
    auto definition = std::make_shared<requirements::SetDefinition>();
    definition->members.emplace_back("DEFAULT_DEFEAT_REQUIREMENT");
    auto set = std::make_shared<requirements::TestAll>();
    set->Initialize({definition, subject, subject, [&](const auto&, const auto&, auto) {
        return leaf;
    }});
    return set;
}

// Linux XP2 RVA 0x2a31aa0
VictoryManager::VictoryManager(VictoryEffects& effects) : effects_(effects) {}

// Linux XP2 RVA 0x2a31af0
VictoryManager::~VictoryManager() {
    // Unlike Uninitialize, vector destruction releases each handle and its
    // shared set together, in reverse order, before the player signal.
    for (auto* entries : {&victories_, &defeats_}) {
        while (!entries->empty()) {
            entries->back().unsubscribe();
            entries->pop_back();
        }
    }
    saved_.clear();
    enabled_victories_.clear();
    enabled_defeats_.clear();
    if (unsubscribe_player_) unsubscribe_player_();
}

// Linux XP2 RVA 0x2a31b30
bool VictoryManager::Initialize() {
    if (initialized_) {
        return true;
    }
    // Linux XP2 RVA 0x2a34340
    unsubscribe_player_ = effects_.SubscribePlayer([this](const Player& player) {
        InitializePlayer(player);
    });
    winning_team_ = winning_victory_ = none;
    for (const auto& d : effects_.defeats) {
        enabled_defeats_.push_back(d.configured.value_or(d.enabled_by_default));
    }
    for (const auto& v : effects_.victories) {
        enabled_victories_.push_back(v.configured.value_or(v.enabled_by_default));
    }
    initialized_ = true;
    return true;
}

// Linux XP2 RVA 0x2a31db0
bool VictoryManager::IsInitialized() const {
    return initialized_;
}

// Linux XP2 RVA 0x2a31dc0
void VictoryManager::Uninitialize() {
    if (!initialized_) {
        return;
    }
    initialized_ = false;
    if (unsubscribe_player_) {
        unsubscribe_player_();
        unsubscribe_player_ = {};
    }
    enabled_defeats_.clear();
    enabled_victories_.clear();
    saved_.clear();
    DetachAll(defeats_);
    DetachAll(victories_);
}

void VictoryManager::Bind(Scope scope, Id owner, Id type) {
    auto set = effects_.GetRequirementSet(scope, owner, type);
    if (!set) {
        return;
    }
    Unsubscribe unsubscribe;
    switch (scope) {
    case Scope::Game:
        // Linux XP2 RVA 0x2a34420
        unsubscribe = set->Subscribe([this, type](const RequirementSet* changed) {
            if (changed && changed->IsMet()) HandleGlobalDefeat(type);
        });
        break;
    case Scope::Player:
        // Linux XP2 RVA 0x2a34650
        unsubscribe = set->Subscribe([this, owner, type](const RequirementSet* changed) {
            if (changed && changed->IsMet()) HandlePlayerDefeat(owner, type);
        });
        break;
    case Scope::Team:
        // Linux XP2 RVA 0x2a34540
        unsubscribe = set->Subscribe([this, owner, type](const RequirementSet* changed) {
            if (changed && changed->IsMet()) HandleTeamVictory(owner, type);
        });
        break;
    }
    const bool team = scope == Scope::Team;
    auto& entries = team ? victories_ : defeats_;
    entries.push_back({owner, type, std::move(set), std::move(unsubscribe),
                       team && effects_.victories[type].requires_multiple_teams});
}

// Linux XP2 RVA 0x2a31f00
bool VictoryManager::InitializeGlobalDefeats() {
    for (std::size_t i = 0; i < enabled_defeats_.size(); ++i) {
        if (effects_.defeats[i].global && enabled_defeats_[i]) {
            Bind(Scope::Game, none, static_cast<Id>(i));
        }
    }
    CullRequirements();
    return true;
}

// Linux XP2 RVA 0x2a32420 (includes 0x2a34460)
bool VictoryManager::InitializePlayer(const Player& player) {
    if (effects_.world_builder || player.barbarian || player.free_cities) {
        return true;
    }
    if (!player.valid) {
        return false;
    }

    if (player.major && winning_team_ == none &&
        std::ranges::find(victories_, player.team, &Binding::owner) == victories_.end()) {
        for (std::size_t i = 0; i < enabled_victories_.size(); ++i) {
            if (enabled_victories_[i]) {
                Bind(Scope::Team, player.team, static_cast<Id>(i));
            }
        }
    }
    for (std::size_t i = 0; i < enabled_defeats_.size(); ++i) {
        if (!effects_.defeats[i].global && enabled_defeats_[i]) {
            Bind(Scope::Player, player.id, static_cast<Id>(i));
        }
    }
    CullRequirements();
    return true;
}

// Linux XP2 RVA 0x2a32320
void VictoryManager::CullRequirements() {
    // Linux XP2 RVA 0x2a346d0 (defeat) and 0x2a346f0 (victory)
    const auto cull = [](const Binding& entry) {
        return entry.set->GetState() == requirements::NeverMet;
    };
    DetachIf(defeats_, cull);
    DetachIf(victories_, cull);
}

// Linux XP2 RVA 0x2a32d40
bool VictoryManager::IsDefeatEnabled(Id type) const {
    const auto index = static_cast<std::uint32_t>(Find(effects_.defeats, type));
    return index < enabled_defeats_.size() && enabled_defeats_[index];
}

// Linux XP2 RVA 0x2a32d90
bool VictoryManager::IsVictoryEnabled(Id type) const {
    const auto index = static_cast<std::uint32_t>(Find(effects_.victories, type));
    return index < enabled_victories_.size() && enabled_victories_[index];
}

// Linux XP2 RVA 0x2a33790
Id VictoryManager::GetWinningTeam() const {
    return winning_team_;
}

// Linux XP2 RVA 0x2a33ac0
Id VictoryManager::GetWinningVictoryType() const {
    return winning_victory_;
}

// Linux XP2 RVA 0x2a34690 (defeat) and 0x2a346b0 (victory)
std::shared_ptr<RequirementSet> VictoryManager::Lookup(
    const std::vector<Binding>& entries, Id owner, Id type) {
    for (const auto& entry : entries) {
        if (entry.owner == owner && entry.type == type) {
            return entry.set;
        }
    }
    return {};
}

// Linux XP2 RVA 0x2a33ad0
std::shared_ptr<RequirementSet> VictoryManager::GetDefeatRequirements(Id type, Id player) const {
    return Lookup(defeats_, player, Find(effects_.defeats, type));
}

// Linux XP2 RVA 0x2003830
const std::vector<VictoryManager::Binding>& VictoryManager::GetVictoryRequirements() const {
    return victories_;
}

// Linux XP2 RVA 0x2a33b80
std::shared_ptr<RequirementSet> VictoryManager::GetVictoryRequirements(Id type, Id team) const {
    return Lookup(victories_, team, Find(effects_.victories, type));
}

// Linux XP2 RVA 0x2a33c40
bool VictoryManager::GetVictoryProgress(Id team, Id type, std::int32_t& current,
                                         std::int32_t& total) const {
    const Id index = Find(effects_.victories, type);
    if (const auto set = Lookup(victories_, team, index)) {
        ReadProgress(*set, current, total);
        return true;
    }
    for (const auto& row : saved_) {
        if (row.team == team && row.victory == index) {
            current = row.current;
            total = row.total;
            return true;
        }
    }
    current = 0;
    total = 0;
    return false;
}

// Linux XP2 RVA 0x2a340b0
void VictoryManager::Fill(std::span<const Id> team_map_order, std::vector<Progress>& out) const {
    out.clear();
    for (const Id team : team_map_order) {
        for (std::size_t i = 0; i < effects_.victories.size(); ++i) {
            const auto index = static_cast<Id>(i);
            if (const auto set = Lookup(victories_, team, index)) {
                Progress row{team, index, 0, 0};
                ReadProgress(*set, row.current, row.total);
                out.push_back(row);
            }
        }
    }
}

bool VictoryManager::MultipleTeams(std::optional<Id> defeated) const {
    std::vector<Id> teams;
    for (const auto* player : effects_.GetAliveMajors()) {
        if (defeated && (!player->alive || player->id == *defeated)) {
            continue;
        }
        teams.push_back(player->team);
    }
    std::ranges::sort(teams);
    return std::unique(teams.begin(), teams.end()) - teams.begin() > 1;
}

// Linux XP2 RVA 0x2a337a0
bool VictoryManager::SetWinningTeam(Id team, Id victory) {
    if (team == none || victory == none || winning_team_ != none) {
        return false;
    }
    HandleTeamVictory(team, victory);
    return true;
}

// Linux XP2 RVA 0x2a337c0 (includes 0x295c8e0)
void VictoryManager::HandleTeamVictory(Id team, Id victory) {
    if (static_cast<std::uint32_t>(victory) >= effects_.victories.size() ||
        (effects_.victories[victory].requires_multiple_teams && !MultipleTeams(std::nullopt))) {
        return;
    }
    for (const auto& entry : victories_) {
        Progress row{entry.owner, entry.type, 0, 0};
        ReadProgress(*entry.set, row.current, row.total);
        saved_.push_back(row);
        entry.unsubscribe();
    }
    while (!victories_.empty()) {
        victories_.pop_back();
    }
    winning_team_ = team;
    winning_victory_ = victory;
    effects_.TeamWon(GetWinningTeam(), victory);
    effects_.Report(Event::TeamWon, GetWinningTeam(), victory);
}

// Linux XP2 RVA 0x2a32df0 (includes 0x295c6c0, 0x2a34710, 0x2a34720, 0x2a34730)
void VictoryManager::HandlePlayerDefeat(Id player, Id defeat) {
    const auto* subject = effects_.GetValidPlayer(player);
    if (!subject || static_cast<std::uint32_t>(defeat) >= effects_.defeats.size()) {
        return;
    }

    bool request_session = false;
    if (subject->ever_alive) {
        const auto location = DefeatLocation(effects_.GetRoster(player));
        for (const auto* observer : effects_.GetAlive()) {
            const Id id = observer->id;
            if (id == player || !observer->human) continue;
            using Kind = DefeatNotice::Kind;
            DefeatNotice notice{id, Kind::Unknown};
            if (effects_.HasMet(id, player)) {
                const bool at_war = effects_.IsAtWarWith(id, player);
                const bool local = id == effects_.GetLocalPlayer();
                request_session |= at_war && local;
                notice = {id, Kind::Known, location, player, true, at_war && !local};
            } else if (subject->minor) {
                notice.kind = Kind::UnknownCityState;
            }
            if (effects_.notify_defeat) effects_.notify_defeat(notice);
        }
    }

    // Defeat subscriptions go first, but their records remain visible until
    // after the last teammate's victory requirements have been removed.
    for (const auto& entry : defeats_) {
        if (entry.owner == player) {
            entry.unsubscribe();
        }
    }
    const Id team = subject->team;
    const bool teammate = std::ranges::any_of(effects_.GetAlive(), [=](const Player* other) {
        return other->team == team && other->id != player;
    });
    if (!teammate) {
        DetachIf(victories_, [team](const Binding& entry) { return entry.owner == team; });
    }
    std::erase_if(defeats_, [player](const Binding& entry) { return entry.owner == player; });
    if (!MultipleTeams(player)) {
        DetachIf(victories_, [](const Binding& entry) { return entry.requires_multiple_teams; });
    }

    effects_.PlayerDefeated(player, defeat);
    effects_.Report(Event::PlayerDefeated, player, defeat);
    if (request_session) {
        // Globals -> Game::Instance -> Player::Manager, read after dispatch.
        effects_.RequestSession(player, effects_.GetLocalPlayer(), 0x07ad627c);
    }
}

// Linux XP2 RVA 0x2a32de0
void VictoryManager::RetirePlayer(Id player) {
    HandlePlayerDefeat(player, 0);
}

// Linux XP2 RVA 0x2a33e00
void VictoryManager::HandleGlobalDefeat(Id defeat) {
    DetachAll(victories_);
    const auto majors = effects_.GetAliveMajors();
    const std::vector<const Player*> snapshot(majors.begin(), majors.end());
    for (const auto* player : snapshot) {
        HandlePlayerDefeat(player->id, defeat);
    }
}

// Linux XP2 RVA 0x237a840
requirements::State GameTurnMaxReached::IsTurnLimitReached() const {
    if (!game_) return requirements::NotMet;
    const Id current = game_->GetCurrentGameTurn();
    const Id end = game_->GetGameEndTurn();
    if (end <= 0) return requirements::NeverMet;
    return current >= end ? requirements::AlwaysMet : requirements::NotMet;
}

// Linux XP2 RVA 0x237a8a0
bool GameTurnMaxReached::OnInitialize(const requirements::Parameters&) {
    if (unsubscribe_) unsubscribe_();
    // Linux XP2 RVA 0x23ffc90
    unsubscribe_ = begin_.Subscribe([this](Id) { OnGameTurnIncremented(); });
    return true;
}

// Linux XP2 RVA 0x237a950
GameTurnMaxReached::~GameTurnMaxReached() {
    if (unsubscribe_) unsubscribe_();
}

// Linux XP2 RVA 0x237a9d0
requirements::State GameTurnMaxReached::Test() {
    return IsTurnLimitReached();
}

// Linux XP2 RVA 0x237a9e0
void GameTurnMaxReached::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x237aa10
bool GameVictoryEnabled::OnInitialize(const requirements::Parameters&) {
    result_ = hash_ && manager_ && manager_->IsVictoryEnabled(static_cast<Id>(hash_))
        ? requirements::AlwaysMet : requirements::NeverMet;
    return true;
}

// Linux XP2 RVA 0x206f320
Id DiplomaticPoints::DiplomaticVictoryPointsRequired() const { return required; }

std::optional<Id> TeamDiplomaticVictory::LivingPlayerPoints(Id player) const {
    if (static_cast<std::uint32_t>(player) >= game_.players.size()) return {};
    const auto* member = game_.GetPlayer(player);
    if (!member || !game_.turn_state(player).IsAlive()) return {};
    const auto* stats = member->GetStats();
    if (!stats) throw std::logic_error("missing diplomatic victory stats for living teammate");
    return stats->GetDiplomaticVictoryPoints() >> 8;
}

// Linux XP2 RVA 0x23f3e80
bool TeamDiplomaticVictory::GetProgress(Id& current, Id& total) const {
    if (team_ == none) return false;
    const auto* members = game_.GetTeamPlayers(team_);
    if (!members) return false;
    current = 0;
    total = points_.DiplomaticVictoryPointsRequired();
    for (Id player : *members) {
        if (const auto value = LivingPlayerPoints(player)) current = std::max(current, *value);
    }
    return true;
}

// Linux XP2 RVA 0x23f3f80
bool TeamDiplomaticVictory::OnInitialize(const requirements::Parameters&) {
    if (team_ == none) return false;
    if (unsubscribe_) unsubscribe_();
    // Linux XP2 RVA 0x241aa60
    unsubscribe_ = begin_.Subscribe([this](Id player) { OnDiplomaticVPEarned(player); });
    return true;
}

// Linux XP2 RVA 0x23f4070
TeamDiplomaticVictory::~TeamDiplomaticVictory() {
    if (unsubscribe_) unsubscribe_();
}

// Linux XP2 RVA 0x23f40f0
requirements::State TeamDiplomaticVictory::Test() {
    if (team_ == none) return requirements::NeverMet;
    const auto* members = game_.GetTeamPlayers(team_);
    if (!members) return requirements::NotMet;
    const Id required = points_.DiplomaticVictoryPointsRequired();
    for (Id player : *members) {
        const auto value = LivingPlayerPoints(player);
        if (value && *value >= required) return requirements::AlwaysMet;
    }
    return requirements::NotMet;
}

// Linux XP2 RVA 0x23f41e0
void TeamDiplomaticVictory::OnDiplomaticVPEarned(Id player) {
    if (static_cast<std::uint32_t>(player) < game_.players.size() &&
        game_.GetPlayer(player) && game_.GetTeam(player) == team_) Invalidate();
}

} // namespace c6::victory

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>
// XP2 pending 0x22467e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x22467e0";
}
// XP2 pending 0x2249850
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2249850";
}
// XP2 pending 0x229f6b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::clear() {
    throw "TODO: reconstruct 0x229f6b0";
}
// XP2 pending 0x22bbac0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x22bbac0";
}
// XP2 pending 0x22bbb10
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::push_back(GameCore::Definition::Defeat * value) {
    throw "TODO: reconstruct 0x22bbb10";
}
// XP2 pending 0x231b640
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::begin() {
    throw "TODO: reconstruct 0x231b640";
}
// XP2 pending 0x2a349c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::begin() const {
    throw "TODO: reconstruct 0x2a349c0";
}
// XP2 pending 0x231b650
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::end() {
    throw "TODO: reconstruct 0x231b650";
}
// XP2 pending 0x2a349d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::end() const {
    throw "TODO: reconstruct 0x2a349d0";
}
// XP2 pending 0x22bbb00
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::size() const {
    throw "TODO: reconstruct 0x22bbb00";
}
// XP2 pending 0x295c6b0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat>::GetCount() const {
    throw "TODO: reconstruct 0x295c6b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>
// XP2 pending 0x22477a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x22477a0";
}
// XP2 pending 0x22478d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x22478d0";
}
// XP2 pending 0x22a64f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::clear() {
    throw "TODO: reconstruct 0x22a64f0";
}
// XP2 pending 0x2317050
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x2317050";
}
// XP2 pending 0x23170a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::push_back(GameCore::Definition::Victory * value) {
    throw "TODO: reconstruct 0x23170a0";
}
// XP2 pending 0x231f240
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::begin() {
    throw "TODO: reconstruct 0x231f240";
}
// XP2 pending 0x206df00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::begin() const {
    throw "TODO: reconstruct 0x206df00";
}
// XP2 pending 0x231f250
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::end() {
    throw "TODO: reconstruct 0x231f250";
}
// XP2 pending 0x206df10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::end() const {
    throw "TODO: reconstruct 0x206df10";
}
// XP2 pending 0x2321a40
const GameCore::Definition::Victory * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x2321a40";
}
// XP2 pending 0x2317090
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::size() const {
    throw "TODO: reconstruct 0x2317090";
}
// XP2 pending 0x295c8d0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::GetCount() const {
    throw "TODO: reconstruct 0x295c8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::VictoryManager::DefeatRequirement
// XP2 pending 0x2a34a20
GameCore::Game::VictoryManager::DefeatRequirement::DefeatRequirement() {
    throw "TODO: reconstruct 0x2a34a20";
}
// XP2 pending 0x2a34a60
GameCore::Game::VictoryManager::DefeatRequirement::~DefeatRequirement() {
    throw "TODO: reconstruct 0x2a34a60";
}
// XP2 pending 0x2a35400
GameCore::Game::VictoryManager::DefeatRequirement::DefeatRequirement(GameCore::Game::VictoryManager::DefeatRequirement &&) {
    throw "TODO: reconstruct 0x2a35400";
}
// XP2 pending 0x2a358d0
GameCore::Game::VictoryManager::DefeatRequirement & GameCore::Game::VictoryManager::DefeatRequirement::operator=(GameCore::Game::VictoryManager::DefeatRequirement &&) {
    throw "TODO: reconstruct 0x2a358d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::VictoryManager::VictoryRequirement
// XP2 pending 0x2a34a90
GameCore::Game::VictoryManager::VictoryRequirement::VictoryRequirement() {
    throw "TODO: reconstruct 0x2a34a90";
}
// XP2 pending 0x2a34ae0
GameCore::Game::VictoryManager::VictoryRequirement::~VictoryRequirement() {
    throw "TODO: reconstruct 0x2a34ae0";
}
// XP2 pending 0x2a356d0
GameCore::Game::VictoryManager::VictoryRequirement::VictoryRequirement(GameCore::Game::VictoryManager::VictoryRequirement &&) {
    throw "TODO: reconstruct 0x2a356d0";
}
// XP2 pending 0x2a35940
GameCore::Game::VictoryManager::VictoryRequirement & GameCore::Game::VictoryManager::VictoryRequirement::operator=(GameCore::Game::VictoryManager::VictoryRequirement &&) {
    throw "TODO: reconstruct 0x2a35940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameTurnMaxReached
// XP2 pending 0x25105e0
c6::victory::GameTurnMaxReached::GameTurnMaxReached() {
    throw "TODO: reconstruct 0x25105e0";
}
// XP2 pending 0x237a9b0
c6::victory::GameTurnMaxReached::~GameTurnMaxReached() {
    throw "TODO: reconstruct 0x237a9b0";
}
// XP2 pending 0x237a720
const char * c6::victory::GameTurnMaxReached::GetTypeName() {
    throw "TODO: reconstruct 0x237a720";
}
// XP2 pending 0x237a730
void c6::victory::GameTurnMaxReached::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x237a730";
}
// XP2 pending 0x237a740
void c6::victory::GameTurnMaxReached::PushTextArguments(GameEffects::LocalizedString & str) const {
    throw "TODO: reconstruct 0x237a740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameVictoryEnabled
// XP2 pending 0x24350c0
c6::victory::GameVictoryEnabled::~GameVictoryEnabled() {
    throw "TODO: reconstruct 0x24350c0";
}
// XP2 pending 0x2510df0
c6::victory::GameVictoryEnabled::GameVictoryEnabled() {
    throw "TODO: reconstruct 0x2510df0";
}
// XP2 pending 0x237a9f0
const char * c6::victory::GameVictoryEnabled::GetTypeName() {
    throw "TODO: reconstruct 0x237a9f0";
}
// XP2 pending 0x237aa00
void c6::victory::GameVictoryEnabled::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x237aa00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerDefaultDefeat
// XP2 pending 0x2519da0
GameEffects::Requirements::PlayerDefaultDefeat::PlayerDefaultDefeat() {
    throw "TODO: reconstruct 0x2519da0";
}
// XP2 pending 0x237d7f0
GameEffects::Requirements::PlayerDefaultDefeat::~PlayerDefaultDefeat() {
    throw "TODO: reconstruct 0x237d7f0";
}
// XP2 pending 0x237d2d0
const char * GameEffects::Requirements::PlayerDefaultDefeat::GetTypeName() {
    throw "TODO: reconstruct 0x237d2d0";
}
// XP2 pending 0x237d2e0
void GameEffects::Requirements::PlayerDefaultDefeat::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x237d2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamDiplomaticVictory
// XP2 pending 0x2633ed0
c6::victory::TeamDiplomaticVictory::TeamDiplomaticVictory() {
    throw "TODO: reconstruct 0x2633ed0";
}
// XP2 pending 0x23f40d0
c6::victory::TeamDiplomaticVictory::~TeamDiplomaticVictory() {
    throw "TODO: reconstruct 0x23f40d0";
}
// XP2 pending 0x23f3e40
const char * c6::victory::TeamDiplomaticVictory::GetTypeName() {
    throw "TODO: reconstruct 0x23f3e40";
}
// XP2 pending 0x23f3e50
void c6::victory::TeamDiplomaticVictory::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23f3e50";
}
// XP2 pending 0x23f4230
void c6::victory::TeamDiplomaticVictory::PushTextArguments(GameEffects::LocalizedString & str) const {
    throw "TODO: reconstruct 0x23f4230";
}
#endif // XP2 scaffold
