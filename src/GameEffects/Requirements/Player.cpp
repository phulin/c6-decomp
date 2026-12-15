#include "GameCore/Player/Stats.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Requirements/City.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameEffects/Requirements/Player.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/City/BuildQueue.hpp"

#include <unordered_set>

namespace Simulation::Requirements {

PlayerRequirement::PlayerRequirement(PlayerQueries queries) : queries_(std::move(queries)) {}

PlayerTargetRequirement::PlayerTargetRequirement(PlayerQueries queries, std::int32_t target)
    : PlayerRequirement(std::move(queries)), target_(target) {}

ConstantPlayerRequirement::ConstantPlayerRequirement(PlayerQueries queries) : queries_(std::move(queries)) {}

namespace {
using Int = std::int32_t;

Int Add(Int a, Int b) {
    return static_cast<Int>(static_cast<std::uint32_t>(a) + b);
}
}

// Linux XP2 RVA 0x2b31530
bool PlayerView::IsHuman(const GameCore::Configuration::Game::Instance& configuration) const {
    return configuration.GetPlayerConfiguration(player.id).IsHuman();
}

// Linux XP2 RVA 0x1fcc600
Int PlayerView::GetHandicap() const { return player.difficulty; }

PlayerRequirement::~PlayerRequirement() { Disconnect(); }

void PlayerRequirement::Disconnect() {
    for (auto& handle : handles_) {
        if (auto stop = std::exchange(handle, {})) stop();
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

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x251c610
PlayerFinishedResearch::PlayerFinishedResearch(
    Simulation::Requirements::PlayerQueries queries, std::int32_t differential_q8)
    : Simulation::Requirements::PlayerRequirement(std::move(queries)), differential_(differential_q8 >> 8) {}

// Linux XP2 RVA 0x251fcd0
PlayerHasCivic::PlayerHasCivic(Simulation::Requirements::PlayerQueries queries, std::int32_t target)
    : Simulation::Requirements::PlayerTargetRequirement(std::move(queries), target) {}

// Linux XP2 RVA 0x252a910
PlayerHasTechnology::PlayerHasTechnology(Simulation::Requirements::PlayerQueries queries, std::int32_t target)
    : Simulation::Requirements::PlayerTargetRequirement(std::move(queries), target) {}

// Linux XP2 RVA 0x2522d50
PlayerHasCompletedProject::PlayerHasCompletedProject(
    Simulation::Requirements::PlayerQueries queries, std::int32_t project, std::int32_t minimum_q8)
    : Simulation::Requirements::PlayerTargetRequirement(std::move(queries), project), minimum_q8_(minimum_q8) {}

// Linux XP2 RVA 0x252dd20
PlayerIsHuman::PlayerIsHuman(Simulation::Requirements::PlayerQueries queries)
    : Simulation::Requirements::PlayerRequirement(std::move(queries)) {}

// Linux XP2 RVA 0x2529ef0
PlayerHasSameGovernment::PlayerHasSameGovernment(Simulation::Requirements::PlayerQueries queries)
    : Simulation::Requirements::PlayerRequirement(std::move(queries)) {}

// Linux XP2 RVA 0x25c2fb0
PlayerHasDarkAge::PlayerHasDarkAge(Simulation::Requirements::PlayerQueries queries)
    : Simulation::Requirements::PlayerRequirement(std::move(queries)) {}

// Linux XP2 RVA 0x25c51f0
PlayerHasGoldenAge::PlayerHasGoldenAge(Simulation::Requirements::PlayerQueries queries)
    : Simulation::Requirements::PlayerRequirement(std::move(queries)) {}

// Linux XP2 RVA 0x25c1730
PlayerHasAtLeastNumCities::PlayerHasAtLeastNumCities(
    Simulation::Requirements::PlayerQueries queries, std::int32_t amount_q8)
    : Simulation::Requirements::PlayerRequirement(std::move(queries)), amount_(amount_q8 >> 8) {}

// Linux XP2 RVA 0x25c1f90
PlayerHasBuilding::PlayerHasBuilding(Simulation::Requirements::PlayerQueries queries, std::int32_t target)
    : Simulation::Requirements::PlayerTargetRequirement(std::move(queries), target) {}

// Linux XP2 RVA 0x25c39c0
PlayerHasDistrict::PlayerHasDistrict(Simulation::Requirements::PlayerQueries queries, std::int32_t target)
    : Simulation::Requirements::PlayerTargetRequirement(std::move(queries), target) {}

PlayerIsTeamMember::PlayerIsTeamMember(Simulation::Requirements::PlayerQueries queries, Lookup lookup)
    : Simulation::Requirements::ConstantPlayerRequirement(std::move(queries)), team_(std::move(lookup)) {}

PlayerIsEmergencyTarget::PlayerIsEmergencyTarget(Simulation::Requirements::PlayerQueries queries, Lookup lookup)
    : Simulation::Requirements::ConstantPlayerRequirement(std::move(queries)), emergency_(std::move(lookup)) {}

// Linux XP2 RVA 0x237eac0
bool PlayerFinishedResearch::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.technology.Subscribe(
        // Linux XP2 RVA 0x2400b30
        [this](const Simulation::Requirements::PlayerView* player, Simulation::Requirements::Int tech) {
            if (player) OnTechnologyResearched(*player, tech);
        });
    handles_[1] = queries_.signals.civic.Subscribe(
        // Linux XP2 RVA 0x2400c10
        [this](const Simulation::Requirements::PlayerView* player, Simulation::Requirements::Int civic) {
            if (player) OnCivicCulturevated(*player, civic);
        });
    return true;
}

// Linux XP2 RVA 0x237ed20
GameEffects::RequirementState PlayerFinishedResearch::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject || !context->techs || !subject->techs ||
        !context->culture || !subject->culture || !queries_.civics) return GameEffects::RequirementState::NotMet;
    const auto count = [&](const Simulation::Requirements::PlayerView& p) {
        const auto techs = p.techs->GetNumTechsResearched(false);
        return Simulation::Requirements::Add(techs, p.culture->GetNumCivicsCompleted(*queries_.civics, false));
    };
    const Simulation::Requirements::Int a = count(*context);
    const Simulation::Requirements::Int b = count(*subject);
    if (a <= 0 && b <= 0) return GameEffects::RequirementState::NotMet;
    if (differential_ > 0) return b >= Simulation::Requirements::Add(a, differential_) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
    const Simulation::Requirements::Int threshold = static_cast<Simulation::Requirements::Int>(static_cast<std::uint32_t>(b) - differential_);
    return a >= threshold ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237edf0
void PlayerFinishedResearch::OnTechnologyResearched(const Simulation::Requirements::PlayerView& player, Simulation::Requirements::Int) {
    if (Involves(player.player.id)) Invalidate();
}

// Linux XP2 RVA 0x237ee80
void PlayerFinishedResearch::OnCivicCulturevated(const Simulation::Requirements::PlayerView& player, Simulation::Requirements::Int) {
    if (Involves(player.player.id)) Invalidate();
}

// Linux XP2 RVA 0x237fcb0
bool PlayerHasCivic::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    auto id = queries_.interface_id(GetSubject());
    if (!id) return false;
    owner_ = *id;
    if (owner_ != -1 && target_ != -1) {
        handles_[0] = queries_.signals.civic.Subscribe(
            // Linux XP2 RVA 0x2401310
            [this](const Simulation::Requirements::PlayerView* p, Simulation::Requirements::Int civic) { if (p) OnCivicCompleted(*p, civic); });
    }
    return true;
}

// Linux XP2 RVA 0x237fe00
bool PlayerHasCivic::GetProgress(Simulation::Requirements::Int& current, Simulation::Requirements::Int& total) const {
    if (owner_ == -1 || target_ == -1) return false;
    total = current = 0;
    const auto* p = queries_.player(owner_);
    if (!p || !p->culture || !queries_.civics) return false;
    const auto& game = *queries_.civics;
    std::unordered_set<Simulation::Requirements::Int> seen;
    // Linux XP2 RVA 0x2401410
    const auto visit = [&](auto& self, Simulation::Requirements::Int id) -> void {
        seen.insert(id);
        total = Simulation::Requirements::Add(total, p->culture->GetCultureCost(game, id));
        current = Simulation::Requirements::Add(current, p->culture->GetCulturalProgress(game, id) >> 8);
        if (static_cast<std::size_t>(id) >= game.definitions.size() || !game.definitions[id].present) return;
        for (const auto* link : game.definitions[id].GetPrereqCivicCollection()) {
            const auto* target = link ? link->GetPrereqCivicReference() : nullptr;
            if (!target || !target->present) continue;
            const auto prereq = static_cast<Simulation::Requirements::Int>(target->GetCollectionIndex());
            if (!seen.contains(prereq)) self(self, prereq);
        }
    };
    visit(visit, target_);
    return true;
}

// Linux XP2 RVA 0x23801d0
GameEffects::RequirementState PlayerHasCivic::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    return p && p->culture && target_ != -1 && queries_.civics &&
           p->culture->HasCivic(*queries_.civics, target_) ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2380230
void PlayerHasCivic::OnCivicCompleted(const Simulation::Requirements::PlayerView& p, Simulation::Requirements::Int civic) {
    if (civic == target_ && owner_ == p.player.id) Invalidate();
}

// Linux XP2 RVA 0x2385390
bool PlayerHasTechnology::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    const auto* p = ResolvePlayer(GetSubject());
    if (!p) return false;
    owner_ = p->player.id;
    if (owner_ != -1 && target_ != -1) {
        handles_[0] = queries_.signals.technology.Subscribe(
            // Linux XP2 RVA 0x2403bf0
            [this](const Simulation::Requirements::PlayerView* player, Simulation::Requirements::Int tech) { if (player) OnTechnologyResearched(*player, tech); });
    }
    return true;
}

// Linux XP2 RVA 0x2385500
bool PlayerHasTechnology::GetProgress(Simulation::Requirements::Int& current, Simulation::Requirements::Int& total) const {
    if (owner_ == -1 || target_ == -1) return false;
    total = current = 0;
    const auto* p = queries_.player(owner_);
    if (!p || !p->techs || !queries_.technologies) return false;
    const auto& game = *queries_.technologies;
    std::unordered_set<Simulation::Requirements::Int> seen;
    // Linux XP2 RVA 0x2403cf0
    const auto visit = [&](auto& self, Simulation::Requirements::Int id) -> void {
        seen.insert(id);
        total = Simulation::Requirements::Add(total, p->techs->GetResearchCost(game, id));
        current = Simulation::Requirements::Add(current, p->techs->GetResearchProgress(game, id) >> 8);
        if (static_cast<std::size_t>(id) >= game.definitions.size() || !game.definitions[id].present) return;
        for (const auto* link : game.definitions[id].GetPrereqTechCollection()) {
            const auto* target = link ? link->GetPrereqTechReference() : nullptr;
            if (!target || !target->present) continue;
            const auto prereq = static_cast<Simulation::Requirements::Int>(target->GetCollectionIndex());
            if (!seen.contains(prereq)) self(self, prereq);
        }
    };
    visit(visit, target_);
    return true;
}

// Linux XP2 RVA 0x23858d0
GameEffects::RequirementState PlayerHasTechnology::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    return p && p->techs && target_ != -1 && queries_.technologies &&
           p->techs->HasTech(*queries_.technologies, target_) ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2385930
void PlayerHasTechnology::OnTechnologyResearched(const Simulation::Requirements::PlayerView& p, Simulation::Requirements::Int tech) {
    if (tech == target_ && owner_ == p.player.id) Invalidate();
}

// Linux XP2 RVA 0x2380ee0
bool PlayerHasCompletedProject::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    const auto* p = ResolvePlayer(GetSubject());
    if (!p) return false;
    owner_ = p->player.id;
    if (owner_ != -1 && target_ != -1) {
        handles_[0] = queries_.signals.project.Subscribe(
            // Linux XP2 RVA 0x2401ac0
            [this](const Simulation::WorkerCityID* city, Simulation::Requirements::Int project) {
                if (city) OnProjectAdvanced(city->owner, project);
            });
    }
    return true;
}

// Linux XP2 RVA 0x2381110
GameEffects::RequirementState PlayerHasCompletedProject::Test() {
    if (target_ == -1) return GameEffects::RequirementState::NeverMet;
    const auto* p = ResolvePlayer(GetSubject());
    return p && p->projects && p->projects->GetNumProjectsAdvanced(target_) >= (minimum_q8_ >> 8)
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2381190
void PlayerHasCompletedProject::OnProjectAdvanced(Simulation::Requirements::Int owner, Simulation::Requirements::Int project) {
    if (owner == owner_ && project == target_) Invalidate();
}

// Linux XP2 RVA 0x237f470
bool PlayerHandicapAtOrAbove::OnInitialize(const Simulation::Requirements::Parameters&) { return true; }

// Linux XP2 RVA 0x237f4e0
GameEffects::RequirementState PlayerHandicapAtOrAbove::Test() {
    const auto* p = ResolvePlayer(GetContext());
    return p && target_ != -1 && p->GetHandicap() >= target_ ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet;
}

// Linux XP2 RVA 0x2386140
bool PlayerIsHuman::IsEphemeral() const { return true; }

// Linux XP2 RVA 0x2386150
bool PlayerIsHuman::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.connected.Subscribe(
        // Linux XP2 RVA 0x2404260
        [this](Simulation::Requirements::Int id) { OnPlayerConnect(id); });
    handles_[1] = queries_.signals.disconnected.Subscribe(
        // Linux XP2 RVA 0x2404340
        [this](Simulation::Requirements::Int id) { OnPlayerDisconnect(id); });
    return true;
}

// Linux XP2 RVA 0x2386320
GameEffects::RequirementState PlayerIsHuman::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    return p && queries_.configuration && p->IsHuman(*queries_.configuration) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2386360
void PlayerIsHuman::OnPlayerConnect(Simulation::Requirements::Int id) {
    if (queries_.interface_id(GetSubject()) == id) Invalidate();
}

// Linux XP2 RVA 0x23863b0
void PlayerIsHuman::OnPlayerDisconnect(Simulation::Requirements::Int id) {
    if (queries_.interface_id(GetSubject()) == id) Invalidate();
}

// Linux XP2 RVA 0x2385140
bool PlayerHasSameGovernment::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.government.Subscribe(
        // Linux XP2 RVA 0x2403b10
        [this](const Simulation::Requirements::PlayerView* p, Simulation::Requirements::Int type) { if (p) OnGovernmentChanged(*p, type); });
    return true;
}

// Linux XP2 RVA 0x2385270
GameEffects::RequirementState PlayerHasSameGovernment::Test() {
    const auto* a = ResolvePlayer(GetContext());
    const auto* b = ResolvePlayer(GetSubject());
    return a && b && a->policies && b->policies &&
           a->policies->current == b->policies->current ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23852f0
void PlayerHasSameGovernment::OnGovernmentChanged(const Simulation::Requirements::PlayerView& player, Simulation::Requirements::Int) {
    const auto a = queries_.interface_id(GetContext());
    const auto b = queries_.interface_id(GetSubject());
    if (a && b && (*a == player.player.id || *b == player.player.id)) Invalidate();
}

// Linux XP2 RVA 0x23bcb10
bool PlayerHasDarkAge::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.dark.Subscribe(
        // Linux XP2 RVA 0x2413ec0
        [this](Simulation::Requirements::Int id, bool) { OnPlayerDarkAgeChanged(id, false); });
    return true;
}

// Linux XP2 RVA 0x23bcc40
GameEffects::RequirementState PlayerHasDarkAge::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    const auto* game = queries_.game ? queries_.game(GetContext()) : nullptr;
    return p && game && game->HasDarkAge(p->player.id) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bccc0
void PlayerHasDarkAge::OnPlayerDarkAgeChanged(Simulation::Requirements::Int player, bool) {
    if (Involves(player)) Invalidate();
}

// Linux XP2 RVA 0x23bd560
bool PlayerHasGoldenAge::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.golden.Subscribe(
        // Linux XP2 RVA 0x2414240
        [this](Simulation::Requirements::Int id, bool) { OnPlayerGoldenAgeChanged(id, false); });
    return true;
}

// Linux XP2 RVA 0x23bd690
GameEffects::RequirementState PlayerHasGoldenAge::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    const auto* game = queries_.game ? queries_.game(GetContext()) : nullptr;
    return p && game && game->HasGoldenAge(p->player.id) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bd710
void PlayerHasGoldenAge::OnPlayerGoldenAgeChanged(Simulation::Requirements::Int player, bool) {
    if (Involves(player)) Invalidate();
}

// Linux XP2 RVA 0x23bc020
bool PlayerHasAtLeastNumCities::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    auto& signals = queries_.signals;
    // Linux XP2 RVA 0x2413a50
    auto occupied = [this](Simulation::Requirements::Int owner, const Simulation::WorkerCityID* city) { OnCityOccupied(owner, city); };
    handles_[0] = signals.occupied.Subscribe(occupied);
    handles_[1] = signals.last_occupied.Subscribe(occupied);
    handles_[2] = signals.built.Subscribe(
        // Linux XP2 RVA 0x2413b30
        [this](const Simulation::WorkerCityID* city, bool) { OnCityBuilt(city); });
    handles_[3] = signals.destroyed.Subscribe(
        // Linux XP2 RVA 0x2413c10
        [this](const Simulation::WorkerCityID* city) { OnCityDestroyed(city); });
    return true;
}

// Linux XP2 RVA 0x23bc3d0
GameEffects::RequirementState PlayerHasAtLeastNumCities::Test() {
    const auto* context = ResolvePlayer(GetContext());
    return context && context->stats && context->stats->GetNumCities() >= amount_ ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bc420
void PlayerHasAtLeastNumCities::OnCityOccupied(Simulation::Requirements::Int previous, const Simulation::WorkerCityID* city) {
    const auto* context = ResolvePlayer(GetContext());
    const auto subject = queries_.interface_id(GetSubject());
    if (context && subject && city && (*subject == previous || *subject == city->owner) &&
        context->player.id == previous) Invalidate();
}

// Linux XP2 RVA 0x23bc4c0
void PlayerHasAtLeastNumCities::OnCityBuilt(const Simulation::WorkerCityID* city) {
    if (city && queries_.interface_id(GetContext()) == city->owner) Invalidate();
}

// Linux XP2 RVA 0x23bc520
void PlayerHasAtLeastNumCities::OnCityDestroyed(const Simulation::WorkerCityID* city) {
    if (city && queries_.interface_id(GetSubject()) == city->owner) Invalidate();
}

// Linux XP2 RVA 0x23bc5b0
bool PlayerHasBuilding::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.building.Subscribe(
        // Linux XP2 RVA 0x2413cf0
        [this](const Simulation::WorkerCityID* city, Simulation::Requirements::Int type, Simulation::Requirements::Int value, bool) {
            if (city && static_cast<std::uint8_t>(value)) OnBuildingCompleted(*city, type, false);
        });
    return true;
}

// Linux XP2 RVA 0x23bc740
GameEffects::RequirementState PlayerHasBuilding::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    return p && target_ != -1 && p->buildings && p->buildings->GetNumBuildings(target_) > 0
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bc7a0
void PlayerHasBuilding::OnBuildingCompleted(const Simulation::WorkerCityID& city, Simulation::Requirements::Int, bool) {
    const auto* p = ResolvePlayer(GetSubject());
    if (p && p->player.id == city.owner) Invalidate();
}

// Linux XP2 RVA 0x23bcd70
bool PlayerHasDistrict::OnInitialize(const Simulation::Requirements::Parameters&) {
    Disconnect();
    handles_[0] = queries_.signals.district.Subscribe(
        // Linux XP2 RVA 0x2413fa0
        [this](Simulation::Requirements::Int owner, bool) { OnDistrictCompleted(owner, false); });
    return true;
}

// Linux XP2 RVA 0x23bcf00
GameEffects::RequirementState PlayerHasDistrict::Test() {
    const auto* p = ResolvePlayer(GetSubject());
    return p && target_ != -1 && p->districts &&
           p->districts->GetNumDistrictsOfType(p->player.id, target_, false, false) > 0
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bcf70
void PlayerHasDistrict::OnDistrictCompleted(Simulation::Requirements::Int owner, bool) {
    const auto* p = ResolvePlayer(GetSubject());
    if (p && p->player.id == owner) Invalidate();
}

// Linux XP2 RVA 0x2386480
std::string_view PlayerIsMinor::GetTypeName() { return "REQUIREMENT_PLAYER_IS_MINOR"; }

// Linux XP2 RVA 0x23864a0
bool PlayerIsMinor::OnInitialize(const Simulation::Requirements::Parameters& p) {
    auto id = queries_.interface_id(p.subject);
    if (!id) id = queries_.interface_id(p.context);
    const auto* view = id ? queries_.player(*id) : nullptr;
    GameEffects::RequirementState result = GameEffects::RequirementState::NeverMet;
    if (view && queries_.configuration) {
        const auto& slot = queries_.configuration->GetPlayerConfiguration(view->player.id);
        if (!slot.IsMajor() && slot.level != Simulation::Initialization::barbarian) result = GameEffects::RequirementState::AlwaysMet;
    }
    SetState(result);
    return true;
}

// Linux XP2 RVA 0x2386fb0
std::string_view PlayerIsTeamMember::GetTypeName() { return "REQUIREMENT_PLAYER_IS_TEAM_MEMBER"; }

// Linux XP2 RVA 0x2386fd0
bool PlayerIsTeamMember::OnInitialize(const Simulation::Requirements::Parameters& p) {
    GameEffects::RequirementState result = GameEffects::RequirementState::NeverMet;
    if (p.context && p.subject && queries_.configuration) {
        const auto team = team_(p.context);
        const auto id = team ? queries_.interface_id(p.subject) : std::nullopt;
        const auto* view = id ? queries_.player(*id) : nullptr;
        if (view && queries_.configuration->GetPlayerConfiguration(view->player.id).GetTeam() == *team)
            result = GameEffects::RequirementState::AlwaysMet;
    }
    SetState(result);
    return true;
}

// Linux XP2 RVA 0x23886b0
std::string_view PlayerOwnsObject::GetTypeName() { return "REQUIREMENT_PLAYER_OWNS_OBJECT"; }

// Linux XP2 RVA 0x23886d0
bool PlayerOwnsObject::OnInitialize(const Simulation::Requirements::Parameters& p) {
    GameEffects::RequirementState result = GameEffects::RequirementState::NeverMet;
    if (p.context && p.subject) {
        const auto a = queries_.interface_id(p.context);
        const auto b = a ? queries_.interface_id(p.subject) : std::nullopt;
        if (a && b) {
            const auto* owner = queries_.player(*a);
            const auto* object = queries_.player(*b);
            if (owner && object && owner->player.id == object->player.id) result = GameEffects::RequirementState::AlwaysMet;
        }
    }
    SetState(result);
    return true;
}

// Linux XP2 RVA 0x23bf630
std::string_view PlayerIsEmergencyTarget::GetTypeName() { return "REQUIREMENT_PLAYER_IS_EMERGENCY_TARGET"; }

// Linux XP2 RVA 0x23bf650
bool PlayerIsEmergencyTarget::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto* emergency = emergency_(p.context);
    const auto subject = emergency ? queries_.interface_id(p.subject) : std::nullopt;
    SetState(subject && *subject == emergency->target ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x2389490
bool PlayerTypeMatches::OnInitialize(const Simulation::Requirements::Parameters& p) {
    GameEffects::ArgumentProcessor args(p.definition->GetArguments(), {});
    if (!queries_.configuration) return false;
    const auto& config = *queries_.configuration;
    auto hash = [&](std::string_view key, const auto& definitions) -> std::uint32_t {
        std::string name;
        if (!args.TryGetValue(key, name)) return 0;
        const auto value = GameCore::Utilities::MakeHash(name.c_str());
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
    SetState(matches ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23b9b20
bool PlayerDistrictThreshold::OnInitialize(const Simulation::Requirements::Parameters& p) {
    GameEffects::ArgumentProcessor args(p.definition->GetArguments(), {});
    m_iDistrictPercentThreshold = args.GetNumericValue("DistrictPercentThreshold", 0) >> 8;
    m_bAboveThreshold = args.GetBooleanValue("AboveThreshold", true);
    m_iMinNumberDistricts = args.GetNumericValue("MinDistrictsNeeded", 3 * 256) >> 8;
    Disconnect();
    auto weak = weak_from_this();
    handles_[0] = cities_.city_built.Subscribe(
        // Linux XP2 RVA 0x2412810
        [weak](const Simulation::Requirements::CityView* city, bool) {
            if (auto self = weak.lock()) static_cast<PlayerDistrictThreshold&>(*self).OnCityBuilt(*city);
        });
    handles_[1] = cities_.city_destroyed.Subscribe(
        // Linux XP2 RVA 0x24129b0
        [weak](const Simulation::Requirements::CityView* city) {
            if (auto self = weak.lock(); self && city)
                static_cast<PlayerDistrictThreshold&>(*self).OnCityDestroyed(*city);
        });
    handles_[2] = cities_.population.Subscribe(
        // Linux XP2 RVA 0x2412b50
        [weak](const Simulation::Requirements::CityView* city, Simulation::Requirements::Int change) {
            if (auto self = weak.lock(); self && city)
                static_cast<PlayerDistrictThreshold&>(*self).OnCityPopulationChanged(*city, change);
        });
    handles_[3] = queries_.signals.district.Subscribe(
        // Linux XP2 RVA 0x2412cf0
        [weak](Simulation::Requirements::Int owner, bool) {
            if (auto self = weak.lock()) static_cast<PlayerDistrictThreshold&>(*self).OnDistrictConstructed(owner);
        });
    return true;
}

// Linux XP2 RVA 0x23ba480
GameEffects::RequirementState PlayerDistrictThreshold::Test() {
    ResolvePlayer(GetContext());
    const auto* player = ResolvePlayer(GetSubject());
    if (!player || !player->stats || !player->districts) return GameEffects::RequirementState::NotMet;
    const auto completed = player->stats->GetNumDistrictsCompleted(true, true);
    const auto& world = *player->districts;
    const auto& owner = world.terrain.builder.game.players.at(player->player.id);
    const auto possible = std::max(1, GameCore::Player::Stats::GetNumDistrictsPossible(owner, world.population_per));
    if (possible < m_iMinNumberDistricts) return GameEffects::RequirementState::NotMet;
    const auto percent = static_cast<Simulation::Requirements::Int>(static_cast<std::uint32_t>(completed) * 100u) / possible;
    return (m_bAboveThreshold ? percent > m_iDistrictPercentThreshold
                              : percent < m_iDistrictPercentThreshold) ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23ba540
void PlayerDistrictThreshold::OnCityBuilt(const Simulation::Requirements::CityView& city) {
    const auto* player = ResolvePlayer(GetSubject());
    if (player && player->player.id == city.identity.owner) Invalidate();
}

// Linux XP2 RVA 0x23ba590
void PlayerDistrictThreshold::OnCityDestroyed(const Simulation::Requirements::CityView& city) {
    const auto* player = ResolvePlayer(GetSubject());
    if (player && player->player.id == city.identity.owner) Invalidate();
}

// Linux XP2 RVA 0x23ba5e0
void PlayerDistrictThreshold::OnCityPopulationChanged(const Simulation::Requirements::CityView& city, Simulation::Requirements::Int) {
    const auto* player = ResolvePlayer(GetSubject());
    if (player && player->player.id == city.identity.owner) Invalidate();
}

// Linux XP2 RVA 0x23ba630
void PlayerDistrictThreshold::OnDistrictConstructed(Simulation::Requirements::Int owner) {
    const auto* player = ResolvePlayer(GetSubject());
    if (player && player->player.id == owner) Invalidate();
}

// Linux XP2 RVA 0x237eaa0
const char* PlayerFinishedResearch::GetTypeName() { return "REQUIREMENT_PLAYER_FINISHED_RESEARCH"; }

// Linux XP2 RVA 0x237eab0
void PlayerFinishedResearch::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x237f450
const char* PlayerHandicapAtOrAbove::GetTypeName() { return "REQUIREMENT_PLAYER_HANDICAP_AT_OR_ABOVE"; }

// Linux XP2 RVA 0x237f460
void PlayerHandicapAtOrAbove::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x251e450
void PlayerHandicapAtOrAbove::Construct() {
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
    ::xp2::unimplemented(0x251e450);
}

// Linux XP2 RVA 0x23bc000
const char* PlayerHasAtLeastNumCities::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_AT_LEAST_NUMBER_CITIES"; }

// Linux XP2 RVA 0x23bc010
void PlayerHasAtLeastNumCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bc590
const char* PlayerHasBuilding::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_BUILDING"; }

// Linux XP2 RVA 0x23bc5a0
void PlayerHasBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x237fc90
const char* PlayerHasCivic::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CIVIC"; }

// Linux XP2 RVA 0x237fca0
void PlayerHasCivic::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x237ff70
void PlayerHasCivic::PushTextArguments(GameEffects::LocalizedString & str) const {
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
    ::xp2::unimplemented(0x237ff70);
}

// Linux XP2 RVA 0x2380ec0
const char* PlayerHasCompletedProject::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_COMPLETED_PROJECT"; }

// Linux XP2 RVA 0x2380ed0
void PlayerHasCompletedProject::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bcaf0
const char* PlayerHasDarkAge::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_DARK_AGE"; }

// Linux XP2 RVA 0x23bcb00
void PlayerHasDarkAge::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bcd50
const char* PlayerHasDistrict::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_DISTRICT"; }

// Linux XP2 RVA 0x23bcd60
void PlayerHasDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bd540
const char* PlayerHasGoldenAge::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GOLDEN_AGE"; }

// Linux XP2 RVA 0x23bd550
void PlayerHasGoldenAge::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2385120
const char* PlayerHasSameGovernment::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_SAME_GOVERNMENT"; }

// Linux XP2 RVA 0x2385130
void PlayerHasSameGovernment::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2385370
const char* PlayerHasTechnology::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_TECHNOLOGY"; }

// Linux XP2 RVA 0x2385380
void PlayerHasTechnology::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2385670
void PlayerHasTechnology::PushTextArguments(GameEffects::LocalizedString & str) const {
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
    ::xp2::unimplemented(0x2385670);
}

// Linux XP2 RVA 0x23bf640
void PlayerIsEmergencyTarget::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25c9e30
void PlayerIsEmergencyTarget::Construct() {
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
    ::xp2::unimplemented(0x25c9e30);
}

// Linux XP2 RVA 0x2386120
const char* PlayerIsHuman::GetTypeName() { return "REQUIREMENT_PLAYER_IS_HUMAN"; }

// Linux XP2 RVA 0x2386130
void PlayerIsHuman::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2386490
void PlayerIsMinor::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x252ed20
void PlayerIsMinor::Construct() {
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
    ::xp2::unimplemented(0x252ed20);
}

// Linux XP2 RVA 0x2386fc0
void PlayerIsTeamMember::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2531750
void PlayerIsTeamMember::Construct() {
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
    ::xp2::unimplemented(0x2531750);
}

// Linux XP2 RVA 0x23886c0
void PlayerOwnsObject::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25357a0
void PlayerOwnsObject::Construct() {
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
    ::xp2::unimplemented(0x25357a0);
}

} // namespace GameEffects::Requirements
