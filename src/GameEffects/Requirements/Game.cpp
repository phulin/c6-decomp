#include "GameEffects/Requirements/PlayerEraAtLeast.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Requirements/Game.hpp"

#include "GameCore/Game/Eras.hpp"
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

bool GameConditions::HasTrait(std::int32_t player, const std::string& trait, bool stop_on_match) const {
    const auto* row = plots.players.GetValidPlayer(player);
    if (!row) return false;
    const auto it = trait_indices.find(GameCore::Utilities::MakeHash(trait.c_str()));
    if (it == trait_indices.end()) return false;
    const auto contains = [&](const auto& entries) {
        return entries && std::ranges::find(*entries, it->second) != entries->end();
    };
    const bool civilization = contains(row->civilization_traits);
    if (civilization && stop_on_match) return true;
    return contains(row->leader_traits) || civilization;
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

// Linux XP2 RVA 0x237a100
bool GameEraAtLeast::OnInitialize(const Simulation::Requirements::Parameters& p) {
    m_eraDefIndex = data_->Arguments(p).era;
    if (m_eraDefIndex == -1) return false;
    if (auto chronology = data_->Chronology(m_eraDefIndex)) m_minGameEraChronIndex = *chronology;
    if (m_OnPlayerChangeEraEventHandle) m_OnPlayerChangeEraEventHandle();
    m_OnPlayerChangeEraEventHandle = data_->player_era_changed.Subscribe(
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
    m_OnGameTurnIncrementedEventHandle = data_->turn_incremented.Subscribe([this] { OnGameTurnIncremented(); });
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
    m_OnGameTurnStarted = data_->turn_started.Subscribe([this] { OnTurnStarted(); });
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
std::string_view CivilizationLevel::GetTypeName() { return "REQUIREMENT_CIVILIZATION_LEVEL"; }

// Linux XP2 RVA 0x2377b60
bool CivilizationLevel::OnInitialize(const Simulation::Requirements::Parameters& p) {
    const auto args = data_.Arguments(p);
    owner_ = GameCore::Utilities::MakeHash(args.owner_level.c_str());
    opponent_ = GameCore::Utilities::MakeHash(args.opponent_level.c_str());
    return true;
}

// Linux XP2 RVA 0x2377c60
GameEffects::RequirementState CivilizationLevel::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject || !queries_.configuration) return GameEffects::RequirementState::NeverMet;
    const auto& config = *queries_.configuration;
    if (owner_ != UINT32_MAX && context->player.GetLevel(config) != owner_) return GameEffects::RequirementState::NeverMet;
    if (opponent_ != UINT32_MAX && subject->player.GetLevel(config) != opponent_) return GameEffects::RequirementState::NeverMet;
    return GameEffects::RequirementState::AlwaysMet;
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
std::string_view PlayerHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x2380290
bool PlayerHasCivilizationOrLeaderTrait::OnInitialize(const Simulation::Requirements::Parameters& p) {
    trait_ = data_.Arguments(p).trait;
    return true;
}

// Linux XP2 RVA 0x2380340
GameEffects::RequirementState PlayerHasCivilizationOrLeaderTrait::Test() {
    if (!queries_.game || !queries_.game(GetContext())) return GameEffects::RequirementState::NotMet;
    const auto* subject = ResolvePlayer(GetSubject());
    // XP2 calls Contains on both rows and discards both return values.
    if (subject) data_.HasTrait(subject->player.GetID(), trait_, false);
    return GameEffects::RequirementState::NotMet;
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
    const auto current = data_.Chronology(data_.eras.GetCurrentEra());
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
    const auto current = data_.Chronology(data_.eras.GetCurrentEra());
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
    const auto current = data_.Chronology(data_.eras.GetCurrentEra());
    return current && *current == target_ ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b5500
void GameEraIs::OnGameEraChanged(Int, Int next) {
    const auto index = data_.Chronology(next);
    if (index && *index == target_) Invalidate();
}

// Linux XP2 RVA 0x23b5550
std::string_view GameHasCivilizationOrLeaderTrait::GetTypeName() { return "REQUIREMENT_GAME_HAS_CIVILIZATION_OR_LEADER_TRAIT"; }

// Linux XP2 RVA 0x23b5580
bool GameHasCivilizationOrLeaderTrait::OnInitialize(const Simulation::Requirements::Parameters& p) {
    trait_ = data_.Arguments(p).trait;
    return true;
}

// Linux XP2 RVA 0x23b5630
GameEffects::RequirementState GameHasCivilizationOrLeaderTrait::Test() {
    const auto* world = queries_.game ? queries_.game(GetSubject()) : nullptr;
    if (!world) return GameEffects::RequirementState::NotMet;
    for (const auto id : world->game.GetAliveMajors())
        if (data_.HasTrait(id, trait_, true)) return GameEffects::RequirementState::Met;
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bfd00
std::string_view PlayerIsSameSex::GetTypeName() { return "REQUIREMENT_PLAYER_IS_SAME_SEX"; }

// Linux XP2 RVA 0x23bfd20
bool PlayerIsSameSex::OnInitialize(const Simulation::Requirements::Parameters&) {
    return true;
}

// Linux XP2 RVA 0x23bfd30
GameEffects::RequirementState PlayerIsSameSex::Test() {
    const auto* context = ResolvePlayer(GetContext());
    const auto* subject = ResolvePlayer(GetSubject());
    if (!context || !subject || !queries_.configuration) return GameEffects::RequirementState::NeverMet;
    const auto find = [&](const Simulation::Requirements::PlayerView& player) {
        return data_.leader_sex.find(queries_.configuration->GetPlayerConfiguration(player.player.GetID()).leader);
    };
    const auto a = find(*context), b = find(*subject);
    if (a == data_.leader_sex.end() || b == data_.leader_sex.end()) return GameEffects::RequirementState::NeverMet;
    return std::strcmp(a->second.c_str(), b->second.c_str()) == 0 ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

bool GameConditions::Register(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    GameEffects::RequirementSystem::Factory factory;
    if (name == GameEffects::Requirements::CivilizationLevel::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::CivilizationLevel>(*this); };
    else if (name == GameEffects::Requirements::PlayerEraAtLeast::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlayerEraAtLeast>(*this); };
    else if (name == GameEffects::Requirements::GameEraAtLeast::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::GameEraAtLeast>(*this); };
    else if (name == GameEffects::Requirements::GameTurnAtLeast::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::GameTurnAtLeast>(*this); };
    else if (name == GameEffects::Requirements::GameClimateLevelAtLeast::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::GameClimateLevelAtLeast>(*this); };
    else if (name == GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait>(*this); };
    else if (name == GameEffects::Requirements::GameEraAtLeastExpansion::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::GameEraAtLeastExpansion>(*this); };
    else if (name == GameEffects::Requirements::GameEraAtMostExpansion::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::GameEraAtMostExpansion>(*this); };
    else if (name == GameEffects::Requirements::GameEraIs::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::GameEraIs>(*this); };
    else if (name == GameEffects::Requirements::GameHasCivilizationOrLeaderTrait::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::GameHasCivilizationOrLeaderTrait>(*this); };
    else if (name == GameEffects::Requirements::PlayerIsSameSex::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::PlayerIsSameSex>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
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

// XP2 pending 0x2506140
void CivilizationLevel::Construct() {
    /* XP2 assembly
    0x2506140: push   rbx
    0x2506141: mov    rbx,rdi
    0x2506144: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x2506149: mov    rax,QWORD PTR [rip+0x1613bc8]        # 3b19d18 <vtable for GameEffects::Requirements::CivilizationLevel+0xce9c0>
    0x2506150: add    rax,0x10
    0x2506154: mov    QWORD PTR [rbx],rax
    0x2506157: pop    rbx
    0x2506158: ret
    */
    ::xp2::unimplemented(0x2506140);
}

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

// XP2 pending 0x25b3d50
void GameHasCivilizationOrLeaderTrait::Construct() {
    /* XP2 assembly
    0x25b3d50: push   rbx
    0x25b3d51: mov    rbx,rdi
    0x25b3d54: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x25b3d59: mov    rax,QWORD PTR [rip+0x1560ec0]        # 3b14c20 <vtable for GameEffects::Requirements::GameHasCivilizationOrLeaderTrait+0xbe858>
    0x25b3d60: add    rax,0x10
    0x25b3d64: mov    QWORD PTR [rbx],rax
    0x25b3d67: pop    rbx
    0x25b3d68: ret
    */
    ::xp2::unimplemented(0x25b3d50);
}

// Linux XP2 RVA 0x237ad30
void MapHasFeature::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2511de0
MapHasFeature::MapHasFeature() = default;

// Linux XP2 RVA 0x2380280
void PlayerHasCivilizationOrLeaderTrait::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25210d0
void PlayerHasCivilizationOrLeaderTrait::Construct() {
    /* XP2 assembly
    0x25210d0: push   rbx
    0x25210d1: mov    rbx,rdi
    0x25210d4: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x25210d9: mov    rax,QWORD PTR [rip+0x15f8a58]        # 3b19b38 <vtable for GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait+0xcd300>
    0x25210e0: add    rax,0x10
    0x25210e4: mov    QWORD PTR [rbx],rax
    0x25210e7: pop    rbx
    0x25210e8: ret
    */
    ::xp2::unimplemented(0x25210d0);
}

// Linux XP2 RVA 0x23bfd10
void PlayerIsSameSex::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25cb650
void PlayerIsSameSex::Construct() {
    /* XP2 assembly
    0x25cb650: push   rbx
    0x25cb651: mov    rbx,rdi
    0x25cb654: call   1ec2360 <GameEffects::Requirements::SimpleRequirement::SimpleRequirement()@plt>
    0x25cb659: mov    rax,QWORD PTR [rip+0x1547760]        # 3b12dc0 <vtable for GameEffects::Requirements::PlayerIsSameSex+0xbbe48>
    0x25cb660: add    rax,0x10
    0x25cb664: mov    QWORD PTR [rbx],rax
    0x25cb667: pop    rbx
    0x25cb668: ret
    */
    ::xp2::unimplemented(0x25cb650);
}

} // namespace GameEffects::Requirements
