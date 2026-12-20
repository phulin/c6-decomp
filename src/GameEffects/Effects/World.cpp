#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustAccumulatingBonus.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Effects/AdjustActiveBuildingProduction.hpp"
#include "GameEffects/Effects/AdjustBonusRate.hpp"
#include "GameEffects/Effects/AdjustValidFeaturesWonders.hpp"
#include "GameEffects/Effects/CityRemoveOtherReligions.hpp"
#include "GameEffects/Effects/AdjustAnyonePlunderFavor.hpp"
#include "GameEffects/Effects/AdjustAnyoneTradeToFavor.hpp"
#include "GameEffects/Effects/AdjustDisablePatronage.hpp"
#include "GameEffects/Effects/AdjustGovernorUseFavor.hpp"
#include "GameEffects/Effects/AdjustPlayerBanPolicy.hpp"
#include "GameEffects/Effects/AdjustPlayerNoOccupationPenalties.hpp"
#include "GameEffects/Effects/AdjustPlayerScienceVP.hpp"
#include "GameEffects/Effects/AddBelief.hpp"
#include "GameEffects/Effects/AdjustPlayerValidUnitBuild.hpp"
#include "GameEffects/Effects/AdjustPlayerBanUnitProductionYield.hpp"
#include "GameEffects/Effects/World.hpp"
#include "GameEffects/Effects/AssignPlayerProperty.hpp"
#include "GameEffects/Effects/AdjustCityProperty.hpp"
#include "GameEffects/Effects/AdjustPlayerProperty.hpp"
#include "GameEffects/Effects/CityGrantHero.hpp"
#include "GameEffects/Effects/PlayerDiscoverHero.hpp"
#include "GameEffects/Effects/GrantYieldPerResourceTypeInCity.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Effects/AdjustPlayerImprovedRouteLevel.hpp"
#include "GameEffects/Effects/AdjustPlayerImmediateTradingPost.hpp"
#include "GameEffects/Effects/AdjustPlayerGainTilesEnRoute.hpp"
#include "GameEffects/Effects/AdjustCultureBombConvertsCity.hpp"
#include "GameEffects/Effects/GrantCityOwnerInfluenceTokenWonder.hpp"

#include "GameCore/Game/Archaeology.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/Effects/AddUpgradeMilitaryFormationOnCityConquest.hpp"
#include "GameEffects/Effects/AdjustPlayerEraScore.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/ObjectInterfaces.hpp"
#include "GameCore/Game/Instance.hpp"

#include <stdexcept>

namespace Simulation::Modifiers {

PlayerEffectAdapter::PlayerEffectAdapter(WorldBindings& data) : data_(data) {}

bool PlayerEffectAdapter::Apply(const Object& object) { return PlayerEffect::Apply(object, 0); }

bool PlayerEffectAdapter::Remove(const Object& object) { return PlayerEffect::Remove(object, 0); }

bool PlayerEffectAdapter::Apply(GameEffects::PlayerReference player) { return player && Apply(*player); }

bool PlayerEffectAdapter::Remove(GameEffects::PlayerReference player) { return player && Remove(*player); }

Initialization::Initializer* GameSession(GameEffects::GameReference game) {
    if (!game) return nullptr;
    if (game->components && game->components->state) return &game->components->state->game;
    auto* context = GameCore::Context::Globals::GetContext();
    if (!context || context->GetStream().game.components != game->components) return nullptr;
    return &context->GetStream().game;
}

namespace {

GameEffects::GameReference GameFromObject(const GameEffects::ModifierObjectReference& object) {
    auto* interface = object ? object->QueryInterface<GameEffects::IGameInterface>() : nullptr;
    return interface ? interface->EditGame() : nullptr;
}

GameEffects::PlayerReference PlayerFromObject(const GameEffects::ModifierObjectReference& object) {
    auto* interface = object ? object->QueryInterface<GameEffects::IPlayerInterface>() : nullptr;
    return interface ? interface->EditPlayer() : nullptr;
}

} // namespace

GameCore::Player::Instance* WorldBindings::EditSubject(const GameCore::Player::Instance& subject) const {
    auto* player = terrain.world.build.game.grants.game.EditValidPlayer(subject.GetID());
    return player == &subject ? player : nullptr;
}

std::optional<EffectFactory> WorldBindings::Factory(std::uint32_t type, std::string_view name) {
    if (name == GameEffects::Effects::AdjustAccumulatingBonus::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustAccumulatingBonus>(*this); });
    if (name == GameEffects::Effects::AdjustActiveBuildingProduction::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustActiveBuildingProduction>(*this); });
    if (name == GameEffects::Effects::AdjustBonusRate::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustBonusRate>(*this); });
    if (name == GameEffects::Effects::AdjustValidFeaturesWonders::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustValidFeaturesWonders>(*this); });
    if (name == GameEffects::Effects::CityRemoveOtherReligions::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::CityRemoveOtherReligions>(*this); });
    if (name == GameEffects::Effects::AdjustAnyonePlunderFavor::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustAnyonePlunderFavor>(*this); });
    if (name == GameEffects::Effects::AdjustAnyoneTradeToFavor::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustAnyoneTradeToFavor>(*this); });
    if (name == GameEffects::Effects::AdjustDisablePatronage::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustDisablePatronage>(*this); });
    if (name == GameEffects::Effects::AdjustGovernorUseFavor::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustGovernorUseFavor>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerBanPolicy::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerBanPolicy>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerNoOccupationPenalties::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerNoOccupationPenalties>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerScienceVP::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerScienceVP>(*this); });
    if (name == GameEffects::Effects::AddBelief::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AddBelief>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerBanUnitProductionYield::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerValidUnitBuild::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerValidUnitBuild>(*this); });
    if (name == GameEffects::Effects::AssignPlayerProperty::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AssignPlayerProperty>(*this); });
    if (name == GameEffects::Effects::GrantYieldPerResourceTypeInCity::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::GrantYieldPerResourceTypeInCity>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerEraScore::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerEraScore>(*this); });
    if (name == GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerImprovedRouteLevel::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerImprovedRouteLevel>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerImmediateTradingPost::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerImmediateTradingPost>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerGainTilesEnRoute::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>(*this); });
    if (name == GameEffects::Effects::AdjustCultureBombConvertsCity::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustCultureBombConvertsCity>(*this); });
    if (name == GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder::GetTypeName())
        return MakeEffectFactory(type, [] { return std::make_shared<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>(); });
    if (name == GameEffects::Effects::AdjustCityProperty::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustCityProperty>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerProperty::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerProperty>(*this); });
    if (name == GameEffects::Effects::CityGrantHero::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::CityGrantHero>(*this); });
    if (name == GameEffects::Effects::PlayerDiscoverHero::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::PlayerDiscoverHero>(*this); });
    return {};
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x248d020
GameEffect::GameEffect() = default;

// Linux XP2 RVA 0x2369880
bool GameEffect::Apply(const ModifierObjectReference& object, int) {
    auto* game = Simulation::Modifiers::GameFromObject(object);
    return game && Apply(game);
}

// Linux XP2 RVA 0x23698c0
bool GameEffect::Remove(const ModifierObjectReference& object, int) {
    auto* game = Simulation::Modifiers::GameFromObject(object);
    return game && Remove(game);
}

// Linux XP2 RVA 0x2369900
bool GameEffect::Remove(GameReference) { return false; }

// Linux XP2 RVA 0x2371a60
const char* TriggerGameMechanic::GetTypeName() { return "EFFECT_TRIGGER_GAME_MECHANIC"; }

// Linux XP2 RVA 0x2371aa0
bool TriggerGameMechanic::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_MechanicName = args.GetStringValue("MechanicName", "").c_str();
    return true;
}

// Linux XP2 RVA 0x2371b50
bool TriggerGameMechanic::Apply(GameReference game) {
    const std::string_view name = m_MechanicName.c_str();
    auto* sites = game->components ? GameCore::Game::Archaeology::Edit(*game->components) : nullptr;
    if (!sites) return false;
    if (name == "GenerateLandAntiquities") sites->GenerateLandSites();
    else if (name == "GenerateSeaAntiquities") sites->GenerateNavalSites();
    else return false;
    return true;
}

// Linux XP2 RVA 0x2371bc0
bool TriggerGameMechanic::Remove(GameReference) {
    return false;
}

// Linux XP2 RVA 0x2371bd0
bool TriggerGameMechanic::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2468a90
PlayerEffect::PlayerEffect() = default;

// Linux XP2 RVA 0x2370dc0
bool PlayerEffect::Apply(const ModifierObjectReference& object, int) {
    auto* player = Simulation::Modifiers::PlayerFromObject(object);
    return player && Apply(player);
}

// Linux XP2 RVA 0x2370e00
bool PlayerEffect::Remove(const ModifierObjectReference& object, int) {
    auto* player = Simulation::Modifiers::PlayerFromObject(object);
    return player && Remove(player);
}

// Linux XP2 RVA 0x2370e40
bool PlayerEffect::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x2351da0
const char* AdjustPlayerUnitDistrictPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_DISTRICT_PERCENT"; }

// Linux XP2 RVA 0x2351dc0
bool AdjustPlayerUnitDistrictPercent::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2351e40
bool AdjustPlayerUnitDistrictPercent::Apply(PlayerReference player) {
    player->EditUnitModifiedDistrictPercent(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2351e60
bool AdjustPlayerUnitDistrictPercent::Remove(PlayerReference player) {
    player->EditUnitModifiedDistrictPercent(int(0u - unsigned(m_iAmount)));
    return true;
}

// Linux XP2 RVA 0x2370340
const char* PlayerAdjustYieldFromDelegations::GetTypeName() { return "EFFECT_PLAYER_ADJUST_YIELD_FROM_DELEGATIONS"; }

// Linux XP2 RVA 0x2370360
bool PlayerAdjustYieldFromDelegations::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2370420
bool PlayerAdjustYieldFromDelegations::Apply(PlayerReference player) {
    player->EditDiplomacy()->ChangeYieldPerDelegation(m_Amount, int(m_Yield));
    return true;
}

// Linux XP2 RVA 0x2370440
bool PlayerAdjustYieldFromDelegations::Remove(PlayerReference player) {
    player->EditDiplomacy()->ChangeYieldPerDelegation(-m_Amount, int(m_Yield));
    return true;
}

// Linux XP2 RVA 0x2370460
const char* PlayerAdjustYieldFromEmbassies::GetTypeName() { return "EFFECT_PLAYER_ADJUST_YIELD_FROM_EMBASSIES"; }

// Linux XP2 RVA 0x2370480
bool PlayerAdjustYieldFromEmbassies::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2370540
bool PlayerAdjustYieldFromEmbassies::Apply(PlayerReference player) {
    player->EditDiplomacy()->ChangeYieldPerEmbassy(m_Amount, int(m_Yield));
    return true;
}

// Linux XP2 RVA 0x2370560
bool PlayerAdjustYieldFromEmbassies::Remove(PlayerReference player) {
    player->EditDiplomacy()->ChangeYieldPerEmbassy(-m_Amount, int(m_Yield));
    return true;
}

// Linux XP2 RVA 0x2369810
const char* ExploreEntireMap::GetTypeName() { return "EFFECT_EXPLORE_ENTIRE_MAP"; }

// Linux XP2 RVA 0x2369830
bool ExploreEntireMap::Apply(PlayerReference player) {
    GameCore::Context::Globals::EditPlayerVisibility().RevealAllPlots(player->GetID());
    return false;
}

// Linux XP2 RVA 0x2369860
bool ExploreEntireMap::Remove(PlayerReference) {
    return false;
}

// Linux XP2 RVA 0x2369870
bool ExploreEntireMap::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23ccbd0
const char* AddSequesteredCarbon::GetTypeName() { return "EFFECT_ADD_PLAYER_SEQUESTERED_CARBON"; }

// Linux XP2 RVA 0x23ccbf0
bool AddSequesteredCarbon::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23ccc70
bool AddSequesteredCarbon::Apply(PlayerReference player) {
    auto* game = GameCore::Context::Globals::EditGame();
    auto* climate = game && game->components ? GameCore::Game::Climate::Manager::Edit(*game->components) : nullptr;
    auto* session = Simulation::Modifiers::GameSession(game);
    if (!climate || !session) return false;
    const auto id = player->GetID();
    climate->SequesterCarbon(id, m_iAmount, session->IsMajor(id));
    return true;
}

// Linux XP2 RVA 0x23cccb0
bool AddSequesteredCarbon::Remove(PlayerReference) {
    return false;
}

} // namespace GameEffects::Effects

namespace Simulation::Modifiers {

// Linux XP2 RVA 0x236fc00
PlotCoord GetAdjacentPlotAtDistance(PlotCoord origin, Id direction, Id distance,
                                    Id width, Id height, bool wrap_x, bool wrap_y) {
    const Id q = Hexspace::PlotXToX(origin) + Hexspace::Direction::X(direction) * distance;
    const Id y = origin.y + Hexspace::Direction::Y(direction) * distance;
    return {GameCore::Map::IInstance::CoordRange(Hexspace::XToPlotX(q, y), width, wrap_x), GameCore::Map::IInstance::CoordRange(y, height, wrap_y)};
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236f940
const char* MapRemoveCliffsInDirection::GetTypeName() { return "EFFECT_MAP_REMOVE_CLIFFS_IN_DIRECTION"; }

// Linux XP2 RVA 0x236f960
bool MapRemoveCliffsInDirection::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iRadius = GameCore::FixedPoint::AsInt(args.GetNumericValue("Radius", 0));
    m_uiDirectionMask = 0x3f;
    return true;
}

// Linux XP2 RVA 0x236f9f0
bool MapRemoveCliffsInDirection::Apply(const ModifierObjectReference& object, int) {
    auto* interface = object ? object->QueryInterface<IPlotInterface>() : nullptr;
    if (!interface) return true;
    const auto* origin = interface->GetPlot();
    if (!origin) return true;
    auto* current = GameCore::Context::Globals::EditMap();
    if (!current) return true;
    auto& builder = current->GetTerrainBuilder();
    const auto& rules = builder.world.build.yields;
    const auto& map = rules.map;
    const auto first_land = [&](Simulation::Modifiers::Id direction) -> const GameCore::Map::IInstance::Plot* {
        for (Simulation::Modifiers::Id distance = 1; distance <= m_iRadius; ++distance) {
            const auto coord = Simulation::Modifiers::GetAdjacentPlotAtDistance(origin->plot.GetLocation(), direction, distance,
                map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY());
            const auto* plot = map.GetPlot(coord);
            if (!plot || !rules.plots.at(plot->index).IsWater(rules.defs)) return plot;
        }
        return nullptr;
    };
    for (Simulation::Modifiers::Id direction = 0; direction < 6; ++direction) {
        if (!(m_uiDirectionMask & (1u << direction))) continue;
        const Simulation::Modifiers::Id back = Simulation::Hexspace::Direction::TurnAround(direction);
        const auto* bank = first_land(direction);
        if (!bank) continue;
        const auto it = builder.edges.find(bank->index);
        if (it == builder.edges.end() || !(it->second.cliff_crossings & (1 << back))) continue;
        if (first_land(back)) builder.SetCliffOnEdge(bank, back, false);
    }
    return true;
}

// Linux XP2 RVA 0x236fc90
bool MapRemoveCliffsInDirection::Remove(const ModifierObjectReference&, int) { return false; }

// Linux XP2 RVA 0x23ccbe0
void AddSequesteredCarbon::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2351db0
void AdjustPlayerUnitDistrictPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2369820
void ExploreEntireMap::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236f950
void MapRemoveCliffsInDirection::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2370350
void PlayerAdjustYieldFromDelegations::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2370470
void PlayerAdjustYieldFromEmbassies::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2371a70
void TriggerGameMechanic::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("MechanicName")
        .ArgumentType("text")
        .IsRequired();
}

} // namespace GameEffects::Effects
