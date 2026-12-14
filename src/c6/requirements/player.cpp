#include "c6/stats/stats.hpp"
#include "c6/initialization/starting_grants.hpp"
#include "c6/requirements/city.hpp"
#include "c6/modifiers/modifier_arguments.hpp"
#include "c6/requirements/requirements_player_district_threshold.hpp"
#include "c6/requirements/requirements_player_type_matches.hpp"
#include "c6/requirements/player.hpp"

#include "c6/congress/congress.hpp"
#include "c6/district_placement.hpp"
#include "c6/eras/eras.hpp"
#include "c6/policies/policies.hpp"
#include "c6/production.hpp"

#include <unordered_set>

namespace c6::requirements {
namespace {
using Int = std::int32_t;

Int Add(Int a, Int b) {
    return static_cast<Int>(static_cast<std::uint32_t>(a) + b);
}
}

// Linux XP2 RVA 0x2b31530
bool PlayerView::IsHuman(const initialization::Configuration& configuration) const {
    return configuration.GetPlayerConfiguration(player.id).IsHuman();
}

// Linux XP2 RVA 0x1fcc600
Int PlayerView::GetHandicap() const { return player.difficulty; }

PlayerRequirement::~PlayerRequirement() { Disconnect(); }

void PlayerRequirement::Disconnect() {
    for (auto it = handles_.rbegin(); it != handles_.rend(); ++it) {
        if (auto stop = std::exchange(*it, {})) stop();
    }
}

const PlayerView* PlayerRequirement::ResolvePlayer(const Object& object) const {
    auto id = queries_.interface_id(object);
    return id ? queries_.player(*id) : nullptr;
}

bool PlayerRequirement::Involves(Int id) const {
    auto context = ResolvePlayer(GetContext());
    auto subject = ResolvePlayer(GetSubject());
    return (context && context->player.id == id) || (subject && subject->player.id == id);
}

// Linux XP2 RVA 0x237eac0
bool PlayerFinishedResearch::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.technology.Subscribe(
        // Linux XP2 RVA 0x2400b30
        [this](const PlayerView* player, Int tech) {
            if (player) OnTechnologyResearched(*player, tech);
        });
    handles_[1] = queries_.signals.civic.Subscribe(
        // Linux XP2 RVA 0x2400c10
        [this](const PlayerView* player, Int civic) {
            if (player) OnCivicCulturevated(*player, civic);
        });
    return true;
}

// Linux XP2 RVA 0x237ed20
State PlayerFinishedResearch::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject || !context->techs || !subject->techs ||
        !context->culture || !subject->culture || !queries_.civics) return NotMet;
    const auto count = [&](const PlayerView& p) {
        const auto techs = p.techs->GetNumTechsResearched(false);
        return Add(techs, p.culture->GetNumCivicsCompleted(*queries_.civics, false));
    };
    const Int a = count(*context);
    const Int b = count(*subject);
    if (a <= 0 && b <= 0) return NotMet;
    if (differential_ > 0) return b >= Add(a, differential_) ? Met : NotMet;
    const Int threshold = static_cast<Int>(static_cast<std::uint32_t>(b) - differential_);
    return a >= threshold ? Met : NotMet;
}

// Linux XP2 RVA 0x237edf0
void PlayerFinishedResearch::OnTechnologyResearched(const PlayerView& player, Int) {
    if (Involves(player.player.id)) Invalidate();
}

// Linux XP2 RVA 0x237ee80
void PlayerFinishedResearch::OnCivicCulturevated(const PlayerView& player, Int) {
    if (Involves(player.player.id)) Invalidate();
}

// Linux XP2 RVA 0x237fcb0
bool PlayerHasCivic::OnInitialize(const Parameters&) {
    Disconnect();
    auto id = queries_.interface_id(GetSubject());
    if (!id) return false;
    owner_ = *id;
    if (owner_ != -1 && target_ != -1) {
        handles_[0] = queries_.signals.civic.Subscribe(
            // Linux XP2 RVA 0x2401310
            [this](const PlayerView* p, Int civic) { if (p) OnCivicCompleted(*p, civic); });
    }
    return true;
}

// Linux XP2 RVA 0x237fe00
bool PlayerHasCivic::GetProgress(Int& current, Int& total) const {
    if (owner_ == -1 || target_ == -1) return false;
    total = current = 0;
    const auto* p = queries_.player(owner_);
    if (!p || !p->culture || !queries_.civics) return false;
    const auto& game = *queries_.civics;
    std::unordered_set<Int> seen;
    // Linux XP2 RVA 0x2401410
    const auto visit = [&](auto& self, Int id) -> void {
        seen.insert(id);
        total = Add(total, p->culture->GetCultureCost(game, id));
        current = Add(current, p->culture->GetCulturalProgress(game, id) >> 8);
        if (static_cast<std::size_t>(id) >= game.definitions.size() || !game.definitions[id].present) return;
        for (Int prereq : game.definitions[id].prerequisites)
            if (!seen.contains(prereq)) self(self, prereq);
    };
    visit(visit, target_);
    return true;
}

// Linux XP2 RVA 0x23801d0
State PlayerHasCivic::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    return p && p->culture && target_ != -1 && queries_.civics &&
           p->culture->HasCivic(*queries_.civics, target_) ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x2380230
void PlayerHasCivic::OnCivicCompleted(const PlayerView& p, Int civic) {
    if (civic == target_ && owner_ == p.player.id) Invalidate();
}

// Linux XP2 RVA 0x2385390
bool PlayerHasTechnology::OnInitialize(const Parameters&) {
    Disconnect();
    const auto* p = ResolvePlayer(GetSubject());
    if (!p) return false;
    owner_ = p->player.id;
    if (owner_ != -1 && target_ != -1) {
        handles_[0] = queries_.signals.technology.Subscribe(
            // Linux XP2 RVA 0x2403bf0
            [this](const PlayerView* player, Int tech) { if (player) OnTechnologyResearched(*player, tech); });
    }
    return true;
}

// Linux XP2 RVA 0x2385500
bool PlayerHasTechnology::GetProgress(Int& current, Int& total) const {
    if (owner_ == -1 || target_ == -1) return false;
    total = current = 0;
    const auto* p = queries_.player(owner_);
    if (!p || !p->techs || !queries_.technologies) return false;
    const auto& game = *queries_.technologies;
    std::unordered_set<Int> seen;
    // Linux XP2 RVA 0x2403cf0
    const auto visit = [&](auto& self, Int id) -> void {
        seen.insert(id);
        total = Add(total, p->techs->GetResearchCost(game, id));
        current = Add(current, p->techs->GetResearchProgress(game, id) >> 8);
        if (static_cast<std::size_t>(id) >= game.definitions.size() || !game.definitions[id].present) return;
        for (Int prereq : game.definitions[id].prerequisites)
            if (!seen.contains(prereq)) self(self, prereq);
    };
    visit(visit, target_);
    return true;
}

// Linux XP2 RVA 0x23858d0
State PlayerHasTechnology::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    return p && p->techs && target_ != -1 && queries_.technologies &&
           p->techs->HasTech(*queries_.technologies, target_) ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x2385930
void PlayerHasTechnology::OnTechnologyResearched(const PlayerView& p, Int tech) {
    if (tech == target_ && owner_ == p.player.id) Invalidate();
}

// Linux XP2 RVA 0x2380ee0
bool PlayerHasCompletedProject::OnInitialize(const Parameters&) {
    Disconnect();
    const auto* p = ResolvePlayer(GetSubject());
    if (!p) return false;
    owner_ = p->player.id;
    if (owner_ != -1 && target_ != -1) {
        handles_[0] = queries_.signals.project.Subscribe(
            // Linux XP2 RVA 0x2401ac0
            [this](const WorkerCityID* city, Int project) {
                if (city) OnProjectAdvanced(city->owner, project);
            });
    }
    return true;
}

// Linux XP2 RVA 0x2381110
State PlayerHasCompletedProject::Test() {
    if (target_ == -1) return NeverMet;
    const auto* p = ResolvePlayer(GetSubject());
    return p && p->projects && p->projects->GetNumProjectsAdvanced(target_) >= (minimum_q8_ >> 8)
        ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x2381190
void PlayerHasCompletedProject::OnProjectAdvanced(Int owner, Int project) {
    if (owner == owner_ && project == target_) Invalidate();
}

// Linux XP2 RVA 0x237f470
bool PlayerHandicapAtOrAbove::OnInitialize(const Parameters&) { return true; }

// Linux XP2 RVA 0x237f4e0
State PlayerHandicapAtOrAbove::Test() {
    const auto* p = ResolvePlayer(GetContext());
    return p && target_ != -1 && p->GetHandicap() >= target_ ? AlwaysMet : NeverMet;
}

// Linux XP2 RVA 0x2386140
bool PlayerIsHuman::IsEphemeral() const { return true; }

// Linux XP2 RVA 0x2386150
bool PlayerIsHuman::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.connected.Subscribe(
        // Linux XP2 RVA 0x2404260
        [this](Int id) { OnPlayerConnect(id); });
    handles_[1] = queries_.signals.disconnected.Subscribe(
        // Linux XP2 RVA 0x2404340
        [this](Int id) { OnPlayerDisconnect(id); });
    return true;
}

// Linux XP2 RVA 0x2386320
State PlayerIsHuman::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    return p && queries_.configuration && p->IsHuman(*queries_.configuration) ? Met : NotMet;
}

// Linux XP2 RVA 0x2386360
void PlayerIsHuman::OnPlayerConnect(Int id) {
    if (queries_.interface_id(GetSubject()) == id) Invalidate();
}

// Linux XP2 RVA 0x23863b0
void PlayerIsHuman::OnPlayerDisconnect(Int id) {
    if (queries_.interface_id(GetSubject()) == id) Invalidate();
}

// Linux XP2 RVA 0x2385140
bool PlayerHasSameGovernment::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.government.Subscribe(
        // Linux XP2 RVA 0x2403b10
        [this](const PlayerView* p, Int type) { if (p) OnGovernmentChanged(*p, type); });
    return true;
}

// Linux XP2 RVA 0x2385270
State PlayerHasSameGovernment::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    return a && b && a->policies && b->policies &&
           a->policies->current == b->policies->current ? Met : NotMet;
}

// Linux XP2 RVA 0x23852f0
void PlayerHasSameGovernment::OnGovernmentChanged(const PlayerView& player, Int) {
    const auto a = queries_.interface_id(GetContext());
    const auto b = queries_.interface_id(GetSubject());
    if (a && b && (*a == player.player.id || *b == player.player.id)) Invalidate();
}

// Linux XP2 RVA 0x23bcb10
bool PlayerHasDarkAge::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.dark.Subscribe(
        // Linux XP2 RVA 0x2413ec0
        [this](Int id, bool) { OnPlayerDarkAgeChanged(id, false); });
    return true;
}

// Linux XP2 RVA 0x23bcc40
State PlayerHasDarkAge::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    const auto* game = queries_.game ? queries_.game(GetContext()) : nullptr;
    return p && game && game->HasDarkAge(p->player.id) ? Met : NotMet;
}

// Linux XP2 RVA 0x23bccc0
void PlayerHasDarkAge::OnPlayerDarkAgeChanged(Int player, bool) {
    if (Involves(player)) Invalidate();
}

// Linux XP2 RVA 0x23bd560
bool PlayerHasGoldenAge::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.golden.Subscribe(
        // Linux XP2 RVA 0x2414240
        [this](Int id, bool) { OnPlayerGoldenAgeChanged(id, false); });
    return true;
}

// Linux XP2 RVA 0x23bd690
State PlayerHasGoldenAge::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    const auto* game = queries_.game ? queries_.game(GetContext()) : nullptr;
    return p && game && game->HasGoldenAge(p->player.id) ? Met : NotMet;
}

// Linux XP2 RVA 0x23bd710
void PlayerHasGoldenAge::OnPlayerGoldenAgeChanged(Int player, bool) {
    if (Involves(player)) Invalidate();
}

// Linux XP2 RVA 0x23bc020
bool PlayerHasAtLeastNumCities::OnInitialize(const Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    // Linux XP2 RVA 0x2413a50
    auto occupied = [this](Int owner, const WorkerCityID* city) { OnCityOccupied(owner, city); };
    handles_[0] = signals.occupied.Subscribe(occupied);
    handles_[1] = signals.last_occupied.Subscribe(occupied);
    handles_[2] = signals.built.Subscribe(
        // Linux XP2 RVA 0x2413b30
        [this](const WorkerCityID* city, bool) { OnCityBuilt(city); });
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2413c10
        [this](const WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23bc3d0
State PlayerHasAtLeastNumCities::Test() {
    const auto* context = ResolvePlayer(GetContext());
    return context && context->stats && context->stats->GetNumCities() >= amount_ ? Met : NotMet;
}

// Linux XP2 RVA 0x23bc420
void PlayerHasAtLeastNumCities::OnCityOccupied(Int previous, const WorkerCityID* city) {
    const auto* context = ResolvePlayer(GetContext());
    const auto subject = queries_.interface_id(GetSubject());
    if (context && subject && city && (*subject == previous || *subject == city->owner) &&
        context->player.id == previous) Invalidate();
}

// Linux XP2 RVA 0x23bc4c0
void PlayerHasAtLeastNumCities::OnCityBuilt(const WorkerCityID* city) {
    if (city && queries_.interface_id(GetContext()) == city->owner) Invalidate();
}

// Linux XP2 RVA 0x23bc520
void PlayerHasAtLeastNumCities::OnCityDestroyed(const WorkerCityID* city) {
    if (city && queries_.interface_id(GetSubject()) == city->owner) Invalidate();
}

// Linux XP2 RVA 0x23bc5b0
bool PlayerHasBuilding::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.building.Subscribe(
        // Linux XP2 RVA 0x2413cf0
        [this](const WorkerCityID* city, Int type, Int value, bool) {
            if (city && static_cast<std::uint8_t>(value)) OnBuildingCompleted(*city, type, false);
        });
    return true;
}

// Linux XP2 RVA 0x23bc740
State PlayerHasBuilding::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    return p && target_ != -1 && p->buildings && p->buildings->GetNumBuildings(target_) > 0
        ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x23bc7a0
void PlayerHasBuilding::OnBuildingCompleted(const WorkerCityID& city, Int, bool) {
    const auto* p = ResolvePlayer(GetSubject());
    if (p && p->player.id == city.owner) Invalidate();
}

// Linux XP2 RVA 0x23bcd70
bool PlayerHasDistrict::OnInitialize(const Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.district.Subscribe(
        // Linux XP2 RVA 0x2413fa0
        [this](Int owner, bool) { OnDistrictCompleted(owner, false); });
    return true;
}

// Linux XP2 RVA 0x23bcf00
State PlayerHasDistrict::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    return p && target_ != -1 && p->districts &&
           p->districts->GetNumDistrictsOfType(p->player.id, target_, false, false) > 0
        ? AlwaysMet : NotMet;
}

// Linux XP2 RVA 0x23bcf70
void PlayerHasDistrict::OnDistrictCompleted(Int owner, bool) {
    const auto* p = ResolvePlayer(GetSubject());
    if (p && p->player.id == owner) Invalidate();
}

// Linux XP2 RVA 0x2386480
std::string_view PlayerIsMinor::GetTypeName() { return "REQUIREMENT_PLAYER_IS_MINOR"; }

// Linux XP2 RVA 0x23864a0
bool PlayerIsMinor::OnInitialize(const Parameters& p) {
    auto id = queries_.interface_id(p.subject);
    if (!id) id = queries_.interface_id(p.context);
    const auto* view = id ? queries_.player(*id) : nullptr;
    State result = NeverMet;
    if (view && queries_.configuration) {
        const auto& slot = queries_.configuration->GetPlayerConfiguration(view->player.id);
        if (!slot.IsMajor() && slot.level != initialization::barbarian) result = AlwaysMet;
    }
    SetState(result);
    return true;
}

// Linux XP2 RVA 0x2386fb0
std::string_view PlayerIsTeamMember::GetTypeName() { return "REQUIREMENT_PLAYER_IS_TEAM_MEMBER"; }

// Linux XP2 RVA 0x2386fd0
bool PlayerIsTeamMember::OnInitialize(const Parameters& p) {
    State result = NeverMet;
    if (p.context && p.subject && queries_.configuration) {
        const auto team = team_(p.context);
        const auto id = team ? queries_.interface_id(p.subject) : std::nullopt;
        const auto* view = id ? queries_.player(*id) : nullptr;
        if (view && queries_.configuration->GetPlayerConfiguration(view->player.id).GetTeam() == *team)
            result = AlwaysMet;
    }
    SetState(result);
    return true;
}

// Linux XP2 RVA 0x23886b0
std::string_view PlayerOwnsObject::GetTypeName() { return "REQUIREMENT_PLAYER_OWNS_OBJECT"; }

// Linux XP2 RVA 0x23886d0
bool PlayerOwnsObject::OnInitialize(const Parameters& p) {
    State result = NeverMet;
    if (p.context && p.subject) {
        const auto a = queries_.interface_id(p.context);
        const auto b = a ? queries_.interface_id(p.subject) : std::nullopt;
        if (a && b) {
            const auto* owner = queries_.player(*a);
            const auto* object = queries_.player(*b);
            if (owner && object && owner->player.id == object->player.id) result = AlwaysMet;
        }
    }
    SetState(result);
    return true;
}

// Linux XP2 RVA 0x23bf630
std::string_view PlayerIsEmergencyTarget::GetTypeName() { return "REQUIREMENT_PLAYER_IS_EMERGENCY_TARGET"; }

// Linux XP2 RVA 0x23bf650
bool PlayerIsEmergencyTarget::OnInitialize(const Parameters& p) {
    const auto* emergency = emergency_(p.context);
    const auto subject = emergency ? queries_.interface_id(p.subject) : std::nullopt;
    SetState(subject && *subject == emergency->target ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x2389490
bool PlayerTypeMatches::OnInitialize(const Parameters& p) {
    modifiers::ArgumentProcessor args(p.definition->GetArguments(), {});
    if (!queries_.configuration) return false;
    const auto& config = *queries_.configuration;
    auto hash = [&](std::string_view key, const auto& definitions) -> std::uint32_t {
        std::string name;
        if (!args.TryGetValue(key, name)) return 0;
        const auto value = initialization::MakeHash(name.c_str());
        return definitions.contains(value) ? value : 0;
    };
    const auto civilization = hash("CivilizationType", config.civilizations);
    const auto leader = hash("LeaderType", config.leaders);
    const auto id = queries_.interface_id(GetSubject());
    if (!id) return false;
    const auto* player = queries_.player(*id);
    bool matches = player != nullptr;
    if (matches && civilization)
        matches = config.GetPlayerConfiguration(player->player.id).civilization == civilization;
    if (matches && leader)
        matches = config.GetPlayerConfiguration(player->player.id).leader == leader;
    SetState(matches ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x23b9b20
bool PlayerDistrictThreshold::OnInitialize(const Parameters& p) {
    modifiers::ArgumentProcessor args(p.definition->GetArguments(), {});
    m_iDistrictPercentThreshold = args.GetNumericValue("DistrictPercentThreshold", 0) >> 8;
    m_bAboveThreshold = args.GetBooleanValue("AboveThreshold", true);
    m_iMinNumberDistricts = args.GetNumericValue("MinDistrictsNeeded", 3 * 256) >> 8;
    Disconnect();
    auto weak = weak_from_this();
    handles_[0] = cities_.city_built.Subscribe(
        // Linux XP2 RVA 0x2412810
        [weak](const CityView* city, bool) {
            if (auto self = weak.lock()) static_cast<PlayerDistrictThreshold&>(*self).OnCityBuilt(*city);
        });
    handles_[1] = cities_.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x24129b0
        [weak](const CityView* city) {
            if (auto self = weak.lock(); self && city)
                static_cast<PlayerDistrictThreshold&>(*self).OnCityDestroyed(*city);
        });
    handles_[2] = cities_.population.Subscribe(
        // Linux XP2 RVA 0x2412b50
        [weak](const CityView* city, Int change) {
            if (auto self = weak.lock(); self && city)
                static_cast<PlayerDistrictThreshold&>(*self).OnCityPopulationChanged(*city, change);
        });
    handles_[3] = queries_.signals.district.Subscribe(
        // Linux XP2 RVA 0x2412cf0
        [weak](Int owner, bool) {
            if (auto self = weak.lock()) static_cast<PlayerDistrictThreshold&>(*self).OnDistrictConstructed(owner);
        });
    return true;
}

// Linux XP2 RVA 0x23ba480
State PlayerDistrictThreshold::Test() {
    ResolvePlayer(GetContext());
    const auto* player = ResolvePlayer(GetSubject());
    if (!player || !player->stats || !player->districts) return NotMet;
    const auto completed = player->stats->GetNumDistrictsCompleted(true, true);
    const auto& world = *player->districts;
    const auto& owner = world.terrain.builder.game.players.at(player->player.id);
    const auto possible = std::max(1, stats::Stats::GetNumDistrictsPossible(owner, world.population_per));
    if (possible < m_iMinNumberDistricts) return NotMet;
    const auto percent = static_cast<Int>(static_cast<std::uint32_t>(completed) * 100u) / possible;
    return (m_bAboveThreshold ? percent > m_iDistrictPercentThreshold
                              : percent < m_iDistrictPercentThreshold) ? Met : NotMet;
}

// Linux XP2 RVA 0x23ba540
void PlayerDistrictThreshold::OnCityBuilt(const CityView& city) {
    const auto* player = ResolvePlayer(GetSubject());
    if (player && player->player.id == city.identity.owner) Invalidate();
}

// Linux XP2 RVA 0x23ba590
void PlayerDistrictThreshold::OnCityDestroyed(const CityView& city) {
    const auto* player = ResolvePlayer(GetSubject());
    if (player && player->player.id == city.identity.owner) Invalidate();
}

// Linux XP2 RVA 0x23ba5e0
void PlayerDistrictThreshold::OnCityPopulationChanged(const CityView& city, Int) {
    const auto* player = ResolvePlayer(GetSubject());
    if (player && player->player.id == city.identity.owner) Invalidate();
}

// Linux XP2 RVA 0x23ba630
void PlayerDistrictThreshold::OnDistrictConstructed(Int owner) {
    const auto* player = ResolvePlayer(GetSubject());
    if (player && player->player.id == owner) Invalidate();
}

} // namespace c6::requirements
