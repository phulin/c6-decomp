#include "c6/secret_societies.hpp"

#include "c6/builder.hpp"
#include "c6/capabilities.hpp"
#include "c6/envoy_orders.hpp"
#include "c6/governors.hpp"
#include "c6/player_events.hpp"
#include "c6/relations.hpp"
#include "c6/upkeep.hpp"

#include <algorithm>
#include <ranges>
#include <stdexcept>

namespace c6::secret_societies {
namespace {

const Definition* find(const Manager& manager, Id type) {
    const auto& rows = manager.definitions;
    return Hash(type) < rows.size() && rows[type] ? &*rows[type] : nullptr;
}

bool contains(const std::vector<Id>& list, Id player) {
    return std::ranges::find(list, player) != list.end();
}

Id continent(const plot_yield::Rules* rules, PlotCoord where) {
    if (!rules || !where.IsValid()) return -1;
    const auto* plot = rules->map.GetPlot(where);
    return plot ? rules->plots.at(plot->index).GetContinentType() : -1;
}

bool can_see(const diplomacy::DiplomaticRelations& relations, Id viewer, Id target) {
    const auto& player = relations.player(viewer);
    return player.HasMet(target, relations) && player.GetVisibilityOn(target) >= 3;
}

// Read the location for each eligible row. A discovery listener can move a
// unit or change a capital before the next definition gets its turn.
void attempt(Manager& manager, Id Definition::* chance, const Id& player, auto location) {
    for (Id type = 0; type < std::ssize(manager.definitions); ++type) {
        const auto& row = manager.definitions[type];
        if (!row) continue;
        const Id base = (*row).*chance;
        if (base > 0 && !manager.IsAware(player, type))
            manager.AttemptDiscoverSociety(player, type, location(), base);
    }
}

} // namespace

// Linux XP2 RVA 0x2dcbe30
SecretSociety::SecretSociety() = default;

// Linux XP2 RVA 0x2dcbea0
SecretSociety::SecretSociety(Id index) : type(index) {}

// Linux XP2 RVA 0x2dcbd00
const Manager* Manager::Get(const components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.society_index));
}

// Linux XP2 RVA 0x2dcbd20
Manager* Manager::Edit(components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.society_index));
}

// Linux XP2 RVA 0x2dcbd40
void Manager::RegisterComponent(components::Game& game, const char* name, components::Factory factory) {
    game.society_index = game.RegisterComponent(name, std::move(factory));
    game.society_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x2dcbdc0
std::unique_ptr<Manager> Manager::CreateComponent() { return std::make_unique<Manager>(); }

// Linux XP2 RVA 0x2dcbfb0
Manager::Manager() : archive_id(NotificationTarget{-1, 0x59, 0}.GetBits()) {}

// Linux XP2 RVA 0x2dcc1b0
Manager::~Manager() {
    for (auto& release : handles_ | std::views::reverse)
        if (release) release();
}

// The component factory supplies parent. Logging stays outside the simulation.
// Linux XP2 RVA 0x2dcc260
void Manager::Initialize() {
    Reset();
    SubscribeToSignals();
}

// Linux XP2 RVA 0x2dcc280
void Manager::Reset() { societies.clear(); }

// Linux XP2 RVA 0x2dcc2a0
void Manager::SubscribeToSignals() {
    if (!GetParent() || !IsActive()) return;
    auto& game = EditParent()->GetSignals();
    std::size_t index = 0;
    auto listen = [&](auto& signal, auto method) {
        auto next = signal.Subscribe([this, method](auto... args) { (this->*method)(args...); });
        auto& handle = handles_.at(index++);
        if (handle) handle();
        handle = std::move(next);
    };
    listen(game.governor_appointed, &Manager::OnGovernorAppointed);
    listen(game.game_era_changed, &Manager::OnGameEraChanged);
    listen(game.find_wonder, &Manager::OnFindWonder);
    listen(game.improvement_destroyed_by_unit, &Manager::OnImprovementDestroyedByUnit);
    listen(game.gave_influence_token, &Manager::OnPlayerGaveInfluenceToken);
    listen(game.unit_trigger_goody_hut, &Manager::OnUnitTriggerGoodyHut);
    listen(game.diplomatic_visibility_changed, &Manager::OnDiplomaticVisibilityChanged);
}

// Linux XP2 RVA 0x2dcc720
void Manager::Uninitialize() {
    Reset();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x2dcc740
void Manager::UnsubscribeFromSignals() {
    for (auto& handle : handles_)
        if (auto release = std::exchange(handle, {})) release();
}

// Linux XP2 RVA 0x2dcc7a0
const initialization::Initializer* Manager::GetParent() const { return parent; }

// Linux XP2 RVA 0x2dcc7b0
initialization::Initializer* Manager::EditParent() { return parent; }

// Linux XP2 RVA 0x2dcd950
bool Manager::IsActive() const {
    return parent && parent->capability_manager && parent->capability_manager->HasCapability(capability);
}

// Linux XP2 RVA 0x2dcc830
bool Manager::IsAllowedToUse(Id player) const {
    if (!IsActive()) return false;
    const auto& capabilities = *parent->capability_manager;
    if (parent->config.IsAnyMultiplayer()) {
        if (!parent->IsHuman(player)) return true;
        const auto allowance = capabilities.GetAllowance(player, capability);
        return allowance == 1 || allowance == 2;
    }
    return parent->GetLocalPlayer() == -1 || capabilities.GetAllowance(player, capability) == 1;
}

// Linux XP2 RVA 0x2dcc8c0
const SecretSociety* Manager::GetSociety(Id type) const {
    if (type == -1) return nullptr;
    const auto it = std::ranges::find(societies, type, &SecretSociety::type);
    return it == societies.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2dcca80
SecretSociety* Manager::EditSociety(Id type) {
    if (type == -1) return nullptr;
    const auto it = std::ranges::find(societies, type, &SecretSociety::type);
    return it == societies.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2dccaf0
void Manager::CreateSociety(Id type, PlotCoord location) {
    if (GetSociety(type) || !GetParent()) return;
    SecretSociety row(type);
    row.turn = GetParent()->GetCurrentGameTurn();
    row.location = location;
    societies.push_back(std::move(row));
}

// Linux XP2 RVA 0x2dcc7c0
bool Manager::IsMember(Id player, Id type) const {
    if (type == -1 || !IsAllowedToUse(player)) return false;
    const auto* row = GetSociety(type);
    return row && contains(row->members, player);
}

// Linux XP2 RVA 0x2dcc920
Id Manager::GetSocietyMembership(Id player) const {
    for (const auto& row : societies)
        if (IsMember(player, row.type)) return row.type;
    return -1;
}

// Linux XP2 RVA 0x2dcc9a0
bool Manager::IsMemberOfAnySociety(Id player) const { return GetSocietyMembership(player) != -1; }

// Linux XP2 RVA 0x2dcc9b0
bool Manager::IsAware(Id player, Id type) const {
    const auto* row = GetSociety(type);
    return row && contains(row->aware, player);
}

// Linux XP2 RVA 0x2dcca10
bool Manager::IsAwareOfAnySociety(Id player) const {
    for (const auto& row : societies)
        if (IsAware(player, row.type)) return true;
    return false;
}

// Linux XP2 RVA 0x2dce2b0
Id Manager::AreMembersOfSameSociety(Id first, Id second) const {
    for (const auto& row : societies) {
        const bool a = IsMember(first, row.type);
        const bool b = IsMember(second, row.type);
        if (a && b) return row.type;
    }
    return -1;
}

// Linux XP2 RVA 0x2dce350
bool Manager::IsKnownMemberOfDifferentSociety(Id first, Id second) const {
    if (!IsMemberOfAnySociety(first) || !IsMemberOfAnySociety(second)) return false;
    for (const auto& row : societies)
        if (!IsMember(first, row.type) && IsAware(first, row.type) && IsMember(second, row.type))
            return true;
    return false;
}

// Linux XP2 RVA 0x2dce430
Id Manager::GetNumPlayersInSociety(Id type) const {
    const auto* row = GetSociety(type);
    return row ? static_cast<Id>(row->members.size()) : 0;
}

// Linux XP2 RVA 0x2dccb90
void Manager::AttemptDiscoverSociety(Id player, Id type, PlotCoord location, Id base_chance) {
    if (!parent || !parent->IsMajor(player) || type == -1 || !IsAllowedToUse(player)) return;
    Id geography = 50, awareness = 50;
    const Id here = continent(plots, location);
    if (here != -1) {
        for (const auto& other : societies)
            if (other.type != type && continent(plots, other.location) == here) geography -= 20;
        geography = std::clamp(geography, 10, 50);
    }
    if (const auto* row = GetSociety(type)) {
        const Id aware = static_cast<Id>(row->aware.size());
        const Id majors = static_cast<Id>(parent->GetWasEverAliveMajorsCount());
        if (majors > 0 && aware <= majors) {
            const Id fraction_q8 = (aware * 256) / majors;
            awareness = std::clamp(((256 - fraction_q8) * 50) >> 8, 10, 50);
        }
    }
    const Id base_q8 = static_cast<Id>(Hash(base_chance) << 8);
    const Id scaled_q8 = static_cast<Id>(std::int64_t{base_q8} * (geography + awareness) / 100);
    const Id chance = std::clamp(scaled_q8 >> 8, 0, 100);
    if (EditParent()->GetRandNum(100) < chance) DiscoverSociety(player, type, location);
}

// Linux XP2 RVA 0x2dcd090
void Manager::DiscoverSociety(Id player, Id type, PlotCoord location) {
    if (!parent || !parent->IsMajor(player) || type == -1 || !IsAllowedToUse(player)) return;
    const bool first = !IsAwareOfAnySociety(player);
    if (!GetSociety(type)) CreateSociety(type, location);
    auto* row = EditSociety(type);
    if (!row || IsAware(player, type)) return;
    row->aware.push_back(player);
    if (first) {
        auto* titles = governors.at(player);
        if (!titles) {
            if (auto* active = parent->GetPlayer(player)->active_upkeep()) titles = active->governors;
        }
        if (!titles) throw std::logic_error("society discovery requires player governors");
        titles->ChangeGovernorPoints(1);
    }
    if (report) report(0xeace7288, player, type);
    if (notify) notify({0xc9d2ed78, player, type, -1, first});
    EditParent()->GetSignals().society_discovered.Emit(player, type);
}

// Linux XP2 RVA 0x2dcd310
void Manager::JoinSociety(Id player, Id type) {
    if (!parent || !parent->IsMajor(player) || !IsAllowedToUse(player)) return;
    auto* row = EditSociety(type);
    if (!row || !find(*this, type) || !IsAware(player, type) ||
        IsMember(player, type) || IsMemberOfAnySociety(player)) return;
    row->members.push_back(player);
    if (report) report(0x83d6ba74, player, type);
    if (notify) notify({0x5edb214e, player, type});
    EditParent()->GetSignals().society_joined.Emit(player, type);

    // A synchronous listener may have created another society and moved the vector.
    const auto* joined = GetSociety(type);
    if (!joined) return;
    const auto members = joined->members;
    for (Id other : members) {
        if (other == player || !parent->turn_state(player).IsAlive() ||
            !parent->turn_state(other).IsAlive()) continue;
        if (!relations) throw std::logic_error("society membership requires player diplomacy");
        if (relations->player(player).HasMet(other, *relations) &&
            relations->player(other).HasMet(player, *relations) && notify)
            notify({0x918e668a, other, type, player});
    }
    for (Id viewer : parent->GetWasEverAliveMajors()) {
        if (viewer == -1 || viewer == player || !parent->GetPlayer(viewer)) continue;
        if (!relations) throw std::logic_error("society observation requires player diplomacy");
        if (can_see(*relations, viewer, player) && !IsAware(viewer, type))
            DiscoverSociety(viewer, type, PlotCoord::Default());
    }
}

// Linux XP2 RVA 0x2dcd7f0
void Manager::LeaveSociety(Id player, Id type) {
    if (!parent || !parent->IsMajor(player)) return;
    auto* row = EditSociety(type);
    if (!row || !IsAware(player, type) || !IsMember(player, type)) return;
    // XP2 discards the end returned by eastl::remove (0x2dce910). The
    // compacted prefix overwrites earlier entries and the tail stays intact.
    auto out = row->members.begin();
    for (Id id : row->members)
        if (id != player) *out++ = id;
    if (report) report(0x6de27f3d, player, type);
    EditParent()->GetSignals().society_left.Emit(player, type);
}

// Linux XP2 RVA 0x2dcd970
void Manager::OnGovernorAppointed(const governors::Instance* governor) {
    if (!governor) return;
    for (Id type = 0; type < std::ssize(definitions); ++type) {
        const auto& row = definitions[type];
        if (row && row->governor != -1 && row->governor == governor->GetType())
            JoinSociety(governor->GetOwner(), type);
    }
}

// Linux XP2 RVA 0x2dcda30
void Manager::OnGameEraChanged(Id, Id next) {
    if (!rules) return;
    for (const auto& society : societies) {
        const auto* row = find(*this, society.type);
        if (!row || row->governor == -1) continue;
        const auto* governor = rules->FindGovernor(static_cast<Hash>(row->governor));
        if (!governor) continue;
        for (Id promotion : governor->promotions) {
            const auto& conditions = rules->promotions.at(promotion).earliest_eras;
            // The promotion hash resolves to one condition via Find.
            if (conditions.empty() || conditions.front() == -1 || conditions.front() != next) continue;
            for (Id player : society.members)
                if (notify) notify({0x04000066, player, society.type});
        }
    }
}

// Linux XP2 RVA 0x2dcdca0
void Manager::OnFindWonder(Id player, Id feature, PlotCoord location) {
    if (parent && parent->IsMajor(player) && feature != -1)
        attempt(*this, &Definition::natural_wonder, player, [=] { return location; });
}

// Linux XP2 RVA 0x2dcdda0
void Manager::OnImprovementDestroyedByUnit(Id improvement, const initialization::StartingUnit* unit) {
    if (!unit || !parent || !parent->IsMajor(unit->GetOwner())) return;
    auto& signals = parent->GetSignals();
    const auto camp = signals.build ? signals.build->GetBarbarianCampImprovement() : signals.camp;
    if (improvement == camp)
        attempt(*this, &Definition::camp, unit->owner, [=] { return unit->GetLocation(); });
}

// Linux XP2 RVA 0x2dcded0
void Manager::OnPlayerGaveInfluenceToken(Id sender, Id recipient, Id delta, Id, bool) {
    if (!parent || !parent->IsMajor(sender) || !parent->IsMinor(recipient) || delta <= 0) return;
    const auto* envoys = parent->GetSignals().envoys;
    if (!envoys) throw std::logic_error("society discovery requires recipient influence");
    if (envoys->GetTokensReceived(recipient, sender) != delta) return;
    const auto& capital = parent->GetPlayer(recipient)->capital;
    attempt(*this, &Definition::city_state, sender, [&] { return capital.value_or(PlotCoord::Default()); });
}

// Linux XP2 RVA 0x2dce070
void Manager::OnUnitTriggerGoodyHut(const initialization::StartingUnit* unit, Id hut) {
    if (unit && parent && parent->IsMajor(unit->GetOwner()) && hut != -1)
        attempt(*this, &Definition::village, unit->owner, [=] { return unit->GetLocation(); });
}

// Linux XP2 RVA 0x2dce190
void Manager::OnDiplomaticVisibilityChanged(const initialization::Player* viewer,
                                          const initialization::Player* target) {
    if (!viewer || !target) return;
    if (!relations) throw std::logic_error("society visibility requires player diplomacy");
    const Id player = viewer->GetID(), other = target->GetID();
    if (!can_see(*relations, player, other)) return;
    for (Id type = 0; type < std::ssize(definitions); ++type)
        if (definitions[type] && !IsAware(player, type) && IsMember(other, type))
            DiscoverSociety(player, type, PlotCoord::Default());
}

} // namespace c6::secret_societies

#if 0 // XP2 scaffold
// GameCore::Game::SecretSociety
// XP2 pending 0x2dce850
c6::secret_societies::SecretSociety::~SecretSociety() {
    throw "TODO: reconstruct 0x2dce850";
}
// XP2 pending 0x2dcf2c0
c6::secret_societies::SecretSociety::SecretSociety(GameCore::Game::SecretSociety &&) {
    throw "TODO: reconstruct 0x2dcf2c0";
}
// XP2 pending 0x2dcf4b0
GameCore::Game::SecretSociety & c6::secret_societies::SecretSociety::operator=(GameCore::Game::SecretSociety &&) {
    throw "TODO: reconstruct 0x2dcf4b0";
}
// XP2 pending 0x2dd0610
c6::secret_societies::SecretSociety::SecretSociety(const GameCore::Game::SecretSociety &) {
    throw "TODO: reconstruct 0x2dd0610";
}
// XP2 pending 0x2dd0940
GameCore::Game::SecretSociety & c6::secret_societies::SecretSociety::operator=(const GameCore::Game::SecretSociety &) {
    throw "TODO: reconstruct 0x2dd0940";
}
// XP2 pending 0x2dcbf10
AutoVariableString c6::secret_societies::SecretSociety::toString() const {
    throw "TODO: reconstruct 0x2dcbf10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::SecretSocietyManager
// XP2 pending 0x2dcc240
c6::secret_societies::Manager::~Manager() {
    throw "TODO: reconstruct 0x2dcc240";
}
// XP2 pending 0x2dcc690
void c6::secret_societies::Manager::InitializeLogging() {
    throw "TODO: reconstruct 0x2dcc690";
}
// XP2 pending 0x2dccf70
void c6::secret_societies::Manager::LogEvent(GameCore::SecretSocietyTypes eSociety, String::Basic sEvent) {
    throw "TODO: reconstruct 0x2dccf70";
}
#endif // XP2 scaffold
