#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/GameStream.hpp"
#include "Simulation/Requirements/Factory.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace Simulation::Requirements {

void RegisterVictoryRequirements(GameEffects::RequirementLibrary& library) {
    NativeRequirements<GameEffects::Requirements::GameVictoryEnabled>::Register(library);
}

}

namespace Simulation::Victory {

GameEffects::RequirementState Enabled(const GameCore::Game::VictoryManager* manager, std::uint64_t hash) {
    return hash && manager && manager->IsVictoryEnabled(static_cast<Id>(hash))
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet;
}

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

// Linux XP2 RVA 0x2c27600
std::int32_t DefeatUnit::GetMaxDamage(std::int32_t combat_max_hit_points) const {
    return max_damage.value_or(combat_max_hit_points);
}

// Linux XP2 RVA 0x20a8dc0
bool DefeatUnit::IsDead(std::int32_t combat_max_hit_points) const {
    return damage >= GetMaxDamage(combat_max_hit_points);
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2519da0
PlayerDefaultDefeat::PlayerDefaultDefeat() = default;

// Linux XP2 RVA 0x237d770
// Linux XP2 RVA 0x237d7f0
PlayerDefaultDefeat::~PlayerDefaultDefeat() {
    if (city_) city_();
    if (unit_) unit_();
}

GameEffects::RequirementState PlayerDefaultDefeat::Test() {
    return static_cast<GameEffects::RequirementState>(Test(host_ ? host_->GetRoster(owner_) : nullptr));
}

// Linux XP2 RVA 0x237da90
void PlayerDefaultDefeat::OnCityDestroyed(const Simulation::Victory::DefeatCity* victim) {
    if (victim && victim->owner == owner_) Invalidate();
}

// Linux XP2 RVA 0x237dac0
void PlayerDefaultDefeat::OnUnitDestroyed(const Simulation::Victory::DefeatUnit* victim) {
    if (victim && victim->owner == owner_ &&
        (unit_type_ == Simulation::Victory::none || victim->type == unit_type_)) Invalidate();
}

// Linux XP2 RVA 0x237d3e0 (includes 0x2400440)
bool PlayerDefaultDefeat::OnInitialize(Simulation::Victory::Id owner, std::span<const std::string_view> unit_names,
                                      Simulation::Victory::DefeatArguments arguments) {
    owner_ = owner;
    if (owner_ == Simulation::Victory::none) {
        return false;
    }
    ignore_units_ = arguments.ignore_units;
    ignore_cities_ = arguments.ignore_cities;
    unit_type_ = Simulation::Victory::none;
    const auto name = arguments.unit_type.empty() ? "UNIT_SETTLER" : arguments.unit_type;
    if (name != "NO_UNIT") {
        const auto it = std::ranges::find(unit_names, name);
        if (it != unit_names.end()) {
            unit_type_ = static_cast<Simulation::Victory::Id>(it - unit_names.begin());
        }
    }
    return true;
}

// Linux XP2 RVA 0x237d810 (includes 0x2400670, 0x2400680, 0x24006c0)
std::int32_t PlayerDefaultDefeat::Test(const Simulation::Victory::DefeatRoster* subject) const {
    if (owner_ == Simulation::Victory::none) {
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
            (unit_type_ == Simulation::Victory::none || unit.type == unit_type_)) {
            return 1;
        }
    }
    return 2;
}

std::shared_ptr<Simulation::Requirements::RequirementSet> PlayerDefaultDefeat::Bind(
    Simulation::Victory::DefeatEffects& host, Simulation::Requirements::Object subject) const {
    if (owner_ == Simulation::Victory::none) {
        return {};
    }
    auto leaf = std::make_shared<PlayerDefaultDefeat>();
    leaf->host_ = &host;
    leaf->owner_ = owner_;
    leaf->ignore_units_ = ignore_units_;
    leaf->ignore_cities_ = ignore_cities_;
    leaf->unit_type_ = unit_type_;
    const std::weak_ptr weak = leaf;
    if (!ignore_cities_) {
        // Linux XP2 RVA 0x2400580
        leaf->city_ = host.SubscribeCityDestroyed([weak](const Simulation::Victory::DefeatCity* city) {
            if (auto live = weak.lock()) {
                live->OnCityDestroyed(city);
            }
        });
    }
    if (!ignore_units_) {
        // Linux XP2 RVA 0x2400660
        leaf->unit_ = host.SubscribeUnitDestroyed([weak](const Simulation::Victory::DefeatUnit* unit) {
            if (auto live = weak.lock()) {
                live->OnUnitDestroyed(unit);
            }
        });
    }
    leaf->Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>(), subject, subject});
    auto definition = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
    definition->members.emplace_back("DEFAULT_DEFEAT_REQUIREMENT");
    auto set = std::make_shared<GameEffects::RequirementSets::TestAll>();
    set->Initialize({definition, subject, subject, [&](const auto&, const auto&, auto) {
        return leaf;
    }});
    return set;
}

} // namespace GameEffects::Requirements

namespace GameCore::Game {

// Linux XP2 RVA 0x2a35400
VictoryManager::DefeatRequirement::DefeatRequirement(DefeatRequirement&& other) noexcept
    : owner(other.owner), type(other.type), set(std::move(other.set)),
      unsubscribe(std::exchange(other.unsubscribe, {})) {}

// Linux XP2 RVA 0x2a356d0
VictoryManager::VictoryRequirement::VictoryRequirement(VictoryRequirement&& other) noexcept
    : owner(other.owner), type(other.type), requires_multiple_teams(other.requires_multiple_teams),
      set(std::move(other.set)), unsubscribe(std::exchange(other.unsubscribe, {})) {}

// Linux XP2 RVA 0x2a31aa0
VictoryManager::VictoryManager(Simulation::Victory::VictoryEffects& effects) : effects_(effects) {}

// Linux XP2 RVA 0x2a31af0
VictoryManager::~VictoryManager() {
    // Unlike Uninitialize, vector destruction releases each handle and its
    // shared set together, in reverse order, before the player signal.
    const auto release = [](auto& entries) {
        while (!entries.empty()) {
            entries.back().unsubscribe();
            entries.pop_back();
        }
    };
    release(victories_);
    release(defeats_);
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
    unsubscribe_player_ = effects_.SubscribePlayer([this](const Simulation::Victory::Player& player) {
        InitializePlayer(player);
    });
    winning_team_ = winning_victory_ = Simulation::Victory::none;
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
    Simulation::Victory::DetachAll(defeats_);
    Simulation::Victory::DetachAll(victories_);
}

void VictoryManager::Bind(Simulation::Victory::Scope scope, Simulation::Victory::Id owner, Simulation::Victory::Id type) {
    auto set = effects_.GetRequirementSet(scope, owner, type);
    if (!set) {
        return;
    }
    Simulation::Victory::Unsubscribe unsubscribe;
    switch (scope) {
    case Simulation::Victory::Scope::Game:
        // Linux XP2 RVA 0x2a34420
        unsubscribe = set->Subscribe([this, type](const Simulation::Requirements::RequirementSet* changed) {
            if (changed && changed->IsMet()) HandleGlobalDefeat(type);
        });
        break;
    case Simulation::Victory::Scope::Player:
        // Linux XP2 RVA 0x2a34650
        unsubscribe = set->Subscribe([this, owner, type](const Simulation::Requirements::RequirementSet* changed) {
            if (changed && changed->IsMet()) HandlePlayerDefeat(owner, type);
        });
        break;
    case Simulation::Victory::Scope::Team:
        // Linux XP2 RVA 0x2a34540
        unsubscribe = set->Subscribe([this, owner, type](const Simulation::Requirements::RequirementSet* changed) {
            if (changed && changed->IsMet()) HandleTeamVictory(owner, type);
        });
        break;
    }
    const auto bind = [&](auto& entry) {
        entry.owner = owner;
        entry.type = type;
        entry.set = std::move(set);
        entry.unsubscribe = std::move(unsubscribe);
    };
    if (scope == Simulation::Victory::Scope::Team) {
        VictoryRequirement entry;
        bind(entry);
        entry.requires_multiple_teams = effects_.victories[type].requires_multiple_teams;
        victories_.push_back(std::move(entry));
    } else {
        DefeatRequirement entry;
        bind(entry);
        defeats_.push_back(std::move(entry));
    }
}

// Linux XP2 RVA 0x2a31f00
bool VictoryManager::InitializeGlobalDefeats() {
    for (std::size_t i = 0; i < enabled_defeats_.size(); ++i) {
        if (effects_.defeats[i].global && enabled_defeats_[i]) {
            Bind(Simulation::Victory::Scope::Game, Simulation::Victory::none, static_cast<Simulation::Victory::Id>(i));
        }
    }
    CullRequirements();
    return true;
}

// Linux XP2 RVA 0x2a32420 (includes 0x2a34460)
bool VictoryManager::InitializePlayer(const Simulation::Victory::Player& player) {
    if (effects_.world_builder || player.barbarian || player.free_cities) {
        return true;
    }
    if (!player.valid) {
        return false;
    }

    if (player.major && winning_team_ == Simulation::Victory::none &&
        std::ranges::find(victories_, player.team, &VictoryRequirement::owner) == victories_.end()) {
        for (std::size_t i = 0; i < enabled_victories_.size(); ++i) {
            if (enabled_victories_[i]) {
                Bind(Simulation::Victory::Scope::Team, player.team, static_cast<Simulation::Victory::Id>(i));
            }
        }
    }
    for (std::size_t i = 0; i < enabled_defeats_.size(); ++i) {
        if (!effects_.defeats[i].global && enabled_defeats_[i]) {
            Bind(Simulation::Victory::Scope::Player, player.id, static_cast<Simulation::Victory::Id>(i));
        }
    }
    CullRequirements();
    return true;
}

// Linux XP2 RVA 0x2a32320
void VictoryManager::CullRequirements() {
    // Linux XP2 RVA 0x2a346d0 (defeat) and 0x2a346f0 (victory)
    const auto cull = [](const auto& entry) {
        return entry.set->GetState() == GameEffects::RequirementState::NeverMet;
    };
    Simulation::Victory::DetachIf(defeats_, cull);
    Simulation::Victory::DetachIf(victories_, cull);
}

// Linux XP2 RVA 0x2a32d40
bool VictoryManager::IsDefeatEnabled(Simulation::Victory::Id type) const {
    const auto index = static_cast<std::uint32_t>(Simulation::Victory::Find(effects_.defeats, type));
    return index < enabled_defeats_.size() && enabled_defeats_[index];
}

// Linux XP2 RVA 0x2a32d90
bool VictoryManager::IsVictoryEnabled(Simulation::Victory::Id type) const {
    const auto index = static_cast<std::uint32_t>(Simulation::Victory::Find(effects_.victories, type));
    return index < enabled_victories_.size() && enabled_victories_[index];
}

// Linux XP2 RVA 0x2a33790
Simulation::Victory::Id VictoryManager::GetWinningTeam() const {
    return winning_team_;
}

// Linux XP2 RVA 0x2a33ac0
Simulation::Victory::Id VictoryManager::GetWinningVictoryType() const {
    return winning_victory_;
}

// Linux XP2 RVA 0x2a34690 (defeat) and 0x2a346b0 (victory)
template<class Binding>
std::shared_ptr<Simulation::Requirements::RequirementSet> VictoryManager::Lookup(
    const std::vector<Binding>& entries, Simulation::Victory::Id owner, Simulation::Victory::Id type) {
    for (const auto& entry : entries) {
        if (entry.owner == owner && entry.type == type) {
            return entry.set;
        }
    }
    return {};
}

// Linux XP2 RVA 0x2a33ad0
std::shared_ptr<Simulation::Requirements::RequirementSet> VictoryManager::GetDefeatRequirements(Simulation::Victory::Id type, Simulation::Victory::Id player) const {
    return Lookup(defeats_, player, Simulation::Victory::Find(effects_.defeats, type));
}

// Linux XP2 RVA 0x2003830
const std::vector<VictoryManager::VictoryRequirement>& VictoryManager::GetVictoryRequirements() const {
    return victories_;
}

// Linux XP2 RVA 0x2a33b80
std::shared_ptr<Simulation::Requirements::RequirementSet> VictoryManager::GetVictoryRequirements(Simulation::Victory::Id type, Simulation::Victory::Id team) const {
    return Lookup(victories_, team, Simulation::Victory::Find(effects_.victories, type));
}

// Linux XP2 RVA 0x2a33c40
bool VictoryManager::GetVictoryProgress(Simulation::Victory::Id team, Simulation::Victory::Id type, std::int32_t& current,
                                         std::int32_t& total) const {
    const Simulation::Victory::Id index = Simulation::Victory::Find(effects_.victories, type);
    if (const auto set = Lookup(victories_, team, index)) {
        Simulation::Victory::ReadProgress(*set, current, total);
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
void VictoryManager::Fill(std::span<const Simulation::Victory::Id> team_map_order, std::vector<Simulation::Victory::Progress>& out) const {
    out.clear();
    for (const Simulation::Victory::Id team : team_map_order) {
        for (std::size_t i = 0; i < effects_.victories.size(); ++i) {
            const auto index = static_cast<Simulation::Victory::Id>(i);
            if (const auto set = Lookup(victories_, team, index)) {
                Simulation::Victory::Progress row{team, index, 0, 0};
                Simulation::Victory::ReadProgress(*set, row.current, row.total);
                out.push_back(row);
            }
        }
    }
}

bool VictoryManager::MultipleTeams(std::optional<Simulation::Victory::Id> defeated) const {
    std::vector<Simulation::Victory::Id> teams;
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
bool VictoryManager::SetWinningTeam(Simulation::Victory::Id team, Simulation::Victory::Id victory) {
    if (team == Simulation::Victory::none || victory == Simulation::Victory::none || winning_team_ != Simulation::Victory::none) {
        return false;
    }
    HandleTeamVictory(team, victory);
    return true;
}

// Linux XP2 RVA 0x2a337c0 (includes 0x295c8e0)
void VictoryManager::HandleTeamVictory(Simulation::Victory::Id team, Simulation::Victory::Id victory) {
    if (static_cast<std::uint32_t>(victory) >= effects_.victories.size() ||
        (effects_.victories[victory].requires_multiple_teams && !MultipleTeams(std::nullopt))) {
        return;
    }
    for (const auto& entry : victories_) {
        Simulation::Victory::Progress row{entry.owner, entry.type, 0, 0};
        Simulation::Victory::ReadProgress(*entry.set, row.current, row.total);
        saved_.push_back(row);
        entry.unsubscribe();
    }
    while (!victories_.empty()) {
        victories_.pop_back();
    }
    winning_team_ = team;
    winning_victory_ = victory;
    effects_.TeamWon(GetWinningTeam(), victory);
    effects_.Report(Simulation::Victory::Event::TeamWon, GetWinningTeam(), victory);
}

// Linux XP2 RVA 0x2a32df0 (includes 0x295c6c0, 0x2a34710, 0x2a34720, 0x2a34730)
void VictoryManager::HandlePlayerDefeat(Simulation::Victory::Id player, Simulation::Victory::Id defeat) {
    const auto* subject = effects_.GetValidPlayer(player);
    if (!subject || static_cast<std::uint32_t>(defeat) >= effects_.defeats.size()) {
        return;
    }

    bool request_session = false;
    if (subject->ever_alive) {
        const auto location = Simulation::Victory::DefeatLocation(effects_.GetRoster(player));
        for (const auto* observer : effects_.GetAlive()) {
            const Simulation::Victory::Id id = observer->id;
            if (id == player || !observer->human) continue;
            using Kind = Simulation::Victory::DefeatNotice::Kind;
            Simulation::Victory::DefeatNotice notice{id, Kind::Unknown};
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
    const Simulation::Victory::Id team = subject->team;
    const bool teammate = std::ranges::any_of(effects_.GetAlive(), [=](const Simulation::Victory::Player* other) {
        return other->team == team && other->id != player;
    });
    if (!teammate) {
        Simulation::Victory::DetachIf(victories_, [team](const auto& entry) { return entry.owner == team; });
    }
    std::erase_if(defeats_, [player](const auto& entry) { return entry.owner == player; });
    if (!MultipleTeams(player)) {
        Simulation::Victory::DetachIf(victories_, [](const auto& entry) { return entry.requires_multiple_teams; });
    }

    effects_.PlayerDefeated(player, defeat);
    effects_.Report(Simulation::Victory::Event::PlayerDefeated, player, defeat);
    if (request_session) {
        // Globals -> Game::Instance -> Player::Manager, read after dispatch.
        effects_.RequestSession(player, effects_.GetLocalPlayer(), 0x07ad627c);
    }
}

// Linux XP2 RVA 0x2a32de0
void VictoryManager::RetirePlayer(Simulation::Victory::Id player) {
    HandlePlayerDefeat(player, 0);
}

// Linux XP2 RVA 0x2a33e00
void VictoryManager::HandleGlobalDefeat(Simulation::Victory::Id defeat) {
    Simulation::Victory::DetachAll(victories_);
    const auto majors = effects_.GetAliveMajors();
    const std::vector<const Simulation::Victory::Player*> snapshot(majors.begin(), majors.end());
    for (const auto* player : snapshot) {
        HandlePlayerDefeat(player->id, defeat);
    }
}

} // namespace GameCore::Game

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a840
GameEffects::RequirementState GameTurnMaxReached::IsTurnLimitReached() const {
    if (!game_) return GameEffects::RequirementState::NotMet;
    const Simulation::Victory::Id current = game_->GetCurrentGameTurn();
    const Simulation::Victory::Id end = game_->GetGameEndTurn();
    if (end <= 0) return GameEffects::RequirementState::NeverMet;
    return current >= end ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237a8a0
bool GameTurnMaxReached::OnInitialize(const Simulation::Requirements::Parameters&) {
    if (unsubscribe_) unsubscribe_();
    // Linux XP2 RVA 0x23ffc90
    unsubscribe_ = begin_.Subscribe([this](Simulation::Victory::Id) { OnGameTurnIncremented(); });
    return true;
}

// Linux XP2 RVA 0x237a950
// Linux XP2 RVA 0x237a9b0
GameTurnMaxReached::~GameTurnMaxReached() {
    if (unsubscribe_) unsubscribe_();
}

// Linux XP2 RVA 0x237a9d0
GameEffects::RequirementState GameTurnMaxReached::Test() {
    return IsTurnLimitReached();
}

// Linux XP2 RVA 0x237a9e0
void GameTurnMaxReached::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x237aa10
bool GameVictoryEnabled::OnInitialize(const RequirementParameters& p) {
    using GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions()) return false;
    const auto hash = ArgumentProcessor(p).GetDefinitionHash(
        "VictoryType", GameCore::Definitions::GetVictoryDefinitions(), 0);
    const auto& game = Globals::GetContext()->stream.game;
    SetState(Simulation::Victory::Enabled(hash ? game.GetVictoryManager() : nullptr, hash));
    return true;
}

} // namespace GameEffects::Requirements

namespace Simulation::Victory {

// Linux XP2 RVA 0x206f320
Id DiplomaticPoints::DiplomaticVictoryPointsRequired() const { return required; }

}

namespace GameEffects::Requirements {

std::optional<Simulation::Victory::Id> TeamDiplomaticVictory::LivingPlayerPoints(Simulation::Victory::Id player) const {
    if (static_cast<std::uint32_t>(player) >= game_.players.size()) return {};
    const auto* member = game_.GetPlayer(player);
    if (!member || !game_.turn_state(player).IsAlive()) return {};
    const auto* stats = member->GetStats();
    if (!stats) throw std::logic_error("missing diplomatic victory stats for living teammate");
    return stats->GetDiplomaticVictoryPoints().Value().AsInt();
}

// Linux XP2 RVA 0x23f3e80
bool TeamDiplomaticVictory::GetProgress(Simulation::Victory::Id& current, Simulation::Victory::Id& total) const {
    if (team_ == Simulation::Victory::none) return false;
    const auto* members = game_.GetTeamPlayers(GameCore::TeamTypes(team_));
    if (!members) return false;
    current = 0;
    total = points_.DiplomaticVictoryPointsRequired();
    for (const auto* player : *members) {
        if (!player) continue;
        if (const auto value = LivingPlayerPoints(player->GetID())) current = std::max(current, *value);
    }
    return true;
}

// Linux XP2 RVA 0x23f3f80
bool TeamDiplomaticVictory::OnInitialize(const Simulation::Requirements::Parameters&) {
    if (team_ == Simulation::Victory::none) return false;
    if (unsubscribe_) unsubscribe_();
    // Linux XP2 RVA 0x241aa60
    unsubscribe_ = begin_.Subscribe([this](Simulation::Victory::Id player) { OnDiplomaticVPEarned(player); });
    return true;
}

// Linux XP2 RVA 0x23f4070
// Linux XP2 RVA 0x23f40d0
TeamDiplomaticVictory::~TeamDiplomaticVictory() {
    if (unsubscribe_) unsubscribe_();
}

// Linux XP2 RVA 0x23f40f0
GameEffects::RequirementState TeamDiplomaticVictory::Test() {
    if (team_ == Simulation::Victory::none) return GameEffects::RequirementState::NeverMet;
    const auto* members = game_.GetTeamPlayers(GameCore::TeamTypes(team_));
    if (!members) return GameEffects::RequirementState::NotMet;
    const Simulation::Victory::Id required = points_.DiplomaticVictoryPointsRequired();
    for (const auto* player : *members) {
        if (!player) continue;
        const auto value = LivingPlayerPoints(player->GetID());
        if (value && *value >= required) return GameEffects::RequirementState::AlwaysMet;
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23f41e0
void TeamDiplomaticVictory::OnDiplomaticVPEarned(Simulation::Victory::Id player) {
    if (static_cast<std::uint32_t>(player) < game_.players.size() &&
        game_.GetPlayer(player) && game_.GetTeam(player) == team_) Invalidate();
}

} // namespace GameEffects::Requirements

namespace GameCore::Game {

// XP2 pending 0x2a34a20
void VictoryManager::DefeatRequirement::Construct() {
    /* XP2 assembly
    0x2a34a20: push   r14
    0x2a34a22: push   rbx
    0x2a34a23: push   rax
    0x2a34a24: xorps  xmm0,xmm0
    0x2a34a27: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2a34a2b: lea    rbx,[rdi+0x8]
    0x2a34a2f: add    rdi,0x18
    0x2a34a33: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2a34a38: add    rsp,0x8
    0x2a34a3c: pop    rbx
    0x2a34a3d: pop    r14
    0x2a34a3f: ret
    0x2a34a40: mov    r14,rax
    0x2a34a43: mov    rdi,rbx
    0x2a34a46: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2a34a4b: mov    rdi,r14
    0x2a34a4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a34a20);
}

// XP2 pending 0x2a34a60
void VictoryManager::DefeatRequirement::Destruct() {
    /* XP2 assembly
    0x2a34a60: push   rbx
    0x2a34a61: mov    rbx,rdi
    0x2a34a64: lea    rdi,[rbx+0x18]
    0x2a34a68: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a34a6d: add    rbx,0x8
    0x2a34a71: mov    rdi,rbx
    0x2a34a74: pop    rbx
    0x2a34a75: jmp    1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    */
    ::xp2::unimplemented(0x2a34a60);
}

// XP2 pending 0x2a358d0
VictoryManager::DefeatRequirement & VictoryManager::DefeatRequirement::Assign(VictoryManager::DefeatRequirement &&) {
    /* XP2 assembly
    0x2a358d0: push   r14
    0x2a358d2: push   rbx
    0x2a358d3: sub    rsp,0x18
    0x2a358d7: mov    rbx,rsi
    0x2a358da: mov    r14,rdi
    0x2a358dd: mov    rax,QWORD PTR [rbx]
    0x2a358e0: mov    QWORD PTR [r14],rax
    0x2a358e3: mov    rax,QWORD PTR [rbx+0x8]
    0x2a358e7: mov    rcx,QWORD PTR [rbx+0x10]
    0x2a358eb: xorps  xmm0,xmm0
    0x2a358ee: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2a358f2: mov    rdx,QWORD PTR [r14+0x8]
    0x2a358f6: mov    QWORD PTR [rsp+0x8],rdx
    0x2a358fb: mov    QWORD PTR [r14+0x8],rax
    0x2a358ff: mov    rax,QWORD PTR [r14+0x10]
    0x2a35903: mov    QWORD PTR [rsp+0x10],rax
    0x2a35908: mov    QWORD PTR [r14+0x10],rcx
    0x2a3590c: lea    rdi,[rsp+0x8]
    0x2a35911: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2a35916: lea    rdi,[r14+0x18]
    0x2a3591a: add    rbx,0x18
    0x2a3591e: mov    rsi,rbx
    0x2a35921: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2a35926: mov    rax,r14
    0x2a35929: add    rsp,0x18
    0x2a3592d: pop    rbx
    0x2a3592e: pop    r14
    0x2a35930: ret
    */
    ::xp2::unimplemented(0x2a358d0);
}

// XP2 pending 0x2a34a90
void VictoryManager::VictoryRequirement::Construct() {
    /* XP2 assembly
    0x2a34a90: push   r14
    0x2a34a92: push   rbx
    0x2a34a93: push   rax
    0x2a34a94: xorps  xmm0,xmm0
    0x2a34a97: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2a34a9b: lea    rbx,[rdi+0x10]
    0x2a34a9f: add    rdi,0x20
    0x2a34aa3: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2a34aa8: add    rsp,0x8
    0x2a34aac: pop    rbx
    0x2a34aad: pop    r14
    0x2a34aaf: ret
    0x2a34ab0: mov    r14,rax
    0x2a34ab3: mov    rdi,rbx
    0x2a34ab6: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2a34abb: mov    rdi,r14
    0x2a34abe: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a34a90);
}

// XP2 pending 0x2a34ae0
void VictoryManager::VictoryRequirement::Destruct() {
    /* XP2 assembly
    0x2a34ae0: push   rbx
    0x2a34ae1: mov    rbx,rdi
    0x2a34ae4: lea    rdi,[rbx+0x20]
    0x2a34ae8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a34aed: add    rbx,0x10
    0x2a34af1: mov    rdi,rbx
    0x2a34af4: pop    rbx
    0x2a34af5: jmp    1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    */
    ::xp2::unimplemented(0x2a34ae0);
}

// XP2 pending 0x2a35940
VictoryManager::VictoryRequirement & VictoryManager::VictoryRequirement::Assign(VictoryManager::VictoryRequirement &&) {
    /* XP2 assembly
    0x2a35940: push   r14
    0x2a35942: push   rbx
    0x2a35943: sub    rsp,0x18
    0x2a35947: mov    rbx,rsi
    0x2a3594a: mov    r14,rdi
    0x2a3594d: mov    al,BYTE PTR [rbx+0x8]
    0x2a35950: mov    BYTE PTR [r14+0x8],al
    0x2a35954: mov    rax,QWORD PTR [rbx]
    0x2a35957: mov    QWORD PTR [r14],rax
    0x2a3595a: mov    rax,QWORD PTR [rbx+0x10]
    0x2a3595e: mov    rcx,QWORD PTR [rbx+0x18]
    0x2a35962: xorps  xmm0,xmm0
    0x2a35965: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2a35969: mov    rdx,QWORD PTR [r14+0x10]
    0x2a3596d: mov    QWORD PTR [rsp+0x8],rdx
    0x2a35972: mov    QWORD PTR [r14+0x10],rax
    0x2a35976: mov    rax,QWORD PTR [r14+0x18]
    0x2a3597a: mov    QWORD PTR [rsp+0x10],rax
    0x2a3597f: mov    QWORD PTR [r14+0x18],rcx
    0x2a35983: lea    rdi,[rsp+0x8]
    0x2a35988: call   1eca9b0 <std::__1::shared_ptr<GameEffects::IRequirementSet>::~shared_ptr()@plt>
    0x2a3598d: lea    rdi,[r14+0x20]
    0x2a35991: add    rbx,0x20
    0x2a35995: mov    rsi,rbx
    0x2a35998: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2a3599d: mov    rax,r14
    0x2a359a0: add    rsp,0x18
    0x2a359a4: pop    rbx
    0x2a359a5: pop    r14
    0x2a359a7: ret
    */
    ::xp2::unimplemented(0x2a35940);
}

} // namespace GameCore::Game

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a720
const char* GameTurnMaxReached::GetTypeName() { return "REQUIREMENT_GAME_TURN_MAX_REACHED"; }

// Linux XP2 RVA 0x237a730
void GameTurnMaxReached::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x237a740
void GameTurnMaxReached::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x237a740: push   rbp
    0x237a741: push   r15
    0x237a743: push   r14
    0x237a745: push   rbx
    0x237a746: push   rax
    0x237a747: mov    r15,rsi
    0x237a74a: mov    r14,rdi
    0x237a74d: call   1f74420 <GameEffects::Requirements::SimpleRequirement::GetSubject() const@plt>
    0x237a752: mov    rdi,QWORD PTR [rax]
    0x237a755: call   1f51c80 <GameEffects::IGameInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IGameInterface>()@plt>
    0x237a75a: mov    rbx,rax
    0x237a75d: test   rbx,rbx
    0x237a760: je     237a82f
    0x237a766: mov    rax,QWORD PTR [rbx]
    0x237a769: mov    rdi,rbx
    0x237a76c: call   QWORD PTR [rax+0x8]
    0x237a76f: mov    rdi,rax
    0x237a772: call   1ef4700 <GameCore::Game::Instance::GetMaxGameTurns() const@plt>
    0x237a777: mov    rdi,r15
    0x237a77a: mov    esi,eax
    0x237a77c: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x237a781: mov    rdi,r15
    0x237a784: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237a789: lea    rdx,[rip+0xb217e6]        # 2e9bf76 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6846>
    0x237a790: mov    rdi,r15
    0x237a793: mov    esi,eax
    0x237a795: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x237a79a: mov    rax,QWORD PTR [rbx]
    0x237a79d: mov    rdi,rbx
    0x237a7a0: call   QWORD PTR [rax+0x8]
    0x237a7a3: mov    rdi,rax
    0x237a7a6: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x237a7ab: mov    ebp,eax
    0x237a7ad: mov    rax,QWORD PTR [rbx]
    0x237a7b0: mov    rdi,rbx
    0x237a7b3: call   QWORD PTR [rax+0x8]
    0x237a7b6: mov    rdi,rax
    0x237a7b9: call   1f0ad90 <GameCore::Game::Instance::GetGameStartTurn() const@plt>
    0x237a7be: sub    ebp,eax
    0x237a7c0: mov    rdi,r15
    0x237a7c3: mov    esi,ebp
    0x237a7c5: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x237a7ca: mov    rdi,r15
    0x237a7cd: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237a7d2: lea    rdx,[rip+0xb2174f]        # 2e9bf28 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x67f8>
    0x237a7d9: mov    rdi,r15
    0x237a7dc: mov    esi,eax
    0x237a7de: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x237a7e3: mov    rdi,r14
    0x237a7e6: call   1e70ff0 <GameEffects::Requirements::GameTurnMaxReached::IsTurnLimitReached() const@plt>
    0x237a7eb: xor    edi,edi
    0x237a7ed: cmp    eax,0x2
    0x237a7f0: sete   dil
    0x237a7f4: add    edi,edi
    0x237a7f6: cmp    eax,0x3
    0x237a7f9: cmove  edi,eax
    0x237a7fc: call   1f95c20 <GameEffects::SubRequirementStateIcon(GameEffects::SubRequirementState)@plt>
    0x237a801: mov    rdi,r15
    0x237a804: mov    rsi,rax
    0x237a807: call   1f91940 <Localization::String::PushArgument(char const*)@plt>
    0x237a80c: mov    rdi,r15
    0x237a80f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x237a814: lea    rdx,[rip+0xb22c54]        # 2e9d46f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7d3f>
    0x237a81b: mov    rdi,r15
    0x237a81e: mov    esi,eax
    0x237a820: add    rsp,0x8
    0x237a824: pop    rbx
    0x237a825: pop    r14
    0x237a827: pop    r15
    0x237a829: pop    rbp
    0x237a82a: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x237a82f: add    rsp,0x8
    0x237a833: pop    rbx
    0x237a834: pop    r14
    0x237a836: pop    r15
    0x237a838: pop    rbp
    0x237a839: ret
    */
    ::xp2::unimplemented(0x237a740);
}

// Linux XP2 RVA 0x237a9f0
const char* GameVictoryEnabled::GetTypeName() { return "REQUIREMENT_GAME_VICTORY_ENABLED"; }

// Linux XP2 RVA 0x237aa00
void GameVictoryEnabled::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2510df0
GameVictoryEnabled::GameVictoryEnabled() = default;

// Linux XP2 RVA 0x237d2d0
const char* PlayerDefaultDefeat::GetTypeName() { return "REQUIREMENT_PLAYER_DEFAULT_DEFEAT"; }

// Linux XP2 RVA 0x237d2e0
void PlayerDefaultDefeat::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("PlayerDefaultDefeat");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Requirement for handling the most common causes of a player being defeated.");
    info.Argument("IgnoreCities")
        .Description("If set, the requirement will ignore checking the player's cities.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("IgnoreUnits")
        .Description("If set, the requirement will ignore checking the player's units.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("UnitType")
        .Description("If defined, the player must possess at least 1 'UnitType' or (if IgnoreCities is false) the player must possess at least one city.")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .DefaultValue("UNIT_SETTLER");
}

// Linux XP2 RVA 0x23f3e40
const char* TeamDiplomaticVictory::GetTypeName() { return "REQUIREMENT_TEAM_DIPLOMATIC_VICTORY"; }

// Linux XP2 RVA 0x23f3e50
void TeamDiplomaticVictory::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("TeamDiplomaticVictory");
    info.Description("Diplomatic victory is determined if any player in the team has obtained 'DIPLOMATIC_VICTORY_POINTS_REQUIRED' points.");
    info.SubjectInterface<GameEffects::ITeamInterface>();
}

// XP2 pending 0x23f4230
void TeamDiplomaticVictory::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23f4230: push   rbp
    0x23f4231: push   r15
    0x23f4233: push   r14
    0x23f4235: push   r13
    0x23f4237: push   r12
    0x23f4239: push   rbx
    0x23f423a: sub    rsp,0x18
    0x23f423e: mov    r15,rsi
    0x23f4241: mov    rbx,rdi
    0x23f4244: cmp    DWORD PTR [rbx+0x88],0xffffffff
    0x23f424b: je     23f435e
    0x23f4251: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x23f4256: mov    esi,DWORD PTR [rbx+0x88]
    0x23f425c: mov    rdi,rax
    0x23f425f: call   1f9fe70 <GameCore::Player::Manager::GetTeamPlayers(GameCore::TeamTypes) const@plt>
    0x23f4264: mov    rbx,rax
    0x23f4267: test   rbx,rbx
    0x23f426a: je     23f435e
    0x23f4270: mov    DWORD PTR [rsp+0x4],0x0
    0x23f4278: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x23f427d: mov    rdi,rax
    0x23f4280: call   1e364d0 <GameCore::Game::Instance::GetParameters()@plt>
    0x23f4285: mov    rdi,rax
    0x23f4288: call   1f3d8b0 <GameCore::Game::GlobalParameters::DIPLOMATIC_VICTORY_POINTS_REQUIRED() const@plt>
    0x23f428d: mov    DWORD PTR [rsp+0x8],eax
    0x23f4291: mov    rdi,rbx
    0x23f4294: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x23f4299: mov    rbp,rax
    0x23f429c: mov    rdi,rbx
    0x23f429f: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x23f42a4: mov    rbx,rax
    0x23f42a7: cmp    rbp,rbx
    0x23f42aa: je     23f4314
    0x23f42ac: lea    r12,[rsp+0x10]
    0x23f42b1: lea    r13,[rsp+0x4]
    0x23f42b6: lea    r14,[rsp+0xc]
    0x23f42bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x23f42c0: mov    rdi,QWORD PTR [rbp+0x0]
    0x23f42c4: test   rdi,rdi
    0x23f42c7: je     23f430b
    0x23f42c9: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x23f42ce: test   al,al
    0x23f42d0: je     23f430b
    0x23f42d2: mov    rdi,QWORD PTR [rbp+0x0]
    0x23f42d6: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x23f42db: mov    rdi,rax
    0x23f42de: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x23f42e3: mov    rdi,r12
    0x23f42e6: mov    rsi,rax
    0x23f42e9: call   1e59960 <TrackedValue::Value() const@plt>
    0x23f42ee: mov    rdi,r12
    0x23f42f1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23f42f6: mov    DWORD PTR [rsp+0xc],eax
    0x23f42fa: mov    rdi,r13
    0x23f42fd: mov    rsi,r14
    0x23f4300: call   1f3f3a0 <int const& Platform::Max<int>(int const&, int const&)@plt>
    0x23f4305: mov    eax,DWORD PTR [rax]
    0x23f4307: mov    DWORD PTR [rsp+0x4],eax
    0x23f430b: add    rbp,0x8
    0x23f430f: cmp    rbx,rbp
    0x23f4312: jne    23f42c0
    0x23f4314: mov    esi,DWORD PTR [rsp+0x4]
    0x23f4318: mov    rdi,r15
    0x23f431b: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23f4320: mov    rdi,r15
    0x23f4323: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23f4328: lea    rdx,[rip+0xab1380]        # 2ea56af <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xff7f>
    0x23f432f: mov    rdi,r15
    0x23f4332: mov    esi,eax
    0x23f4334: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23f4339: mov    rdi,r15
    0x23f433c: mov    esi,DWORD PTR [rsp+0x8]
    0x23f4340: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x23f4345: mov    rdi,r15
    0x23f4348: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23f434d: lea    rdx,[rip+0xab136f]        # 2ea56c3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xff93>
    0x23f4354: mov    rdi,r15
    0x23f4357: mov    esi,eax
    0x23f4359: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23f435e: add    rsp,0x18
    0x23f4362: pop    rbx
    0x23f4363: pop    r12
    0x23f4365: pop    r13
    0x23f4367: pop    r14
    0x23f4369: pop    r15
    0x23f436b: pop    rbp
    0x23f436c: ret
    */
    ::xp2::unimplemented(0x23f4230);
}

} // namespace GameEffects::Requirements

namespace GameCore::Game {

bool VictoryManager::InitializeRosterPlayer(Simulation::Victory::Id id) {
    const auto* player = effects_.GetValidPlayer(id);
    return player && InitializePlayer(*player);
}

} // namespace GameCore::Game

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x25105e0
GameTurnMaxReached::GameTurnMaxReached(const Simulation::Initialization::Initializer* game, Simulation::Requirements::Signal<Simulation::Victory::Id>& begin)
    : game_(game), begin_(begin) {}

// Linux XP2 RVA 0x2633ed0
TeamDiplomaticVictory::TeamDiplomaticVictory(const Simulation::Initialization::Initializer& game, Simulation::Victory::Id team,
                      Simulation::Requirements::Signal<Simulation::Victory::Id>& begin, const Simulation::Victory::DiplomaticPoints& points)
    : game_(game), team_(team), begin_(begin), points_(points) {}

} // namespace GameEffects::Requirements
