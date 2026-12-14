#include "c6/stats.hpp"
#include "c6/starting_grants.hpp"
#include "c6/city_requirements.hpp"
#include "c6/modifier_arguments.hpp"
#include "c6/requirements/game_effects_requirements_player_district_threshold.hpp"
#include "c6/requirements/game_effects_requirements_player_type_matches.hpp"
#include "c6/player_requirements.hpp"

#include "c6/congress.hpp"
#include "c6/district_placement.hpp"
#include "c6/eras.hpp"
#include "c6/policies.hpp"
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFinishedResearch
// XP2 pending 0x237ec80
c6::requirements::PlayerFinishedResearch::~PlayerFinishedResearch() {
    /* XP2 assembly
    0x237ec80: push   r15
    0x237ec82: push   r14
    0x237ec84: push   rbx
    0x237ec85: mov    r15,rdi
    0x237ec88: mov    rax,QWORD PTR [rip+0x17903c9]        # 3b0f058 <vtable for GameEffects::Requirements::PlayerFinishedResearch+0xe2ec8>
    0x237ec8f: add    rax,0x10
    0x237ec93: mov    QWORD PTR [r15],rax
    0x237ec96: lea    r14,[r15+0x90]
    0x237ec9d: mov    rdi,r14
    0x237eca0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237eca5: lea    rbx,[r15+0xa0]
    0x237ecac: mov    rdi,rbx
    0x237ecaf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x237ecb4: mov    rdi,rbx
    0x237ecb7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237ecbc: mov    rdi,r14
    0x237ecbf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237ecc4: mov    rdi,r15
    0x237ecc7: pop    rbx
    0x237ecc8: pop    r14
    0x237ecca: pop    r15
    0x237eccc: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237ecd1: mov    rbx,rax
    0x237ecd4: lea    rdi,[r15+0xa0]
    0x237ecdb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237ece0: mov    rdi,r14
    0x237ece3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x237ece8: mov    rdi,r15
    0x237eceb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x237ecf0: mov    rdi,rbx
    0x237ecf3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x237ec80";
}
// XP2 pending 0x237ed00
c6::requirements::PlayerFinishedResearch::~PlayerFinishedResearch() {
    /* XP2 assembly
    0x237ed00: push   rbx
    0x237ed01: mov    rbx,rdi
    0x237ed04: call   1f5f5f0 <GameEffects::Requirements::PlayerFinishedResearch::~PlayerFinishedResearch()@plt>
    0x237ed09: mov    rdi,rbx
    0x237ed0c: pop    rbx
    0x237ed0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x237ed00";
}
// XP2 pending 0x237eaa0
const char * c6::requirements::PlayerFinishedResearch::GetTypeName() {
    /* XP2 assembly
    0x237eaa0: lea    rax,[rip+0xb1da08]        # 2e9c4af <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6d7f>
    0x237eaa7: ret
    */
    throw "TODO: reconstruct 0x237eaa0";
}
// XP2 pending 0x237eab0
void c6::requirements::PlayerFinishedResearch::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237eab0: ret
    */
    throw "TODO: reconstruct 0x237eab0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHandicapAtOrAbove
// XP2 pending 0x2435220
c6::requirements::PlayerHandicapAtOrAbove::~PlayerHandicapAtOrAbove() {
    /* XP2 assembly
    0x2435220: push   rbx
    0x2435221: mov    rbx,rdi
    0x2435224: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2435229: mov    rdi,rbx
    0x243522c: pop    rbx
    0x243522d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435220";
}
// XP2 pending 0x251e450
c6::requirements::PlayerHandicapAtOrAbove::PlayerHandicapAtOrAbove() {
    /* XP2 assembly
    0x251e450: push   rbx
    0x251e451: mov    rbx,rdi
    0x251e454: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x251e459: mov    rax,QWORD PTR [rip+0x1602b40]        # 3b20fa0 <vtable for GameEffects::Requirements::PlayerHandicapAtOrAbove+0xd48b8>
    0x251e460: add    rax,0x10
    0x251e464: mov    QWORD PTR [rbx],rax
    0x251e467: pop    rbx
    0x251e468: ret
    */
    throw "TODO: reconstruct 0x251e450";
}
// XP2 pending 0x237f450
const char * c6::requirements::PlayerHandicapAtOrAbove::GetTypeName() {
    /* XP2 assembly
    0x237f450: lea    rax,[rip+0xb1d0f6]        # 2e9c54d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6e1d>
    0x237f457: ret
    */
    throw "TODO: reconstruct 0x237f450";
}
// XP2 pending 0x237f460
void c6::requirements::PlayerHandicapAtOrAbove::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237f460: ret
    */
    throw "TODO: reconstruct 0x237f460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasAtLeastNumCities
// XP2 pending 0x23bc2e0
c6::requirements::PlayerHasAtLeastNumCities::~PlayerHasAtLeastNumCities() {
    /* XP2 assembly
    0x23bc2e0: push   r15
    0x23bc2e2: push   r14
    0x23bc2e4: push   r13
    0x23bc2e6: push   r12
    0x23bc2e8: push   rbx
    0x23bc2e9: mov    r13,rdi
    0x23bc2ec: mov    rax,QWORD PTR [rip+0x176364d]        # 3b1f940 <vtable for GameEffects::Requirements::PlayerHasAtLeastNumCities+0xec180>
    0x23bc2f3: add    rax,0x10
    0x23bc2f7: mov    QWORD PTR [r13+0x0],rax
    0x23bc2fb: lea    r14,[r13+0x88]
    0x23bc302: mov    rdi,r14
    0x23bc305: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bc30a: lea    r15,[r13+0x98]
    0x23bc311: mov    rdi,r15
    0x23bc314: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bc319: lea    r12,[r13+0xa8]
    0x23bc320: mov    rdi,r12
    0x23bc323: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bc328: lea    rbx,[r13+0xb8]
    0x23bc32f: mov    rdi,rbx
    0x23bc332: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bc337: mov    rdi,rbx
    0x23bc33a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc33f: mov    rdi,r12
    0x23bc342: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc347: mov    rdi,r15
    0x23bc34a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc34f: mov    rdi,r14
    0x23bc352: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc357: mov    rdi,r13
    0x23bc35a: pop    rbx
    0x23bc35b: pop    r12
    0x23bc35d: pop    r13
    0x23bc35f: pop    r14
    0x23bc361: pop    r15
    0x23bc363: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bc368: mov    rbx,rax
    0x23bc36b: lea    rdi,[r13+0xb8]
    0x23bc372: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc377: lea    rdi,[r13+0xa8]
    0x23bc37e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc383: lea    rdi,[r13+0x98]
    0x23bc38a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc38f: mov    rdi,r14
    0x23bc392: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc397: mov    rdi,r13
    0x23bc39a: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bc39f: mov    rdi,rbx
    0x23bc3a2: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bc2e0";
}
// XP2 pending 0x23bc3b0
c6::requirements::PlayerHasAtLeastNumCities::~PlayerHasAtLeastNumCities() {
    /* XP2 assembly
    0x23bc3b0: push   rbx
    0x23bc3b1: mov    rbx,rdi
    0x23bc3b4: call   1f07520 <GameEffects::Requirements::PlayerHasAtLeastNumCities::~PlayerHasAtLeastNumCities()@plt>
    0x23bc3b9: mov    rdi,rbx
    0x23bc3bc: pop    rbx
    0x23bc3bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bc3b0";
}
// XP2 pending 0x23bc000
const char * c6::requirements::PlayerHasAtLeastNumCities::GetTypeName() {
    /* XP2 assembly
    0x23bc000: lea    rax,[rip+0xae418f]        # 2ea0196 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaa66>
    0x23bc007: ret
    */
    throw "TODO: reconstruct 0x23bc000";
}
// XP2 pending 0x23bc010
void c6::requirements::PlayerHasAtLeastNumCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bc010: ret
    */
    throw "TODO: reconstruct 0x23bc010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasBuilding
// XP2 pending 0x23bc6c0
c6::requirements::PlayerHasBuilding::~PlayerHasBuilding() {
    /* XP2 assembly
    0x23bc6c0: push   r15
    0x23bc6c2: push   r14
    0x23bc6c4: push   rbx
    0x23bc6c5: mov    rbx,rdi
    0x23bc6c8: mov    rax,QWORD PTR [rip+0x17579b9]        # 3b14088 <vtable for GameEffects::Requirements::PlayerHasBuilding+0xe07f8>
    0x23bc6cf: add    rax,0x10
    0x23bc6d3: mov    QWORD PTR [rbx],rax
    0x23bc6d6: lea    r14,[rbx+0x88]
    0x23bc6dd: mov    rdi,r14
    0x23bc6e0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bc6e5: mov    rdi,r14
    0x23bc6e8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc6ed: mov    rdi,rbx
    0x23bc6f0: pop    rbx
    0x23bc6f1: pop    r14
    0x23bc6f3: pop    r15
    0x23bc6f5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bc6fa: mov    r15,rax
    0x23bc6fd: mov    rdi,r14
    0x23bc700: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bc705: mov    rdi,rbx
    0x23bc708: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bc70d: mov    rdi,r15
    0x23bc710: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bc6c0";
}
// XP2 pending 0x23bc720
c6::requirements::PlayerHasBuilding::~PlayerHasBuilding() {
    /* XP2 assembly
    0x23bc720: push   rbx
    0x23bc721: mov    rbx,rdi
    0x23bc724: call   1ed7820 <GameEffects::Requirements::PlayerHasBuilding::~PlayerHasBuilding()@plt>
    0x23bc729: mov    rdi,rbx
    0x23bc72c: pop    rbx
    0x23bc72d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bc720";
}
// XP2 pending 0x23bc590
const char * c6::requirements::PlayerHasBuilding::GetTypeName() {
    /* XP2 assembly
    0x23bc590: lea    rax,[rip+0xae3c2d]        # 2ea01c4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaa94>
    0x23bc597: ret
    */
    throw "TODO: reconstruct 0x23bc590";
}
// XP2 pending 0x23bc5a0
void c6::requirements::PlayerHasBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bc5a0: ret
    */
    throw "TODO: reconstruct 0x23bc5a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCivic
// XP2 pending 0x2380150
c6::requirements::PlayerHasCivic::~PlayerHasCivic() {
    /* XP2 assembly
    0x2380150: push   r15
    0x2380152: push   r14
    0x2380154: push   rbx
    0x2380155: mov    rbx,rdi
    0x2380158: mov    rax,QWORD PTR [rip+0x178dcf9]        # 3b0de58 <vtable for GameEffects::Requirements::PlayerHasCivic+0xe18b8>
    0x238015f: add    rax,0x10
    0x2380163: mov    QWORD PTR [rbx],rax
    0x2380166: lea    r14,[rbx+0x88]
    0x238016d: mov    rdi,r14
    0x2380170: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2380175: mov    rdi,r14
    0x2380178: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238017d: mov    rdi,rbx
    0x2380180: pop    rbx
    0x2380181: pop    r14
    0x2380183: pop    r15
    0x2380185: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238018a: mov    r15,rax
    0x238018d: mov    rdi,r14
    0x2380190: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2380195: mov    rdi,rbx
    0x2380198: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238019d: mov    rdi,r15
    0x23801a0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2380150";
}
// XP2 pending 0x23801b0
c6::requirements::PlayerHasCivic::~PlayerHasCivic() {
    /* XP2 assembly
    0x23801b0: push   rbx
    0x23801b1: mov    rbx,rdi
    0x23801b4: call   1f6f440 <GameEffects::Requirements::PlayerHasCivic::~PlayerHasCivic()@plt>
    0x23801b9: mov    rdi,rbx
    0x23801bc: pop    rbx
    0x23801bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23801b0";
}
// XP2 pending 0x237fc90
const char * c6::requirements::PlayerHasCivic::GetTypeName() {
    /* XP2 assembly
    0x237fc90: lea    rax,[rip+0xb1c93f]        # 2e9c5d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ea6>
    0x237fc97: ret
    */
    throw "TODO: reconstruct 0x237fc90";
}
// XP2 pending 0x237fca0
void c6::requirements::PlayerHasCivic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237fca0: ret
    */
    throw "TODO: reconstruct 0x237fca0";
}
// XP2 pending 0x237ff70
void c6::requirements::PlayerHasCivic::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x237ff70: push   r15
    0x237ff72: push   r14
    0x237ff74: push   r12
    0x237ff76: push   rbx
    0x237ff77: sub    rsp,0xd8
    0x237ff7e: mov    r14,rsi
    0x237ff81: mov    rbx,rdi
    0x237ff84: cmp    DWORD PTR [rbx+0x98],0xffffffff
    0x237ff8b: je     23800c8
    0x237ff91: cmp    DWORD PTR [rbx+0x9c],0xffffffff
    0x237ff98: je     23800c8
    0x237ff9e: mov    DWORD PTR [rsp+0x34],0x0
    0x237ffa6: mov    DWORD PTR [rsp+0x30],0x0
    0x237ffae: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x237ffb3: mov    esi,DWORD PTR [rbx+0x98]
    0x237ffb9: mov    rdi,rax
    0x237ffbc: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x237ffc1: mov    rdi,rax
    0x237ffc4: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x237ffc9: mov    r15,rax
    0x237ffcc: lea    r12,[rsp+0x90]
    0x237ffd4: mov    rdi,r12
    0x237ffd7: call   1e8e640 <std::MSVC2012::unordered_set<GameCore::CivicTypes, CivicTypesHash, std::__1::equal_to<GameCore::CivicTypes>, std::__1::allocator<GameCore::CivicTypes> >::unordered_set()@plt>
    0x237ffdc: mov    QWORD PTR [rsp+0x38],r12
    0x237ffe1: lea    rax,[rsp+0x34]
    0x237ffe6: mov    QWORD PTR [rsp+0x40],rax
    0x237ffeb: mov    QWORD PTR [rsp+0x48],r15
    0x237fff0: lea    rax,[rsp+0x30]
    0x237fff5: mov    QWORD PTR [rsp+0x50],rax
    0x237fffa: lea    rdi,[rsp+0x60]
    0x237ffff: mov    QWORD PTR [rsp+0x58],rdi
    0x2380004: mov    rax,QWORD PTR [rsp+0x58]
    0x2380009: mov    QWORD PTR [rsp+0x20],rax
    0x238000e: movups xmm0,XMMWORD PTR [rsp+0x38]
    0x2380013: movups xmm1,XMMWORD PTR [rsp+0x48]
    0x2380018: movups XMMWORD PTR [rsp+0x10],xmm1
    0x238001d: movups XMMWORD PTR [rsp],xmm0
    0x2380021: call   2380100 <std::__1::function<void (GameCore::CivicTypes)>::function<GameEffects::Requirements::PlayerHasCivic::PushTextArguments(Localization::String&) const::$_152, void>(GameEffects::Requirements::PlayerHasCivic::PushTextArguments(Localization::String&) const::$_152)>
    0x2380026: mov    esi,DWORD PTR [rbx+0x9c]
    0x238002c: lea    rdi,[rsp+0x60]
    0x2380031: call   1e0afd0 <std::__1::function<void (GameCore::CivicTypes)>::operator()(GameCore::CivicTypes) const@plt>
    0x2380036: mov    esi,DWORD PTR [rbx+0x9c]
    0x238003c: mov    rdi,r15
    0x238003f: call   1f46e40 <GameCore::Player::Culture::EstimateTurnsTo(GameCore::CivicTypes) const@plt>
    0x2380044: mov    rdi,r14
    0x2380047: mov    esi,eax
    0x2380049: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x238004e: mov    rdi,r14
    0x2380051: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2380056: lea    rdx,[rip+0xb1c596]        # 2e9c5f3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ec3>
    0x238005d: mov    rdi,r14
    0x2380060: mov    esi,eax
    0x2380062: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2380067: mov    esi,DWORD PTR [rsp+0x30]
    0x238006b: mov    rdi,r14
    0x238006e: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2380073: mov    rdi,r14
    0x2380076: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x238007b: lea    rdx,[rip+0xb1c580]        # 2e9c602 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ed2>
    0x2380082: mov    rdi,r14
    0x2380085: mov    esi,eax
    0x2380087: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x238008c: mov    esi,DWORD PTR [rsp+0x34]
    0x2380090: mov    rdi,r14
    0x2380093: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2380098: mov    rdi,r14
    0x238009b: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23800a0: lea    rdx,[rip+0xb1c568]        # 2e9c60f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6edf>
    0x23800a7: mov    rdi,r14
    0x23800aa: mov    esi,eax
    0x23800ac: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23800b1: lea    rdi,[rsp+0x60]
    0x23800b6: call   1eb9290 <std::__1::function<void (GameCore::CivicTypes)>::~function()@plt>
    0x23800bb: lea    rdi,[rsp+0x90]
    0x23800c3: call   1e5d220 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Uset_traits<GameCore::CivicTypes, std::MSVC2012::Detail::_Uhash_compare<GameCore::CivicTypes, CivicTypesHash, std::__1::equal_to<GameCore::CivicTypes> >, std::__1::allocator<GameCore::CivicTypes>, false> >::~_Hash()@plt>
    0x23800c8: add    rsp,0xd8
    0x23800cf: pop    rbx
    0x23800d0: pop    r12
    0x23800d2: pop    r14
    0x23800d4: pop    r15
    0x23800d6: ret
    0x23800d7: mov    rbx,rax
    0x23800da: jmp    23800e9
    0x23800dc: mov    rbx,rax
    0x23800df: lea    rdi,[rsp+0x60]
    0x23800e4: call   1eb9290 <std::__1::function<void (GameCore::CivicTypes)>::~function()@plt>
    0x23800e9: lea    rdi,[rsp+0x90]
    0x23800f1: call   1e5d220 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Uset_traits<GameCore::CivicTypes, std::MSVC2012::Detail::_Uhash_compare<GameCore::CivicTypes, CivicTypesHash, std::__1::equal_to<GameCore::CivicTypes> >, std::__1::allocator<GameCore::CivicTypes>, false> >::~_Hash()@plt>
    0x23800f6: mov    rdi,rbx
    0x23800f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x237ff70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCompletedProject
// XP2 pending 0x2381090
c6::requirements::PlayerHasCompletedProject::~PlayerHasCompletedProject() {
    /* XP2 assembly
    0x2381090: push   r15
    0x2381092: push   r14
    0x2381094: push   rbx
    0x2381095: mov    rbx,rdi
    0x2381098: mov    rax,QWORD PTR [rip+0x179f2a9]        # 3b20348 <vtable for GameEffects::Requirements::PlayerHasCompletedProject+0xf3c08>
    0x238109f: add    rax,0x10
    0x23810a3: mov    QWORD PTR [rbx],rax
    0x23810a6: lea    r14,[rbx+0x88]
    0x23810ad: mov    rdi,r14
    0x23810b0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23810b5: mov    rdi,r14
    0x23810b8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23810bd: mov    rdi,rbx
    0x23810c0: pop    rbx
    0x23810c1: pop    r14
    0x23810c3: pop    r15
    0x23810c5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23810ca: mov    r15,rax
    0x23810cd: mov    rdi,r14
    0x23810d0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23810d5: mov    rdi,rbx
    0x23810d8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23810dd: mov    rdi,r15
    0x23810e0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2381090";
}
// XP2 pending 0x23810f0
c6::requirements::PlayerHasCompletedProject::~PlayerHasCompletedProject() {
    /* XP2 assembly
    0x23810f0: push   rbx
    0x23810f1: mov    rbx,rdi
    0x23810f4: call   1e000c0 <GameEffects::Requirements::PlayerHasCompletedProject::~PlayerHasCompletedProject()@plt>
    0x23810f9: mov    rdi,rbx
    0x23810fc: pop    rbx
    0x23810fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23810f0";
}
// XP2 pending 0x2380ec0
const char * c6::requirements::PlayerHasCompletedProject::GetTypeName() {
    /* XP2 assembly
    0x2380ec0: lea    rax,[rip+0xb1b7e6]        # 2e9c6ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6f7d>
    0x2380ec7: ret
    */
    throw "TODO: reconstruct 0x2380ec0";
}
// XP2 pending 0x2380ed0
void c6::requirements::PlayerHasCompletedProject::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2380ed0: ret
    */
    throw "TODO: reconstruct 0x2380ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasDarkAge
// XP2 pending 0x23bcbc0
c6::requirements::PlayerHasDarkAge::~PlayerHasDarkAge() {
    /* XP2 assembly
    0x23bcbc0: push   r15
    0x23bcbc2: push   r14
    0x23bcbc4: push   rbx
    0x23bcbc5: mov    rbx,rdi
    0x23bcbc8: mov    rax,QWORD PTR [rip+0x1758ed1]        # 3b15aa0 <vtable for GameEffects::Requirements::PlayerHasDarkAge+0xe2070>
    0x23bcbcf: add    rax,0x10
    0x23bcbd3: mov    QWORD PTR [rbx],rax
    0x23bcbd6: lea    r14,[rbx+0x88]
    0x23bcbdd: mov    rdi,r14
    0x23bcbe0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bcbe5: mov    rdi,r14
    0x23bcbe8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bcbed: mov    rdi,rbx
    0x23bcbf0: pop    rbx
    0x23bcbf1: pop    r14
    0x23bcbf3: pop    r15
    0x23bcbf5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bcbfa: mov    r15,rax
    0x23bcbfd: mov    rdi,r14
    0x23bcc00: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bcc05: mov    rdi,rbx
    0x23bcc08: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bcc0d: mov    rdi,r15
    0x23bcc10: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bcbc0";
}
// XP2 pending 0x23bcc20
c6::requirements::PlayerHasDarkAge::~PlayerHasDarkAge() {
    /* XP2 assembly
    0x23bcc20: push   rbx
    0x23bcc21: mov    rbx,rdi
    0x23bcc24: call   1f2d8f0 <GameEffects::Requirements::PlayerHasDarkAge::~PlayerHasDarkAge()@plt>
    0x23bcc29: mov    rdi,rbx
    0x23bcc2c: pop    rbx
    0x23bcc2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bcc20";
}
// XP2 pending 0x23bcaf0
const char * c6::requirements::PlayerHasDarkAge::GetTypeName() {
    /* XP2 assembly
    0x23bcaf0: lea    rax,[rip+0xae3725]        # 2ea021c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaaec>
    0x23bcaf7: ret
    */
    throw "TODO: reconstruct 0x23bcaf0";
}
// XP2 pending 0x23bcb00
void c6::requirements::PlayerHasDarkAge::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bcb00: ret
    */
    throw "TODO: reconstruct 0x23bcb00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasDistrict
// XP2 pending 0x23bce80
c6::requirements::PlayerHasDistrict::~PlayerHasDistrict() {
    /* XP2 assembly
    0x23bce80: push   r15
    0x23bce82: push   r14
    0x23bce84: push   rbx
    0x23bce85: mov    rbx,rdi
    0x23bce88: mov    rax,QWORD PTR [rip+0x1760f21]        # 3b1ddb0 <vtable for GameEffects::Requirements::PlayerHasDistrict+0xea2b0>
    0x23bce8f: add    rax,0x10
    0x23bce93: mov    QWORD PTR [rbx],rax
    0x23bce96: lea    r14,[rbx+0x88]
    0x23bce9d: mov    rdi,r14
    0x23bcea0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bcea5: mov    rdi,r14
    0x23bcea8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bcead: mov    rdi,rbx
    0x23bceb0: pop    rbx
    0x23bceb1: pop    r14
    0x23bceb3: pop    r15
    0x23bceb5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bceba: mov    r15,rax
    0x23bcebd: mov    rdi,r14
    0x23bcec0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bcec5: mov    rdi,rbx
    0x23bcec8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bcecd: mov    rdi,r15
    0x23bced0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bce80";
}
// XP2 pending 0x23bcee0
c6::requirements::PlayerHasDistrict::~PlayerHasDistrict() {
    /* XP2 assembly
    0x23bcee0: push   rbx
    0x23bcee1: mov    rbx,rdi
    0x23bcee4: call   1f95650 <GameEffects::Requirements::PlayerHasDistrict::~PlayerHasDistrict()@plt>
    0x23bcee9: mov    rdi,rbx
    0x23bceec: pop    rbx
    0x23bceed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bcee0";
}
// XP2 pending 0x23bcd50
const char * c6::requirements::PlayerHasDistrict::GetTypeName() {
    /* XP2 assembly
    0x23bcd50: lea    rax,[rip+0xae34e5]        # 2ea023c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xab0c>
    0x23bcd57: ret
    */
    throw "TODO: reconstruct 0x23bcd50";
}
// XP2 pending 0x23bcd60
void c6::requirements::PlayerHasDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bcd60: ret
    */
    throw "TODO: reconstruct 0x23bcd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasGoldenAge
// XP2 pending 0x23bd610
c6::requirements::PlayerHasGoldenAge::~PlayerHasGoldenAge() {
    /* XP2 assembly
    0x23bd610: push   r15
    0x23bd612: push   r14
    0x23bd614: push   rbx
    0x23bd615: mov    rbx,rdi
    0x23bd618: mov    rax,QWORD PTR [rip+0x1756eb9]        # 3b144d8 <vtable for GameEffects::Requirements::PlayerHasGoldenAge+0xe0768>
    0x23bd61f: add    rax,0x10
    0x23bd623: mov    QWORD PTR [rbx],rax
    0x23bd626: lea    r14,[rbx+0x88]
    0x23bd62d: mov    rdi,r14
    0x23bd630: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23bd635: mov    rdi,r14
    0x23bd638: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd63d: mov    rdi,rbx
    0x23bd640: pop    rbx
    0x23bd641: pop    r14
    0x23bd643: pop    r15
    0x23bd645: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bd64a: mov    r15,rax
    0x23bd64d: mov    rdi,r14
    0x23bd650: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23bd655: mov    rdi,rbx
    0x23bd658: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23bd65d: mov    rdi,r15
    0x23bd660: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23bd610";
}
// XP2 pending 0x23bd670
c6::requirements::PlayerHasGoldenAge::~PlayerHasGoldenAge() {
    /* XP2 assembly
    0x23bd670: push   rbx
    0x23bd671: mov    rbx,rdi
    0x23bd674: call   1efa980 <GameEffects::Requirements::PlayerHasGoldenAge::~PlayerHasGoldenAge()@plt>
    0x23bd679: mov    rdi,rbx
    0x23bd67c: pop    rbx
    0x23bd67d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23bd670";
}
// XP2 pending 0x23bd540
const char * c6::requirements::PlayerHasGoldenAge::GetTypeName() {
    /* XP2 assembly
    0x23bd540: lea    rax,[rip+0xa56d89]        # 2e142d0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2820>
    0x23bd547: ret
    */
    throw "TODO: reconstruct 0x23bd540";
}
// XP2 pending 0x23bd550
void c6::requirements::PlayerHasGoldenAge::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bd550: ret
    */
    throw "TODO: reconstruct 0x23bd550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasSameGovernment
// XP2 pending 0x23851f0
c6::requirements::PlayerHasSameGovernment::~PlayerHasSameGovernment() {
    /* XP2 assembly
    0x23851f0: push   r15
    0x23851f2: push   r14
    0x23851f4: push   rbx
    0x23851f5: mov    rbx,rdi
    0x23851f8: mov    rax,QWORD PTR [rip+0x17863f9]        # 3b0b5f8 <vtable for GameEffects::Requirements::PlayerHasSameGovernment+0xde4f8>
    0x23851ff: add    rax,0x10
    0x2385203: mov    QWORD PTR [rbx],rax
    0x2385206: lea    r14,[rbx+0x88]
    0x238520d: mov    rdi,r14
    0x2385210: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2385215: mov    rdi,r14
    0x2385218: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238521d: mov    rdi,rbx
    0x2385220: pop    rbx
    0x2385221: pop    r14
    0x2385223: pop    r15
    0x2385225: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238522a: mov    r15,rax
    0x238522d: mov    rdi,r14
    0x2385230: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385235: mov    rdi,rbx
    0x2385238: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238523d: mov    rdi,r15
    0x2385240: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23851f0";
}
// XP2 pending 0x2385250
c6::requirements::PlayerHasSameGovernment::~PlayerHasSameGovernment() {
    /* XP2 assembly
    0x2385250: push   rbx
    0x2385251: mov    rbx,rdi
    0x2385254: call   1eb4a50 <GameEffects::Requirements::PlayerHasSameGovernment::~PlayerHasSameGovernment()@plt>
    0x2385259: mov    rdi,rbx
    0x238525c: pop    rbx
    0x238525d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2385250";
}
// XP2 pending 0x2385120
const char * c6::requirements::PlayerHasSameGovernment::GetTypeName() {
    /* XP2 assembly
    0x2385120: lea    rax,[rip+0xb17871]        # 2e9c998 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7268>
    0x2385127: ret
    */
    throw "TODO: reconstruct 0x2385120";
}
// XP2 pending 0x2385130
void c6::requirements::PlayerHasSameGovernment::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2385130: ret
    */
    throw "TODO: reconstruct 0x2385130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasTechnology
// XP2 pending 0x2385850
c6::requirements::PlayerHasTechnology::~PlayerHasTechnology() {
    /* XP2 assembly
    0x2385850: push   r15
    0x2385852: push   r14
    0x2385854: push   rbx
    0x2385855: mov    rbx,rdi
    0x2385858: mov    rax,QWORD PTR [rip+0x178e2e9]        # 3b13b48 <vtable for GameEffects::Requirements::PlayerHasTechnology+0xe6978>
    0x238585f: add    rax,0x10
    0x2385863: mov    QWORD PTR [rbx],rax
    0x2385866: lea    r14,[rbx+0x88]
    0x238586d: mov    rdi,r14
    0x2385870: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2385875: mov    rdi,r14
    0x2385878: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238587d: mov    rdi,rbx
    0x2385880: pop    rbx
    0x2385881: pop    r14
    0x2385883: pop    r15
    0x2385885: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238588a: mov    r15,rax
    0x238588d: mov    rdi,r14
    0x2385890: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2385895: mov    rdi,rbx
    0x2385898: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238589d: mov    rdi,r15
    0x23858a0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2385850";
}
// XP2 pending 0x23858b0
c6::requirements::PlayerHasTechnology::~PlayerHasTechnology() {
    /* XP2 assembly
    0x23858b0: push   rbx
    0x23858b1: mov    rbx,rdi
    0x23858b4: call   1f24590 <GameEffects::Requirements::PlayerHasTechnology::~PlayerHasTechnology()@plt>
    0x23858b9: mov    rdi,rbx
    0x23858bc: pop    rbx
    0x23858bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23858b0";
}
// XP2 pending 0x2385370
const char * c6::requirements::PlayerHasTechnology::GetTypeName() {
    /* XP2 assembly
    0x2385370: lea    rax,[rip+0xb17648]        # 2e9c9bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x728f>
    0x2385377: ret
    */
    throw "TODO: reconstruct 0x2385370";
}
// XP2 pending 0x2385380
void c6::requirements::PlayerHasTechnology::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2385380: ret
    */
    throw "TODO: reconstruct 0x2385380";
}
// XP2 pending 0x2385670
void c6::requirements::PlayerHasTechnology::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x2385670: push   r15
    0x2385672: push   r14
    0x2385674: push   r12
    0x2385676: push   rbx
    0x2385677: sub    rsp,0xd8
    0x238567e: mov    r14,rsi
    0x2385681: mov    rbx,rdi
    0x2385684: cmp    DWORD PTR [rbx+0x98],0xffffffff
    0x238568b: je     23857c8
    0x2385691: cmp    DWORD PTR [rbx+0x9c],0xffffffff
    0x2385698: je     23857c8
    0x238569e: mov    DWORD PTR [rsp+0x34],0x0
    0x23856a6: mov    DWORD PTR [rsp+0x30],0x0
    0x23856ae: call   1f1a120 <GameCore::Context::Globals::GetPlayerManager()@plt>
    0x23856b3: mov    esi,DWORD PTR [rbx+0x98]
    0x23856b9: mov    rdi,rax
    0x23856bc: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x23856c1: mov    rdi,rax
    0x23856c4: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x23856c9: mov    r15,rax
    0x23856cc: lea    r12,[rsp+0x90]
    0x23856d4: mov    rdi,r12
    0x23856d7: call   1e6cc70 <std::MSVC2012::unordered_set<GameCore::TechTypes, TechTypesHash, std::__1::equal_to<GameCore::TechTypes>, std::__1::allocator<GameCore::TechTypes> >::unordered_set()@plt>
    0x23856dc: mov    QWORD PTR [rsp+0x38],r12
    0x23856e1: lea    rax,[rsp+0x34]
    0x23856e6: mov    QWORD PTR [rsp+0x40],rax
    0x23856eb: mov    QWORD PTR [rsp+0x48],r15
    0x23856f0: lea    rax,[rsp+0x30]
    0x23856f5: mov    QWORD PTR [rsp+0x50],rax
    0x23856fa: lea    rdi,[rsp+0x60]
    0x23856ff: mov    QWORD PTR [rsp+0x58],rdi
    0x2385704: mov    rax,QWORD PTR [rsp+0x58]
    0x2385709: mov    QWORD PTR [rsp+0x20],rax
    0x238570e: movups xmm0,XMMWORD PTR [rsp+0x38]
    0x2385713: movups xmm1,XMMWORD PTR [rsp+0x48]
    0x2385718: movups XMMWORD PTR [rsp+0x10],xmm1
    0x238571d: movups XMMWORD PTR [rsp],xmm0
    0x2385721: call   2385800 <std::__1::function<void (GameCore::TechTypes)>::function<GameEffects::Requirements::PlayerHasTechnology::PushTextArguments(Localization::String&) const::$_207, void>(GameEffects::Requirements::PlayerHasTechnology::PushTextArguments(Localization::String&) const::$_207)>
    0x2385726: mov    esi,DWORD PTR [rbx+0x9c]
    0x238572c: lea    rdi,[rsp+0x60]
    0x2385731: call   1f285f0 <std::__1::function<void (GameCore::TechTypes)>::operator()(GameCore::TechTypes) const@plt>
    0x2385736: mov    esi,DWORD PTR [rbx+0x9c]
    0x238573c: mov    rdi,r15
    0x238573f: call   1ed2a70 <GameCore::Player::Techs::EstimateTurnsTo(GameCore::TechTypes) const@plt>
    0x2385744: mov    rdi,r14
    0x2385747: mov    esi,eax
    0x2385749: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x238574e: mov    rdi,r14
    0x2385751: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2385756: lea    rdx,[rip+0xb16e96]        # 2e9c5f3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ec3>
    0x238575d: mov    rdi,r14
    0x2385760: mov    esi,eax
    0x2385762: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2385767: mov    esi,DWORD PTR [rsp+0x30]
    0x238576b: mov    rdi,r14
    0x238576e: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2385773: mov    rdi,r14
    0x2385776: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x238577b: lea    rdx,[rip+0xb16e80]        # 2e9c602 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ed2>
    0x2385782: mov    rdi,r14
    0x2385785: mov    esi,eax
    0x2385787: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x238578c: mov    esi,DWORD PTR [rsp+0x34]
    0x2385790: mov    rdi,r14
    0x2385793: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x2385798: mov    rdi,r14
    0x238579b: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23857a0: lea    rdx,[rip+0xb16e68]        # 2e9c60f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6edf>
    0x23857a7: mov    rdi,r14
    0x23857aa: mov    esi,eax
    0x23857ac: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23857b1: lea    rdi,[rsp+0x60]
    0x23857b6: call   1f26680 <std::__1::function<void (GameCore::TechTypes)>::~function()@plt>
    0x23857bb: lea    rdi,[rsp+0x90]
    0x23857c3: call   1e4f870 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Uset_traits<GameCore::TechTypes, std::MSVC2012::Detail::_Uhash_compare<GameCore::TechTypes, TechTypesHash, std::__1::equal_to<GameCore::TechTypes> >, std::__1::allocator<GameCore::TechTypes>, false> >::~_Hash()@plt>
    0x23857c8: add    rsp,0xd8
    0x23857cf: pop    rbx
    0x23857d0: pop    r12
    0x23857d2: pop    r14
    0x23857d4: pop    r15
    0x23857d6: ret
    0x23857d7: mov    rbx,rax
    0x23857da: jmp    23857e9
    0x23857dc: mov    rbx,rax
    0x23857df: lea    rdi,[rsp+0x60]
    0x23857e4: call   1f26680 <std::__1::function<void (GameCore::TechTypes)>::~function()@plt>
    0x23857e9: lea    rdi,[rsp+0x90]
    0x23857f1: call   1e4f870 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Uset_traits<GameCore::TechTypes, std::MSVC2012::Detail::_Uhash_compare<GameCore::TechTypes, TechTypesHash, std::__1::equal_to<GameCore::TechTypes> >, std::__1::allocator<GameCore::TechTypes>, false> >::~_Hash()@plt>
    0x23857f6: mov    rdi,rbx
    0x23857f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2385670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsEmergencyTarget
// XP2 pending 0x2437150
c6::requirements::PlayerIsEmergencyTarget::~PlayerIsEmergencyTarget() {
    /* XP2 assembly
    0x2437150: push   rbx
    0x2437151: mov    rbx,rdi
    0x2437154: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437159: mov    rdi,rbx
    0x243715c: pop    rbx
    0x243715d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437150";
}
// XP2 pending 0x25c9e30
c6::requirements::PlayerIsEmergencyTarget::PlayerIsEmergencyTarget() {
    /* XP2 assembly
    0x25c9e30: push   rbx
    0x25c9e31: mov    rbx,rdi
    0x25c9e34: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25c9e39: mov    rax,QWORD PTR [rip+0x15515c0]        # 3b1b400 <vtable for GameEffects::Requirements::PlayerIsEmergencyTarget+0xc45a8>
    0x25c9e40: add    rax,0x10
    0x25c9e44: mov    QWORD PTR [rbx],rax
    0x25c9e47: pop    rbx
    0x25c9e48: ret
    */
    throw "TODO: reconstruct 0x25c9e30";
}
// XP2 pending 0x23bf640
void c6::requirements::PlayerIsEmergencyTarget::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23bf640: ret
    */
    throw "TODO: reconstruct 0x23bf640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsHuman
// XP2 pending 0x2386280
c6::requirements::PlayerIsHuman::~PlayerIsHuman() {
    /* XP2 assembly
    0x2386280: push   r15
    0x2386282: push   r14
    0x2386284: push   rbx
    0x2386285: mov    r15,rdi
    0x2386288: mov    rax,QWORD PTR [rip+0x1798ff9]        # 3b1f288 <vtable for GameEffects::Requirements::PlayerIsHuman+0xf1e48>
    0x238628f: add    rax,0x10
    0x2386293: mov    QWORD PTR [r15],rax
    0x2386296: lea    r14,[r15+0x88]
    0x238629d: mov    rdi,r14
    0x23862a0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23862a5: lea    rbx,[r15+0x98]
    0x23862ac: mov    rdi,rbx
    0x23862af: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23862b4: mov    rdi,rbx
    0x23862b7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23862bc: mov    rdi,r14
    0x23862bf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23862c4: mov    rdi,r15
    0x23862c7: pop    rbx
    0x23862c8: pop    r14
    0x23862ca: pop    r15
    0x23862cc: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23862d1: mov    rbx,rax
    0x23862d4: lea    rdi,[r15+0x98]
    0x23862db: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23862e0: mov    rdi,r14
    0x23862e3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23862e8: mov    rdi,r15
    0x23862eb: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23862f0: mov    rdi,rbx
    0x23862f3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2386280";
}
// XP2 pending 0x2386300
c6::requirements::PlayerIsHuman::~PlayerIsHuman() {
    /* XP2 assembly
    0x2386300: push   rbx
    0x2386301: mov    rbx,rdi
    0x2386304: call   1e7cf80 <GameEffects::Requirements::PlayerIsHuman::~PlayerIsHuman()@plt>
    0x2386309: mov    rdi,rbx
    0x238630c: pop    rbx
    0x238630d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2386300";
}
// XP2 pending 0x2386120
const char * c6::requirements::PlayerIsHuman::GetTypeName() {
    /* XP2 assembly
    0x2386120: lea    rax,[rip+0xb1690b]        # 2e9ca32 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7302>
    0x2386127: ret
    */
    throw "TODO: reconstruct 0x2386120";
}
// XP2 pending 0x2386130
void c6::requirements::PlayerIsHuman::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386130: ret
    */
    throw "TODO: reconstruct 0x2386130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsMinor
// XP2 pending 0x24352a0
c6::requirements::PlayerIsMinor::~PlayerIsMinor() {
    /* XP2 assembly
    0x24352a0: push   rbx
    0x24352a1: mov    rbx,rdi
    0x24352a4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24352a9: mov    rdi,rbx
    0x24352ac: pop    rbx
    0x24352ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24352a0";
}
// XP2 pending 0x252ed20
c6::requirements::PlayerIsMinor::PlayerIsMinor() {
    /* XP2 assembly
    0x252ed20: push   rbx
    0x252ed21: mov    rbx,rdi
    0x252ed24: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x252ed29: mov    rax,QWORD PTR [rip+0x15e1c18]        # 3b10948 <vtable for GameEffects::Requirements::PlayerIsMinor+0xc3b40>
    0x252ed30: add    rax,0x10
    0x252ed34: mov    QWORD PTR [rbx],rax
    0x252ed37: pop    rbx
    0x252ed38: ret
    */
    throw "TODO: reconstruct 0x252ed20";
}
// XP2 pending 0x2386490
void c6::requirements::PlayerIsMinor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386490: ret
    */
    throw "TODO: reconstruct 0x2386490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsTeamMember
// XP2 pending 0x24352e0
c6::requirements::PlayerIsTeamMember::~PlayerIsTeamMember() {
    /* XP2 assembly
    0x24352e0: push   rbx
    0x24352e1: mov    rbx,rdi
    0x24352e4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24352e9: mov    rdi,rbx
    0x24352ec: pop    rbx
    0x24352ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24352e0";
}
// XP2 pending 0x2531750
c6::requirements::PlayerIsTeamMember::PlayerIsTeamMember() {
    /* XP2 assembly
    0x2531750: push   rbx
    0x2531751: mov    rbx,rdi
    0x2531754: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2531759: mov    rax,QWORD PTR [rip+0x15d6b38]        # 3b08298 <vtable for GameEffects::Requirements::PlayerIsTeamMember+0xbb260>
    0x2531760: add    rax,0x10
    0x2531764: mov    QWORD PTR [rbx],rax
    0x2531767: pop    rbx
    0x2531768: ret
    */
    throw "TODO: reconstruct 0x2531750";
}
// XP2 pending 0x2386fc0
void c6::requirements::PlayerIsTeamMember::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2386fc0: ret
    */
    throw "TODO: reconstruct 0x2386fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerOwnsObject
// XP2 pending 0x2435340
c6::requirements::PlayerOwnsObject::~PlayerOwnsObject() {
    /* XP2 assembly
    0x2435340: push   rbx
    0x2435341: mov    rbx,rdi
    0x2435344: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435349: mov    rdi,rbx
    0x243534c: pop    rbx
    0x243534d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435340";
}
// XP2 pending 0x25357a0
c6::requirements::PlayerOwnsObject::PlayerOwnsObject() {
    /* XP2 assembly
    0x25357a0: push   rbx
    0x25357a1: mov    rbx,rdi
    0x25357a4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25357a9: mov    rax,QWORD PTR [rip+0x15df8d8]        # 3b15088 <vtable for GameEffects::Requirements::PlayerOwnsObject+0xc7d10>
    0x25357b0: add    rax,0x10
    0x25357b4: mov    QWORD PTR [rbx],rax
    0x25357b7: pop    rbx
    0x25357b8: ret
    */
    throw "TODO: reconstruct 0x25357a0";
}
// XP2 pending 0x23886c0
void c6::requirements::PlayerOwnsObject::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23886c0: ret
    */
    throw "TODO: reconstruct 0x23886c0";
}
#endif // XP2 scaffold
