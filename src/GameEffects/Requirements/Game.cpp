#include "GameCore/Definition/Feature.hpp"
#include "GameEffects/Requirements/AllianceSharesSecretSociety.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "Simulation/Requirements/Factory.hpp"
#include "GameEffects/Requirements/PlayerEraAtLeast.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Requirements/Game.hpp"

#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/ObjectInterfaces.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <bit>
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <cstring>

namespace Simulation::Requirements {

GameRequirement::GameRequirement(GameConditions& data) : PlayerRequirement(data.players), data_(data) {}

GameArguments GameConditions::Arguments(const Parameters& p) const {
    return arguments ? arguments(p) : GameArguments{};
}

std::optional<std::int32_t> GameConditions::Chronology(std::int32_t era) const {
    const auto& rows = eras.people.eras;
    if (era < 0 || std::size_t(era) >= rows.size()) return {};
    return rows[era].chronology;
}

namespace {
const Initialization::Initializer* GameFor(const Object& object) {
    auto* target = const_cast<GameEffects::IModifierObject*>(object.get());
    const auto* view = target ? target->QueryInterface<GameEffects::IGameInterface>() : nullptr;
    const auto* world = dynamic_cast<const Modifiers::Events::GameContext*>(view);
    return world ? world->GetInitializer() : nullptr;
}

const GameCore::Player::Instance* PlayerFor(const Object& object) {
    auto* target = const_cast<GameEffects::IModifierObject*>(object.get());
    const auto* view = target ? target->QueryInterface<GameEffects::IPlayerInterface>() : nullptr;
    return view ? view->GetPlayer() : nullptr;
}

const char* TraitName(const GameEffects::RequirementParameters& params) {
    // Keep the spelling in the definition retained by SimpleRequirement.
    const auto* arg = GameEffects::ArgumentProcessor(params).FindArgument("TraitType");
    return arg ? arg->value.c_str() : "";
}

bool HasTrait(const GameCore::Configuration::Player::Instance& slot, const char* name, bool stop_on_match) {
    using namespace GameCore::Definitions;
    if (!GameCore::Context::Globals::GetContext() || !GameCore::Context::Globals::GetDefinitions()) return false;
    const auto* civ = GetCivilizationDefinitions().Find(slot.GetCivilizationTypeID());
    const auto* leader = GetLeaderDefinitions().Find(slot.GetLeaderTypeID());
    const auto* trait = GetTraitDefinitions().Find(name);
    if (!trait) return false;
    const bool present = civ && civ->GetTraitCollection().Contains(trait);
    if (present && stop_on_match) return true;
    return (leader && leader->GetTraitCollection().Contains(trait)) || present;
}
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x25b2530
GameEraAtLeastExpansion::GameEraAtLeastExpansion(Simulation::Requirements::GameConditions& data)
    : Simulation::Requirements::GameRequirement(data) {}

// Linux XP2 RVA 0x25b2d40
GameEraAtMostExpansion::GameEraAtMostExpansion(Simulation::Requirements::GameConditions& data)
    : Simulation::Requirements::GameRequirement(data) {}

// Linux XP2 RVA 0x25b3550
GameEraIs::GameEraIs(Simulation::Requirements::GameConditions& data)
    : Simulation::Requirements::GameRequirement(data) {}

// Linux XP2 RVA 0x2506140
CivilizationLevel::CivilizationLevel() = default;

// Linux XP2 RVA 0x25210d0
PlayerHasCivilizationOrLeaderTrait::PlayerHasCivilizationOrLeaderTrait() = default;

// Linux XP2 RVA 0x25b3d50
GameHasCivilizationOrLeaderTrait::GameHasCivilizationOrLeaderTrait() = default;

// Linux XP2 RVA 0x25cb650
PlayerIsSameSex::PlayerIsSameSex() = default;

// Linux XP2 RVA 0x237a100
bool GameEraAtLeast::OnInitialize(const Simulation::Requirements::Parameters& p) {
    m_eraDefIndex = data_->Arguments(p).era;
    if (m_eraDefIndex == -1) return false;
    if (auto chronology = data_->Chronology(m_eraDefIndex)) m_minGameEraChronIndex = *chronology;
    if (m_OnPlayerChangeEraEventHandle) m_OnPlayerChangeEraEventHandle();
    m_OnPlayerChangeEraEventHandle = data_->eras.game.GetSignals().player_era_changed.Subscribe(
        // Linux XP2 RVA 0x23ffad0
        [this](auto player, auto previous, auto next) { OnPlayerChangeEra(player, previous, next); });
    return true;
}

// Linux XP2 RVA 0x237a050
bool GameEraAtLeast::IsEraReached() const {
    const auto* world = data_->players.game ? data_->players.game(GetSubject()) : nullptr;
    if (!world) return false;
    for (auto id : world->game.GetAliveMajors()) {
        const auto* player = world->game.GetPlayer(id);
        if (!player) continue;
        auto index = data_->Chronology(player->GetEra());
        if (index && *index >= m_minGameEraChronIndex) return true;
    }
    return false;
}

// Linux XP2 RVA 0x237a2c0
GameEffects::RequirementState GameEraAtLeast::Test() {
    return IsEraReached() ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237a2d0
void GameEraAtLeast::OnPlayerChangeEra(std::int32_t, std::int32_t, std::int32_t next) {
    const auto index = data_->Chronology(next);
    if (index && *index >= m_minGameEraChronIndex) Invalidate();
}

// Linux XP2 RVA 0x237a500
bool GameTurnAtLeast::OnInitialize(const Simulation::Requirements::Parameters& p) {
    GameEffects::ArgumentProcessor args(p.definition->GetArguments(), {});
    m_MinGameTurn = args.GetNumericValue("MinGameTurn", 0) >> 8;
    m_AdjustForGameSpeed = args.GetBooleanValue("AdjustForGameSpeed", false);
    if (m_AdjustForGameSpeed)
        m_MinGameTurn = data_->eras.rules.speed.AdjustForGameSpeed(m_MinGameTurn, 0xafc894aau);
    if (m_OnGameTurnIncrementedEventHandle) m_OnGameTurnIncrementedEventHandle();
    m_OnGameTurnIncrementedEventHandle = data_->eras.game.GetSignals().player_turn_start.Subscribe(
        // Linux XP2 RVA 0x23ffbb0
        [this](int) { OnGameTurnIncremented(); });
    return true;
}

// Linux XP2 RVA 0x237a4a0
bool GameTurnAtLeast::IsTurnAtLeast() const {
    const auto* world = data_->players.game ? data_->players.game(GetSubject()) : nullptr;
    if (!world) return false;
    const auto current = static_cast<std::uint32_t>(world->game.GetCurrentGameTurn());
    const auto start = static_cast<std::uint32_t>(world->game.GetGameStartTurn());
    return std::bit_cast<std::int32_t>(current - start) >= m_MinGameTurn;
}

// Linux XP2 RVA 0x237a700
GameEffects::RequirementState GameTurnAtLeast::Test() {
    return IsTurnAtLeast() ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237a710
void GameTurnAtLeast::OnGameTurnIncremented() {
    Invalidate();
}

// Linux XP2 RVA 0x23f2540
bool GameClimateLevelAtLeast::OnInitialize(const Simulation::Requirements::Parameters& p) {
    GameEffects::ArgumentProcessor args(p.definition->GetArguments(), {});
    // INT_MAX shifted into signed Q8 is -256. AsInt() then returns -1.
    m_iClimateLevel = args.GetNumericValue("Amount", -256) >> 8;
    if (!data_->climate_level) return false;
    if (m_OnGameTurnStarted) m_OnGameTurnStarted();
    m_OnGameTurnStarted = data_->eras.game.GetSignals().turn_started.Subscribe(
        // Linux XP2 RVA 0x241a440
        [this](unsigned) { OnTurnStarted(); });
    return true;
}

// Linux XP2 RVA 0x23f2700
GameEffects::RequirementState GameClimateLevelAtLeast::Test() {
    return data_->climate_level() >= m_iClimateLevel ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23f2730
void GameClimateLevelAtLeast::OnTurnStarted() {
    if (data_->climate_level() >= m_iClimateLevel) Invalidate();
}

// Linux XP2 RVA 0x2377b40
const char* CivilizationLevel::GetTypeName() { return "REQUIREMENT_CIVILIZATION_LEVEL"; }

// Linux XP2 RVA 0x2377b60
bool CivilizationLevel::OnInitialize(const RequirementParameters& p) {
    ArgumentProcessor args(p);
    m_OwnerCivLevelHash = std::bit_cast<int>(GameCore::Utilities::MakeHash(args.GetStringValue("OwnerCivLevel", "").c_str()));
    m_OpponentCivLevelHash = std::bit_cast<int>(GameCore::Utilities::MakeHash(args.GetStringValue("OpponentCivLevel", "").c_str()));
    return true;
}

// Linux XP2 RVA 0x2377c60
GameEffects::RequirementState CivilizationLevel::Test() {
    const auto* owner = Simulation::Requirements::PlayerFor(GetContext());
    const auto* opponent = Simulation::Requirements::PlayerFor(GetSubject());
    const auto* game = Simulation::Requirements::GameFor(GetContext());
    if (!owner || !opponent || !game) return RequirementState::NeverMet;
    if (m_OwnerCivLevelHash != -1 && owner->GetLevel(game->config) != unsigned(m_OwnerCivLevelHash))
        return RequirementState::NeverMet;
    if (m_OpponentCivLevelHash != -1 && opponent->GetLevel(game->config) != unsigned(m_OpponentCivLevelHash))
        return RequirementState::NeverMet;
    return RequirementState::AlwaysMet;
}

// Linux XP2 RVA 0x237ad20
const char* MapHasFeature::GetTypeName() { return "REQUIREMENT_MAP_HAS_FEATURE"; }

// Linux XP2 RVA 0x237ad40
bool MapHasFeature::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    const auto feature = int(args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    const auto* view = parameters.Subject ? parameters.Subject->QueryInterface<IGameInterface>() : nullptr;
    const auto* context = dynamic_cast<const Simulation::Modifiers::Events::GameContext*>(view);
    const auto* game = context ? context->GetInitializer() : nullptr;
    auto state = RequirementState::NeverMet;
    if (feature != -1 && game && game->GetMap()) {
        const auto count = int(game->GetMap()->grid.GetPlotCount());
        for (int i = 0; i < count; ++i) {
            const auto* map = game->GetMap();
            const auto* plot = map->grid.GetPlot(i);
            if (plot && Simulation::TeleportOperations::GetFeatureType(map->build.yields.plots.at(plot->index)) == feature) {
                state = RequirementState::AlwaysMet;
                break;
            }
        }
    }
    SetState(state);
    return true;
}

// Linux XP2 RVA 0x2380270
const char* PlayerHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x2380290
bool PlayerHasCivilizationOrLeaderTrait::OnInitialize(const RequirementParameters& p) {
    m_szTrait = Simulation::Requirements::TraitName(p);
    return true;
}

// Linux XP2 RVA 0x2380340
GameEffects::RequirementState PlayerHasCivilizationOrLeaderTrait::Test() {
    const auto* game = Simulation::Requirements::GameFor(GetContext());
    if (!game) return RequirementState::NotMet;
    const auto* subject = Simulation::Requirements::PlayerFor(GetSubject());
    // XP2 performs both lookups but discards their results.
    if (subject) Simulation::Requirements::HasTrait(game->GetConfiguration(subject->GetID()), m_szTrait, false);
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b4dd0
std::string_view GameEraAtLeastExpansion::GetTypeName() { return "REQUIREMENT_GAME_ERA_ATLEAST_EXPANSION"; }

// Linux XP2 RVA 0x23b4df0
bool GameEraAtLeastExpansion::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto era = data_.Arguments(p).era;
    if (era == -1) return false;
    if (const auto index = data_.Chronology(era)) target_ = *index;
    Disconnect();
    handles_[0] = data_.era_changed.Subscribe(
        // Linux XP2 RVA 0x2411220
        [this](Int previous, Int next) { OnGameEraChanged(previous, next); });
    return true;
}

// Linux XP2 RVA 0x23b4fb0
GameEffects::RequirementState GameEraAtLeastExpansion::Test() {
    const auto current = data_.Chronology(int(data_.eras.GetCurrentEra()));
    return current && *current >= target_ ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b5000
void GameEraAtLeastExpansion::OnGameEraChanged(Int, Int next) {
    const auto index = data_.Chronology(next);
    if (index && *index >= target_) Invalidate();
}

// Linux XP2 RVA 0x23b5050
std::string_view GameEraAtMostExpansion::GetTypeName() { return "REQUIREMENT_GAME_ERA_ATMOST_EXPANSION"; }

// Linux XP2 RVA 0x23b5070
bool GameEraAtMostExpansion::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto era = data_.Arguments(p).era;
    if (era == -1) return false;
    if (const auto index = data_.Chronology(era)) target_ = *index;
    Disconnect();
    handles_[0] = data_.era_changed.Subscribe(
        // Linux XP2 RVA 0x2411300
        [this](Int previous, Int next) { OnGameEraChanged(previous, next); });
    return true;
}

// Linux XP2 RVA 0x23b5230
GameEffects::RequirementState GameEraAtMostExpansion::Test() {
    const auto current = data_.Chronology(int(data_.eras.GetCurrentEra()));
    return current && *current <= target_ ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b5280
void GameEraAtMostExpansion::OnGameEraChanged(Int, Int next) {
    const auto index = data_.Chronology(next);
    if (index && *index <= target_) Invalidate();
}

// Linux XP2 RVA 0x23b52d0
std::string_view GameEraIs::GetTypeName() { return "REQUIREMENT_GAME_ERA_IS"; }

// Linux XP2 RVA 0x23b52f0
bool GameEraIs::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto era = data_.Arguments(p).era;
    if (era == -1) return false;
    if (const auto index = data_.Chronology(era)) target_ = *index;
    Disconnect();
    handles_[0] = data_.era_changed.Subscribe(
        // Linux XP2 RVA 0x24113e0
        [this](Int previous, Int next) { OnGameEraChanged(previous, next); });
    return true;
}

// Linux XP2 RVA 0x23b54b0
GameEffects::RequirementState GameEraIs::Test() {
    const auto current = data_.Chronology(int(data_.eras.GetCurrentEra()));
    return current && *current == target_ ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b5500
void GameEraIs::OnGameEraChanged(Int, Int next) {
    const auto index = data_.Chronology(next);
    if (index && *index == target_) Invalidate();
}

// Linux XP2 RVA 0x23b5550
const char* GameHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_GAME_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x23b5580
bool GameHasCivilizationOrLeaderTrait::OnInitialize(const RequirementParameters& p) {
    m_szTrait = Simulation::Requirements::TraitName(p);
    return true;
}

// Linux XP2 RVA 0x23b5630
GameEffects::RequirementState GameHasCivilizationOrLeaderTrait::Test() {
    const auto* game = Simulation::Requirements::GameFor(GetSubject());
    if (!game) return RequirementState::NotMet;
    for (const auto id : game->GetAliveMajors())
        if (Simulation::Requirements::HasTrait(game->GetConfiguration(id), m_szTrait, true))
            return RequirementState::Met;
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bfd00
const char* PlayerIsSameSex::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SAME_SEX"; }

// Linux XP2 RVA 0x23bfd20
bool PlayerIsSameSex::OnInitialize(const RequirementParameters&) {
    return true;
}

// Linux XP2 RVA 0x23bfd30
GameEffects::RequirementState PlayerIsSameSex::Test() {
    const auto* owner = Simulation::Requirements::PlayerFor(GetContext());
    const auto* opponent = Simulation::Requirements::PlayerFor(GetSubject());
    const auto* game = Simulation::Requirements::GameFor(GetContext());
    if (!owner || !opponent || !game || !GameCore::Context::Globals::GetContext() ||
        !GameCore::Context::Globals::GetDefinitions()) return RequirementState::NeverMet;
    const auto& leaders = GameCore::Definitions::GetLeaderDefinitions();
    const auto* first = leaders.Find(game->GetConfiguration(owner->GetID()).GetLeaderTypeID());
    const auto* second = leaders.Find(game->GetConfiguration(opponent->GetID()).GetLeaderTypeID());
    return first && second && std::strcmp(first->GetSex(), second->GetSex()) == 0
        ? RequirementState::AlwaysMet : RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

using GameRequirements = NativeRequirements<
    GameEffects::Requirements::AllianceSharesSecretSociety,
    GameEffects::Requirements::CivilizationLevel,
    GameEffects::Requirements::GameHasCivilizationOrLeaderTrait,
    GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait,
    GameEffects::Requirements::PlayerIsSameSex>;

void RegisterGameRequirements(GameEffects::RequirementLibrary& library) {
    GameRequirements::Register(library);
}

bool GameConditions::Register(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    using namespace GameEffects::Requirements;
    if (GameRequirements::Contains(type, name)) {
        RegisterGameRequirements(system.library);
        return true;
    }
    return RegisterLeaf<PlayerEraAtLeast, GameEraAtLeast, GameTurnAtLeast, GameClimateLevelAtLeast,
        GameEraAtLeastExpansion, GameEraAtMostExpansion, GameEraIs>(system, type, name, *this);
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237dfb0
bool PlayerEraAtLeast::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto era = data_.Arguments(p).era;
    m_EraChronologyIndex = era == -1 ? era : data_.Chronology(era).value_or(era);
    Disconnect();
    handles_[0] = data_.player_era_changed.Subscribe(
        // Linux XP2 RVA 0x2400890
        [this](Int player, Int old, Int next) { OnPlayerChangeEra(player, old, next); });
    return true;
}

// Linux XP2 RVA 0x237e170
GameEffects::RequirementState PlayerEraAtLeast::Test() {
    const auto* player = ResolvePlayer(GetContext());
    if (!player) return GameEffects::RequirementState::NotMet;
    const auto current = data_.Chronology(player->player.GetEra());
    return current && *current >= m_EraChronologyIndex ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x237e1e0
void PlayerEraAtLeast::OnPlayerChangeEra(Int id, Int, Int) {
    const auto* player = ResolvePlayer(GetContext());
    if (player && player->player.id == id) Invalidate();
}

// Linux XP2 RVA 0x2377b50
void CivilizationLevel::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b4de0
void GameEraAtLeastExpansion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b5060
void GameEraAtMostExpansion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b52e0
void GameEraIs::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23b5560
void GameHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23b5570
void GameHasCivilizationOrLeaderTrait::PushTextArguments(GameEffects::LocalizedString & str) const {
    /* XP2 assembly
    0x23b5570: ret
    */
    ::xp2::unimplemented(0x23b5570);
}

// Linux XP2 RVA 0x237ad30
void MapHasFeature::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2511de0
MapHasFeature::MapHasFeature() = default;

// Linux XP2 RVA 0x2380280
void PlayerHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23bfd10
void PlayerIsSameSex::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
