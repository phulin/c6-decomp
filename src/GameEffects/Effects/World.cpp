#include "GameEffects/Effects/AdjustAccumulatingBonus.hpp"
#include "GameEffects/Effects/AdjustActiveBuildingProduction.hpp"
#include "GameEffects/Effects/AdjustBonusRate.hpp"
#include "GameEffects/Effects/AdjustDistrictProperty.hpp"
#include "GameEffects/Effects/AdjustValidFeaturesWonders.hpp"
#include "GameEffects/Effects/CityRemoveOtherReligions.hpp"
#include "GameEffects/Effects/AdjustAnyonePlunderFavor.hpp"
#include "GameEffects/Effects/AdjustAnyoneTradeToFavor.hpp"
#include "GameEffects/Effects/AdjustDisablePatronage.hpp"
#include "GameEffects/Effects/AdjustGovernorUseFavor.hpp"
#include "GameEffects/Effects/AdjustPlayerBanPolicy.hpp"
#include "GameEffects/Effects/AdjustPlayerNoOccupationPenalties.hpp"
#include "GameEffects/Effects/AdjustPlayerScienceVP.hpp"
#include "GameEffects/Effects/TradeRouteCancel.hpp"
#include "GameEffects/Effects/AddBelief.hpp"
#include "GameEffects/Effects/AdjustGameRealismSetting.hpp"
#include "GameEffects/Effects/ActivateVolcanoes.hpp"
#include "GameEffects/Effects/AdjustPlayerValidUnitBuild.hpp"
#include "GameEffects/Effects/AdjustUnitEnableWallAttackWholeGame.hpp"
#include "GameEffects/Effects/AdjustPlayerBanUnitProductionYield.hpp"
#include "GameEffects/Effects/World.hpp"
#include "GameEffects/Effects/AssignPlayerProperty.hpp"
#include "GameEffects/Effects/AssignGameProperty.hpp"
#include "GameEffects/Effects/AdjustCityProperty.hpp"
#include "GameEffects/Effects/AdjustPlayerProperty.hpp"
#include "GameEffects/Effects/CityGrantHero.hpp"
#include "GameEffects/Effects/PlayerDiscoverHero.hpp"
#include "GameEffects/Effects/AdjustGameProperty.hpp"
#include "GameEffects/Effects/AdjustNeutralizeIndefinitely.hpp"
#include "GameEffects/Effects/GrantYieldPerResourceTypeInCity.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Effects/AdjustPlayerImprovedRouteLevel.hpp"
#include "GameEffects/Effects/AdjustPlayerImmediateTradingPost.hpp"
#include "GameEffects/Effects/AdjustPlayerGainTilesEnRoute.hpp"
#include "GameEffects/Effects/AdjustCultureBombConvertsCity.hpp"
#include "GameEffects/Effects/GrantCityOwnerInfluenceTokenWonder.hpp"

#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Unit/Commands/Production.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/Effects/AddUpgradeMilitaryFormationOnCityConquest.hpp"
#include "GameEffects/Effects/AdjustPlayerEraScore.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/ObjectInterfaces.hpp"

#include <stdexcept>

namespace Simulation::Modifiers {
namespace {

GameCore::Game::Archaeology* ArchaeologyFromObject(const Object& object) {
    auto* interface = object ? dynamic_cast<Events::GameInterface*>(object.get()) : nullptr;
    auto* game = interface ? interface->EditGame() : nullptr;
    return game && game->components ? Components::GameArchaeologyComponent::Edit(*game->components) : nullptr;
}

const GameCore::Player::Instance* PlayerFromObject(const Object& object) {
    auto* interface = object ? dynamic_cast<Events::PlayerInterface*>(object.get()) : nullptr;
    return interface ? interface->EditPlayer() : nullptr;
}

const GameCore::Map::IInstance::Plot* PlotFromObject(const Object& object) {
    const auto* interface = object ? dynamic_cast<const Events::PlotInterface*>(object.get()) : nullptr;
    return interface ? interface->GetPlot() : nullptr;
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
    if (name == GameEffects::Effects::AdjustDistrictProperty::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustDistrictProperty>(*this); });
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
    if (name == GameEffects::Effects::TradeRouteCancel::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::TradeRouteCancel>(*this); });
    if (name == GameEffects::Effects::AddBelief::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AddBelief>(*this); });
    if (name == GameEffects::Effects::ActivateVolcanoes::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::ActivateVolcanoes>(*this); });
    if (name == GameEffects::Effects::AdjustGameRealismSetting::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustGameRealismSetting>(*this); });
    if (name == GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGame>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerBanUnitProductionYield::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerBanUnitProductionYield>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerValidUnitBuild::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerValidUnitBuild>(*this); });
    if (name == GameEffects::Effects::AssignPlayerProperty::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AssignPlayerProperty>(*this); });
    if (name == GameEffects::Effects::AdjustGameProperty::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustGameProperty>(*this); });
    if (name == GameEffects::Effects::AssignGameProperty::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AssignGameProperty>(*this); });
    if (name == GameEffects::Effects::AdjustNeutralizeIndefinitely::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustNeutralizeIndefinitely>(*this); });
    if (name == GameEffects::Effects::GrantYieldPerResourceTypeInCity::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::GrantYieldPerResourceTypeInCity>(*this); });
    if (name == GameEffects::Effects::TriggerGameMechanic::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::TriggerGameMechanic>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerUnitDistrictPercent::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerUnitDistrictPercent>(*this); });
    if (name == GameEffects::Effects::PlayerAdjustYieldFromDelegations::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::PlayerAdjustYieldFromDelegations>(*this); });
    if (name == GameEffects::Effects::PlayerAdjustYieldFromEmbassies::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::PlayerAdjustYieldFromEmbassies>(*this); });
    if (name == GameEffects::Effects::AdjustPlayerEraScore::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustPlayerEraScore>(*this); });
    if (name == GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AddUpgradeMilitaryFormationOnCityConquest>(*this); });
    if (name == GameEffects::Effects::ExploreEntireMap::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::ExploreEntireMap>(*this); });
    if (name == GameEffects::Effects::AddSequesteredCarbon::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AddSequesteredCarbon>(*this); });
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
    if (name == GameEffects::Effects::MapRemoveCliffsInDirection::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::MapRemoveCliffsInDirection>(*this); });
    return {};
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369880
bool GameEffect::Apply(const Simulation::Modifiers::Object& object) {
    auto* game = Simulation::Modifiers::ArchaeologyFromObject(object);
    return game && Apply(*game);
}

// Linux XP2 RVA 0x23698c0
bool GameEffect::Remove(const Simulation::Modifiers::Object& object) {
    auto* game = Simulation::Modifiers::ArchaeologyFromObject(object);
    return game && Remove(*game);
}

// Linux XP2 RVA 0x2369900
bool GameEffect::Remove(Game&) { return false; }

// Linux XP2 RVA 0x2371a60
std::string_view TriggerGameMechanic::GetTypeName() { return "EFFECT_TRIGGER_GAME_MECHANIC"; }

// Linux XP2 RVA 0x2371aa0
bool TriggerGameMechanic::Initialize(const Simulation::Modifiers::Definition& def) {
    name_ = GameEffects::ArgumentProcessor(def, context).GetStringValue("MechanicName", "").c_str();
    return true;
}

// Linux XP2 RVA 0x2371b50
bool TriggerGameMechanic::Apply(Game& game) {
    if (name_ == "GenerateLandAntiquities") game.GenerateLandSites();
    else if (name_ == "GenerateSeaAntiquities") game.GenerateNavalSites();
    else return false;
    return true;
}

// Linux XP2 RVA 0x2371bc0
bool TriggerGameMechanic::Remove(Game&) { return false; }

// Linux XP2 RVA 0x2371bd0
bool TriggerGameMechanic::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2370dc0
bool PlayerEffect::Apply(const Simulation::Modifiers::Object& object) {
    const auto* player = Simulation::Modifiers::PlayerFromObject(object);
    return player && Apply(*player);
}

// Linux XP2 RVA 0x2370e00
bool PlayerEffect::Remove(const Simulation::Modifiers::Object& object) {
    const auto* player = Simulation::Modifiers::PlayerFromObject(object);
    return player && Remove(*player);
}

// Linux XP2 RVA 0x2370e40
bool PlayerEffect::Remove(const Player&) { return false; }

// Linux XP2 RVA 0x2351da0
std::string_view AdjustPlayerUnitDistrictPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_DISTRICT_PERCENT"; }

// Linux XP2 RVA 0x2351dc0
bool AdjustPlayerUnitDistrictPercent::Initialize(const Simulation::Modifiers::Definition& def) {
    GameEffects::ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2351e40
bool AdjustPlayerUnitDistrictPercent::Apply(const Player& player) {
    if (!data_.production) throw std::logic_error("unbound production commands");
    data_.production->players[player.GetID()].EditUnitModifiedDistrictPercent(amount_);
    return true;
}

// Linux XP2 RVA 0x2351e60
bool AdjustPlayerUnitDistrictPercent::Remove(const Player& player) {
    if (!data_.production) throw std::logic_error("unbound production commands");
    data_.production->players[player.GetID()].EditUnitModifiedDistrictPercent(-amount_);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::Modifiers {

namespace {
GameCore::Player::Diplomacy& diplomacy_for(WorldBindings& bindings, const GameCore::Player::Instance& player) {
    auto& game = bindings.terrain.world.build.game.grants.game;
    auto* diplomacy = game.players.at(player.GetID()).EditDiplomacy();
    if (!diplomacy) throw std::logic_error("unbound diplomacy");
    return *diplomacy;
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370340
std::string_view PlayerAdjustYieldFromDelegations::GetTypeName() { return "EFFECT_PLAYER_ADJUST_YIELD_FROM_DELEGATIONS"; }

// Linux XP2 RVA 0x2370360
bool PlayerAdjustYieldFromDelegations::Initialize(const Simulation::Modifiers::Definition& def) {
    GameEffects::ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    yield_ = args.GetYieldIndex("YieldType", data_.yield_types, -1);
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2370420
bool PlayerAdjustYieldFromDelegations::Apply(const Player& player) {
    Simulation::Modifiers::diplomacy_for(data_, player).ChangeYieldPerDelegation(amount_, yield_);
    return true;
}

// Linux XP2 RVA 0x2370440
bool PlayerAdjustYieldFromDelegations::Remove(const Player& player) {
    Simulation::Modifiers::diplomacy_for(data_, player).ChangeYieldPerDelegation(-amount_, yield_);
    return true;
}

// Linux XP2 RVA 0x2370460
std::string_view PlayerAdjustYieldFromEmbassies::GetTypeName() { return "EFFECT_PLAYER_ADJUST_YIELD_FROM_EMBASSIES"; }

// Linux XP2 RVA 0x2370480
bool PlayerAdjustYieldFromEmbassies::Initialize(const Simulation::Modifiers::Definition& def) {
    GameEffects::ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    yield_ = args.GetYieldIndex("YieldType", data_.yield_types, -1);
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2370540
bool PlayerAdjustYieldFromEmbassies::Apply(const Player& player) {
    Simulation::Modifiers::diplomacy_for(data_, player).ChangeYieldPerEmbassy(amount_, yield_);
    return true;
}

// Linux XP2 RVA 0x2370560
bool PlayerAdjustYieldFromEmbassies::Remove(const Player& player) {
    Simulation::Modifiers::diplomacy_for(data_, player).ChangeYieldPerEmbassy(-amount_, yield_);
    return true;
}

// Linux XP2 RVA 0x2369810
std::string_view ExploreEntireMap::GetTypeName() { return "EFFECT_EXPLORE_ENTIRE_MAP"; }

// Linux XP2 RVA 0x2369830
bool ExploreEntireMap::Apply(const Player& player) {
    data_.terrain.world.visibility.RevealAllPlots(player.GetID());
    return false;
}

// Linux XP2 RVA 0x2369860
bool ExploreEntireMap::Remove(const Player&) { return false; }

// Linux XP2 RVA 0x2369870
bool ExploreEntireMap::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23ccbd0
std::string_view AddSequesteredCarbon::GetTypeName() { return "EFFECT_ADD_PLAYER_SEQUESTERED_CARBON"; }

// Linux XP2 RVA 0x23ccbf0
bool AddSequesteredCarbon::Initialize(const Simulation::Modifiers::Definition& def) {
    GameEffects::ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23ccc70
bool AddSequesteredCarbon::Apply(const Player& player) {
    const Simulation::Modifiers::Id id = player.GetID();
    data_.climate.SequesterCarbon(id, amount_, data_.terrain.world.build.game.grants.game.IsMajor(id));
    return true;
}

// Linux XP2 RVA 0x23cccb0
bool AddSequesteredCarbon::Remove(const Player&) { return false; }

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
std::string_view MapRemoveCliffsInDirection::GetTypeName() { return "EFFECT_MAP_REMOVE_CLIFFS_IN_DIRECTION"; }

// Linux XP2 RVA 0x236f960
bool MapRemoveCliffsInDirection::Initialize(const Simulation::Modifiers::Definition& def) {
    GameEffects::ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    radius_ = args.GetNumericValue("Radius", 0) >> 8;
    directions_ = 0x3f;
    return true;
}

// Linux XP2 RVA 0x236f9f0
bool MapRemoveCliffsInDirection::Apply(const Simulation::Modifiers::Object& object) {
    const auto* origin = Simulation::Modifiers::PlotFromObject(object);
    if (!origin) return true;
    auto& builder = data_.terrain;
    const auto& rules = builder.world.build.yields;
    const auto& map = rules.map;
    const auto first_land = [&](Simulation::Modifiers::Id direction) -> const GameCore::Map::IInstance::Plot* {
        for (Simulation::Modifiers::Id distance = 1; distance <= radius_; ++distance) {
            const auto coord = Simulation::Modifiers::GetAdjacentPlotAtDistance(origin->GetLocation(), direction, distance,
                map.GetGridWidth(), map.GetGridHeight(), map.IsWrapX(), map.IsWrapY());
            const auto* plot = map.GetPlot(coord);
            if (!plot || !rules.plots.at(plot->index).IsWater(rules.defs)) return plot;
        }
        return nullptr;
    };
    for (Simulation::Modifiers::Id direction = 0; direction < 6; ++direction) {
        if (!(directions_ & (1u << direction))) continue;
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
bool MapRemoveCliffsInDirection::Remove(const Simulation::Modifiers::Object&) { return false; }

// Linux XP2 RVA 0x23ccbe0
void AddSequesteredCarbon::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e23a0
void AddSequesteredCarbon::Construct() {
    /* XP2 assembly
    0x25e23a0: push   rbx
    0x25e23a1: mov    rbx,rdi
    0x25e23a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e23a9: mov    rax,QWORD PTR [rip+0x152b620]        # 3b0d9d0 <vtable for GameEffects::Effects::AddSequesteredCarbon+0xb5e38>
    0x25e23b0: add    rax,0x10
    0x25e23b4: mov    QWORD PTR [rbx],rax
    0x25e23b7: pop    rbx
    0x25e23b8: ret
    */
    ::xp2::unimplemented(0x25e23a0);
}

// Linux XP2 RVA 0x2351db0
void AdjustPlayerUnitDistrictPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a2220
void AdjustPlayerUnitDistrictPercent::Construct() {
    /* XP2 assembly
    0x24a2220: push   rbx
    0x24a2221: mov    rbx,rdi
    0x24a2224: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a2229: mov    rax,QWORD PTR [rip+0x1675190]        # 3b173c0 <vtable for GameEffects::Effects::AdjustPlayerUnitDistrictPercent+0xd70f8>
    0x24a2230: add    rax,0x10
    0x24a2234: mov    QWORD PTR [rbx],rax
    0x24a2237: pop    rbx
    0x24a2238: ret
    */
    ::xp2::unimplemented(0x24a2220);
}

// Linux XP2 RVA 0x2369820
void ExploreEntireMap::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e1440
void ExploreEntireMap::Construct() {
    /* XP2 assembly
    0x24e1440: push   rbx
    0x24e1441: mov    rbx,rdi
    0x24e1444: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e1449: mov    rax,QWORD PTR [rip+0x162d6c0]        # 3b0eb10 <vtable for GameEffects::Effects::ExploreEntireMap+0xc7148>
    0x24e1450: add    rax,0x10
    0x24e1454: mov    QWORD PTR [rbx],rax
    0x24e1457: pop    rbx
    0x24e1458: ret
    */
    ::xp2::unimplemented(0x24e1440);
}

// XP2 pending 0x248d020
void GameEffect::Construct() {
    /* XP2 assembly
    0x248d020: push   rbx
    0x248d021: mov    rbx,rdi
    0x248d024: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x248d029: mov    rax,QWORD PTR [rip+0x168b758]        # 3b18788 <vtable for GameEffects::Effects::GameEffect+0xd0d20>
    0x248d030: add    rax,0x10
    0x248d034: mov    QWORD PTR [rbx],rax
    0x248d037: pop    rbx
    0x248d038: ret
    */
    ::xp2::unimplemented(0x248d020);
}

// Linux XP2 RVA 0x236f950
void MapRemoveCliffsInDirection::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f4bb0
void MapRemoveCliffsInDirection::Construct() {
    /* XP2 assembly
    0x24f4bb0: push   rbx
    0x24f4bb1: mov    rbx,rdi
    0x24f4bb4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24f4bb9: mov    rax,QWORD PTR [rip+0x1613860]        # 3b08420 <vtable for GameEffects::Effects::MapRemoveCliffsInDirection+0xbe698>
    0x24f4bc0: add    rax,0x10
    0x24f4bc4: mov    QWORD PTR [rbx],rax
    0x24f4bc7: pop    rbx
    0x24f4bc8: ret
    */
    ::xp2::unimplemented(0x24f4bb0);
}

// Linux XP2 RVA 0x2370350
void PlayerAdjustYieldFromDelegations::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f7690
void PlayerAdjustYieldFromDelegations::Construct() {
    /* XP2 assembly
    0x24f7690: push   rbx
    0x24f7691: mov    rbx,rdi
    0x24f7694: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f7699: mov    rax,QWORD PTR [rip+0x161c890]        # 3b13f30 <vtable for GameEffects::Effects::PlayerAdjustYieldFromDelegations+0xc9cb8>
    0x24f76a0: add    rax,0x10
    0x24f76a4: mov    QWORD PTR [rbx],rax
    0x24f76a7: pop    rbx
    0x24f76a8: ret
    */
    ::xp2::unimplemented(0x24f7690);
}

// Linux XP2 RVA 0x2370470
void PlayerAdjustYieldFromEmbassies::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f7bf0
void PlayerAdjustYieldFromEmbassies::Construct() {
    /* XP2 assembly
    0x24f7bf0: push   rbx
    0x24f7bf1: mov    rbx,rdi
    0x24f7bf4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f7bf9: mov    rax,QWORD PTR [rip+0x161aa90]        # 3b12690 <vtable for GameEffects::Effects::PlayerAdjustYieldFromEmbassies+0xc8378>
    0x24f7c00: add    rax,0x10
    0x24f7c04: mov    QWORD PTR [rbx],rax
    0x24f7c07: pop    rbx
    0x24f7c08: ret
    */
    ::xp2::unimplemented(0x24f7bf0);
}

// XP2 pending 0x2468a90
void PlayerEffect::Construct() {
    /* XP2 assembly
    0x2468a90: push   rbx
    0x2468a91: mov    rbx,rdi
    0x2468a94: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2468a99: mov    rax,QWORD PTR [rip+0x16b4048]        # 3b1cae8 <vtable for GameEffects::Effects::PlayerEffect+0xd24b0>
    0x2468aa0: add    rax,0x10
    0x2468aa4: mov    QWORD PTR [rbx],rax
    0x2468aa7: pop    rbx
    0x2468aa8: ret
    */
    ::xp2::unimplemented(0x2468a90);
}

// Linux XP2 RVA 0x2371a70
void TriggerGameMechanic::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("MechanicName")
        .ArgumentType("text")
        .IsRequired();
}

// XP2 pending 0x24fb2f0
void TriggerGameMechanic::Construct() {
    /* XP2 assembly
    0x24fb2f0: push   r14
    0x24fb2f2: push   rbx
    0x24fb2f3: push   rax
    0x24fb2f4: mov    rbx,rdi
    0x24fb2f7: call   1e18760 <GameEffects::Effects::GameEffect::GameEffect()@plt>
    0x24fb2fc: mov    rax,QWORD PTR [rip+0x16110bd]        # 3b0c3c0 <vtable for GameEffects::Effects::TriggerGameMechanic+0xc19e8>
    0x24fb303: add    rax,0x10
    0x24fb307: mov    QWORD PTR [rbx],rax
    0x24fb30a: lea    rdi,[rbx+0x8]
    0x24fb30e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x24fb313: add    rsp,0x8
    0x24fb317: pop    rbx
    0x24fb318: pop    r14
    0x24fb31a: ret
    0x24fb31b: mov    r14,rax
    0x24fb31e: mov    rdi,rbx
    0x24fb321: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24fb326: mov    rdi,r14
    0x24fb329: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x24fb2f0);
}

} // namespace GameEffects::Effects
