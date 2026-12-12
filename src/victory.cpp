#include "c6/victory.hpp"

#include <algorithm>
#include <utility>

namespace c6::victory {
namespace {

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

// The stock TestAll set has one nonpersistent requirement. State 2
// removes that requirement, so the set can only change once.
class PlayerDefaultDefeat::Set final : public RequirementSet {
public:
    Set(PlayerDefaultDefeat rule, DefeatEffects& host) : rule_(rule), host_(host) {}
    ~Set() override { Detach(); }

    Unsubscribe city;
    Unsubscribe unit;

    std::int32_t GetState() override { return state_; }
    bool IsMet() const override { return state_ == 2; }
    bool GetProgress(std::int32_t& current, std::int32_t& total) const override {
        total = 1;
        current = IsMet() ? 1 : 0;
        return true;
    }

    using Callback = std::function<void(const RequirementSet*)>;
    Unsubscribe Subscribe(Callback changed) override {
        if (IsMet()) {
            return [] {};
        }
        auto slot = std::make_shared<Callback>(std::move(changed));
        listeners_.push_back(slot);
        return [weak = std::weak_ptr(slot)] {
            if (auto callback = weak.lock()) {
                *callback = {};
            }
        };
    }

    void OnCityDestroyed(const DefeatCity* victim) {
        if (victim && victim->owner == rule_.owner_) {
            Evaluate();
        }
    }

    void OnUnitDestroyed(const DefeatUnit* victim) {
        if (victim && victim->owner == rule_.owner_ &&
            (rule_.unit_type_ == none || victim->type == rule_.unit_type_)) {
            Evaluate();
        }
    }

    void Evaluate() {
        if (IsMet()) {
            return;
        }
        state_ = rule_.Test(host_.GetRoster(rule_.owner_));
        if (!IsMet()) {
            return;
        }
        // Initial testing precedes any listeners. A destruction callback
        // holds both the set and the removed requirement through dispatch.
        auto listeners = std::move(listeners_);
        for (const auto& listener : listeners) {
            if (auto invoke = *listener) {
                invoke(this);
            }
        }
        Detach();
    }

private:
    void Detach() {
        if (city) {
            std::exchange(city, {})();
        }
        if (unit) {
            std::exchange(unit, {})();
        }
    }

    PlayerDefaultDefeat rule_;
    DefeatEffects& host_;
    std::int32_t state_ = 1;
    std::vector<std::shared_ptr<Callback>> listeners_;
};

std::int32_t DefeatUnit::GetMaxDamage(std::int32_t combat_max_hit_points) const {
    return max_damage.value_or(combat_max_hit_points);
}

bool DefeatUnit::IsDead(std::int32_t combat_max_hit_points) const {
    return damage >= GetMaxDamage(combat_max_hit_points);
}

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

std::shared_ptr<RequirementSet> PlayerDefaultDefeat::Bind(DefeatEffects& host) const {
    if (owner_ == none) {
        return {};
    }
    auto set = std::make_shared<Set>(*this, host);
    const std::weak_ptr weak = set;
    if (!ignore_cities_) {
        set->city = host.SubscribeCityDestroyed([weak](const DefeatCity* city) {
            if (auto live = weak.lock()) {
                live->OnCityDestroyed(city);
            }
        });
    }
    if (!ignore_units_) {
        set->unit = host.SubscribeUnitDestroyed([weak](const DefeatUnit* unit) {
            if (auto live = weak.lock()) {
                live->OnUnitDestroyed(unit);
            }
        });
    }
    set->Evaluate();
    return set;
}

VictoryManager::VictoryManager(VictoryEffects& effects) : effects_(effects) {}

VictoryManager::~VictoryManager() {
    Uninitialize();
}

bool VictoryManager::Initialize() {
    if (initialized_) {
        return true;
    }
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

bool VictoryManager::IsInitialized() const {
    return initialized_;
}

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
    auto unsubscribe = set->Subscribe([this, scope, owner, type](const RequirementSet* changed) {
        if (!changed || !changed->IsMet()) {
            return;
        }
        switch (scope) {
        case Scope::Game: HandleGlobalDefeat(type); break;
        case Scope::Player: HandlePlayerDefeat(owner, type); break;
        case Scope::Team: HandleTeamVictory(owner, type); break;
        }
    });
    const bool team = scope == Scope::Team;
    auto& entries = team ? victories_ : defeats_;
    entries.push_back({owner, type, std::move(set), std::move(unsubscribe),
                       team && effects_.victories[type].requires_multiple_teams});
}

bool VictoryManager::InitializeGlobalDefeats() {
    for (std::size_t i = 0; i < enabled_defeats_.size(); ++i) {
        if (effects_.defeats[i].global && enabled_defeats_[i]) {
            Bind(Scope::Game, none, static_cast<Id>(i));
        }
    }
    CullRequirements();
    return true;
}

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

void VictoryManager::CullRequirements() {
    const auto cull = [](const Binding& entry) { return entry.set->GetState() == 3; };
    DetachIf(defeats_, cull);
    DetachIf(victories_, cull);
}

bool VictoryManager::IsDefeatEnabled(Id type) const {
    const auto index = static_cast<std::uint32_t>(Find(effects_.defeats, type));
    return index < enabled_defeats_.size() && enabled_defeats_[index];
}

bool VictoryManager::IsVictoryEnabled(Id type) const {
    const auto index = static_cast<std::uint32_t>(Find(effects_.victories, type));
    return index < enabled_victories_.size() && enabled_victories_[index];
}

Id VictoryManager::GetWinningTeam() const {
    return winning_team_;
}

Id VictoryManager::GetWinningVictoryType() const {
    return winning_victory_;
}

std::shared_ptr<RequirementSet> VictoryManager::Lookup(
    const std::vector<Binding>& entries, Id owner, Id type) {
    for (const auto& entry : entries) {
        if (entry.owner == owner && entry.type == type) {
            return entry.set;
        }
    }
    return {};
}

std::shared_ptr<RequirementSet> VictoryManager::GetDefeatRequirements(Id type, Id player) const {
    return Lookup(defeats_, player, Find(effects_.defeats, type));
}

std::shared_ptr<RequirementSet> VictoryManager::GetVictoryRequirements(Id type, Id team) const {
    return Lookup(victories_, team, Find(effects_.victories, type));
}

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

bool VictoryManager::SetWinningTeam(Id team, Id victory) {
    if (team == none || victory == none || winning_team_ != none) {
        return false;
    }
    HandleTeamVictory(team, victory);
    return true;
}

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

void VictoryManager::HandlePlayerDefeat(Id player, Id defeat) {
    const auto* subject = effects_.GetValidPlayer(player);
    if (!subject || static_cast<std::uint32_t>(defeat) >= effects_.defeats.size()) {
        return;
    }

    bool request_session = false;
    if (subject->ever_alive) {
        for (const auto* observer : effects_.GetAlive()) {
            const Id id = observer->id;
            if (id != player && observer->human && effects_.HasMet(id, player)) {
                const bool at_war = effects_.IsAtWarWith(id, player);
                const bool local = id == effects_.GetLocalPlayer();
                request_session |= at_war && local;
            }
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
        effects_.RequestSession(player, effects_.GetLocalPlayer(), 0x07ad627c);
    }
}

void VictoryManager::RetirePlayer(Id player) {
    HandlePlayerDefeat(player, 0);
}

void VictoryManager::HandleGlobalDefeat(Id defeat) {
    DetachAll(victories_);
    const auto majors = effects_.GetAliveMajors();
    const std::vector<const Player*> snapshot(majors.begin(), majors.end());
    for (const auto* player : snapshot) {
        HandlePlayerDefeat(player->id, defeat);
    }
}

} // namespace c6::victory
