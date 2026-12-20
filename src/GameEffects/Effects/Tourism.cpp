#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Effects/Tourism.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"

#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/City/Buildings/Relics.hpp"

#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameEffects/Effects/CityOwner.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

namespace Simulation::Tourism {
namespace {
Int negate(Int amount) { return Int(0u - Hash(amount)); }

// XP2's name switches use the game's resolved global indices.
GameCore::GreatWorkObjectTypes WorkObject(const GameEffects::ArgumentProcessor& args) {
    const auto& rows = GameCore::Definitions::GetGreatWorkObjectTypeDefinitions();
    const auto hash = GameCore::Utilities::MakeHash(args.GetStringValue("GreatWorkObjectType", "").c_str());
    return GameCore::GreatWorkObjectTypes(GameCore::Definition::Utility::NameToGreatWorkObjectType(hash, {
        rows.FindIndex("GREATWORKOBJECT_MUSIC"), rows.FindIndex("GREATWORKOBJECT_WRITING"),
        rows.FindIndex("GREATWORKOBJECT_ARTIFACT"), rows.FindIndex("GREATWORKOBJECT_PORTRAIT"),
        rows.FindIndex("GREATWORKOBJECT_LANDSCAPE"), rows.FindIndex("GREATWORKOBJECT_HERO"),
        rows.FindIndex("GREATWORKOBJECT_PRODUCT"), rows.FindIndex("GREATWORKOBJECT_RELIGIOUS"),
        rows.FindIndex("GREATWORKOBJECT_SCULPTURE"), rows.FindIndex("GREATWORKOBJECT_RELIC")}));
}

GameCore::GreatWorkSlotTypes WorkSlot(const std::string& type) {
    const auto& rows = GameCore::Definitions::GetGreatWorkSlotTypeDefinitions();
    const auto hash = GameCore::Utilities::MakeHash(type.c_str());
    return GameCore::GreatWorkSlotTypes(GameCore::Definition::Utility::NameToGreatWorkSlotType(hash, {
        rows.FindIndex("GREATWORKSLOT_ARTIFACT"), rows.FindIndex("GREATWORKSLOT_CATHEDRAL"),
        rows.FindIndex("GREATWORKSLOT_ART"), rows.FindIndex("GREATWORKSLOT_RELIC"),
        rows.FindIndex("GREATWORKSLOT_PALACE"), rows.FindIndex("GREATWORKSLOT_MUSIC"),
        rows.FindIndex("GREATWORKSLOT_PRODUCT"), rows.FindIndex("GREATWORKSLOT_HERO"),
        rows.FindIndex("GREATWORKSLOT_WRITING")}));
}

GameCore::YieldTypes WorkYield(const std::string& type) {
    const auto& rows = GameCore::Definitions::GetYieldDefinitions();
    const PlotYield::YieldTypes ids{rows.FindIndex("YIELD_FOOD"), rows.FindIndex("YIELD_PRODUCTION"),
        rows.FindIndex("YIELD_GOLD"), rows.FindIndex("YIELD_SCIENCE"),
        rows.FindIndex("YIELD_CULTURE"), rows.FindIndex("YIELD_FAITH")};
    return GameCore::YieldTypes(ids.NameToYieldType(GameCore::Utilities::MakeHash(type.c_str())));
}

int Replacement(const GameCore::Player::Instance& player, GameCore::BuildingTypes building) {
    const auto* cities = player.GetCities();
    if (!cities || !cities->production) throw std::logic_error("missing Great Work building replacements");
    return cities->production->GetBuildBuilding(int(building));
}

CityTransfer::World& WorkWorld(GameEffects::CityReference city) {
    const auto& owner = Modifiers::CityEffectOwner(city->GetOwner());
    if (!owner.roster || !owner.roster->player.world.culture)
        throw std::logic_error("missing Great Work culture");
    return owner.roster->player.world;
}
} // namespace
} // namespace Simulation::Tourism

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cee40
const char* AdjustCityGreenEnergyTourism::GetTypeName() {
    return "EFFECT_ADJUST_CITY_GREEN_ENERGY_TOURISM";
}

// Linux XP2 RVA 0x23cee60
bool AdjustCityGreenEnergyTourism::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23ceee0
bool AdjustCityGreenEnergyTourism::Apply(CityReference city) {
    city->EditCulture().ChangeTourismFromGreenEnergyModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cef00
bool AdjustCityGreenEnergyTourism::Remove(CityReference city) {
    city->EditCulture().ChangeTourismFromGreenEnergyModifier(Simulation::Tourism::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2484410
AdjustDistrictTourismAdjacencyYieldModifier::AdjustDistrictTourismAdjacencyYieldModifier() = default;

// Linux XP2 RVA 0x234abf0
bool AdjustDistrictTourismAdjacencyYieldModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234acb0
bool AdjustDistrictTourismAdjacencyYieldModifier::Apply(DistrictReference district) {
    district->ChangeTourismAdjacencyYieldModifier(m_YieldType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234acd0
bool AdjustDistrictTourismAdjacencyYieldModifier::Remove(DistrictReference district) {
    district->ChangeTourismAdjacencyYieldModifier(m_YieldType, int(0u - unsigned(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x23469a0
bool AdjustCityGreatWorkYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iYieldChange = GameCore::FixedPoint::AsInt(args.GetNumericValue("YieldChange", 0));
    m_iScalingFactor = GameCore::FixedPoint::AsInt(args.GetNumericValue("ScalingFactor", 0));
    m_eGreatWorkObject = Simulation::Tourism::WorkObject(args);
    m_eYieldType = Simulation::Tourism::WorkYield(args.GetStringValue("YieldType", ""));
    if (m_iYieldChange != 0) m_iScalingFactor = 0;
    return true;
}

// Linux XP2 RVA 0x2346b50
bool AdjustCityGreatWorkYield::Apply(CityReference city) {
    city->EditCulture().ChangeGreatWorkYieldModifier(int(m_eGreatWorkObject), int(m_eYieldType), m_iYieldChange, m_iScalingFactor);
    return true;
}

// Linux XP2 RVA 0x2346b80
bool AdjustCityGreatWorkYield::Remove(CityReference city) {
    city->EditCulture().ChangeGreatWorkYieldModifier(int(m_eGreatWorkObject), int(m_eYieldType), Simulation::Tourism::negate(m_iYieldChange), Simulation::Tourism::negate(m_iScalingFactor));
    return true;
}

// Linux XP2 RVA 0x2347f30
bool AdjustCityTourismLateEras::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Modifier", 0));
    m_eMinEra = GameCore::EraTypes(args.GetDefinitionIndex("MinimumEra", GameCore::Definitions::GetEraDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2347ff0
bool AdjustCityTourismLateEras::Apply(CityReference city) {
    city->EditCulture().SetMinEraEnhancedTourismModifier(int(m_eMinEra), m_iModifier);
    return true;
}

// Linux XP2 RVA 0x2348010
bool AdjustCityTourismLateEras::Remove(CityReference city) {
    city->EditCulture().SetMinEraEnhancedTourismModifier(-1, 0);
    return true;
}

// Linux XP2 RVA 0x23a3c30
bool AdjustCityTourism::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iScalingFactor = GameCore::FixedPoint::AsInt(args.GetNumericValue("ScalingFactor", 0));
    m_bAffectsWonders = args.GetBooleanValue("BoostsWonders", false);
    m_bAffectsReligiousTourism = args.GetBooleanValue("Religious", false);
    m_eImprovement = GameCore::ImprovementTypes(args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));
    m_eGreatWorkObject = Simulation::Tourism::WorkObject(args);
    return true;
}

// Linux XP2 RVA 0x23a3dc0
bool AdjustCityTourism::Apply(CityReference city, int source) {
    city->EditCulture().ChangeTourism(m_eImprovement, m_eGreatWorkObject, m_bAffectsWonders,
                                       m_bAffectsReligiousTourism, m_iScalingFactor, source);
    return true;
}

// Linux XP2 RVA 0x23a3e00
bool AdjustCityTourism::Remove(CityReference city, int source) {
    city->EditCulture().ChangeTourism(m_eImprovement, m_eGreatWorkObject, m_bAffectsWonders,
                                       m_bAffectsReligiousTourism, Simulation::Tourism::negate(m_iScalingFactor), source);
    return true;
}

// Linux XP2 RVA 0x23a3e40
bool AdjustCityTourism::Apply(const ModifierObjectReference& object, int source) {
    auto* subject = object ? object->QueryInterface<ICityInterface>() : nullptr;
    auto* city = subject ? subject->EditCity() : nullptr;
    if (!city) return false;
    Apply(city, source);
    return true;
}

// Linux XP2 RVA 0x23a3e80
bool AdjustCityTourism::Remove(const ModifierObjectReference& object, int source) {
    auto* subject = object ? object->QueryInterface<ICityInterface>() : nullptr;
    auto* city = subject ? subject->EditCity() : nullptr;
    if (!city) return false;
    Remove(city, source);
    return true;
}

// Linux XP2 RVA 0x234b6e0
bool AdjustExtraGreatWorkSlots::Initialize(const EffectParameters& parameters) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eSlotType = Simulation::Tourism::WorkSlot(args.GetStringValue("GreatWorkSlotType", ""));
    m_eBuilding = GameCore::BuildingTypes(args.GetDefinitionIndex("BuildingType", buildings, -1));
    return true;
}

// Linux XP2 RVA 0x234b820
bool AdjustExtraGreatWorkSlots::Apply(CityReference city) {
    const auto& owner = Simulation::Modifiers::CityEffectOwner(city->GetOwner());
    const int building = Simulation::Tourism::Replacement(owner, m_eBuilding);
    city->EditBuildings();
    auto& world = Simulation::Tourism::WorkWorld(city);
    world.GreatWorks(*city).ChangeExtraGreatWorkSlots(building, int(m_eSlotType), m_iAmount, world.culture->rules);
    return true;
}

// Linux XP2 RVA 0x234b870
bool AdjustExtraGreatWorkSlots::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x234b880
bool AdjustExtraGreatWorkSlots::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236f300
bool GrantYieldPerGreatWorkInCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_GreatWorkObjectType = Simulation::Tourism::WorkObject(args);
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236f430
bool GrantYieldPerGreatWorkInCity::Apply(CityReference city) {
    auto& world = Simulation::Tourism::WorkWorld(city);
    const int count = world.GreatWorks(*city).GetNumGreatWorks(*world.culture, int(m_GreatWorkObjectType));
    if (!world.cities.yield_rules) throw std::logic_error("missing Great Work yield definitions");
    const int total = int((unsigned(m_Amount) * unsigned(count)) << 8);
    world.cities.grants.GrantYield(city->GetOwner(), int(m_Yield), total, world.cities.yield_rules->defs.types);
    return false;
}

// Linux XP2 RVA 0x236f4a0
bool GrantYieldPerGreatWorkInCity::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x236f4b0
bool GrantYieldPerGreatWorkInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x234e190
bool AdjustPlayerAutoThemedBuilding::Initialize(const EffectParameters& parameters) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    ArgumentProcessor args(parameters);
    m_eBuilding = GameCore::BuildingTypes(args.GetDefinitionIndex("BuildingType", buildings, -1));
    return true;
}

// Linux XP2 RVA 0x234e210
bool AdjustPlayerAutoThemedBuilding::Apply(PlayerReference player) {
    m_eBuilding = GameCore::BuildingTypes(Simulation::Tourism::Replacement(*player, m_eBuilding));
    if (int(m_eBuilding) != -1) player->EditCulture()->SetAutoThemedBuilding(int(m_eBuilding));
    return true;
}

// Linux XP2 RVA 0x234e260
bool AdjustPlayerAutoThemedBuilding::Remove(PlayerReference player) {
    player->EditCulture()->SetAutoThemedBuilding(-1);
    return true;
}

// Linux XP2 RVA 0x23cdd00
bool AdjustAutoThemedBuildingsWithXSlots::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_bIsWonder = args.GetBooleanValue("IsWonder", false);
    return true;
}

// Linux XP2 RVA 0x23cddb0
bool AdjustAutoThemedBuildingsWithXSlots::Apply(PlayerReference player) {
    if (m_bIsWonder) player->EditCulture()->ChangeAutoThemedWondersWithXSlots(m_Amount);
    else player->EditCulture()->ChangeAutoThemedBuildingsWithXSlots(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cddf0
bool AdjustAutoThemedBuildingsWithXSlots::Remove(PlayerReference player) {
    if (m_bIsWonder) player->EditCulture()->ChangeAutoThemedWondersWithXSlots(Simulation::Tourism::negate(m_Amount));
    else player->EditCulture()->ChangeAutoThemedBuildingsWithXSlots(Simulation::Tourism::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d12c0
bool AdjustGreatWorkObjectNoTourism::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_greatWorkObjectType = GameCore::GreatWorkObjectTypes(args.GetDefinitionIndex("GreatWorkObjectType", GameCore::Definitions::GetGreatWorkObjectTypeDefinitions(), -1));
    m_noTourism = args.GetBooleanValue("NoTourism", false);
    return true;
}

// Linux XP2 RVA 0x23d1360
bool AdjustGreatWorkObjectNoTourism::Apply(PlayerReference player) {
    player->EditCulture()->SetGreatWorkObjectNoTourism(int(m_greatWorkObjectType), m_noTourism);
    return true;
}

// Linux XP2 RVA 0x23d1380
bool AdjustGreatWorkObjectNoTourism::Remove(PlayerReference player) {
    player->EditCulture()->SetGreatWorkObjectNoTourism(int(m_greatWorkObjectType), !m_noTourism);
    return true;
}

// Linux XP2 RVA 0x23d13d0
bool AdjustGreatWorkObjectTourismModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_greatWorkObjectType = GameCore::GreatWorkObjectTypes(args.GetDefinitionIndex("GreatWorkObjectType", GameCore::Definitions::GetGreatWorkObjectTypeDefinitions(), -1));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d1490
bool AdjustGreatWorkObjectTourismModifier::Apply(PlayerReference player) {
    player->EditCulture()->ChangeGreatWorkObjectTourismModifier(int(m_greatWorkObjectType), m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d14b0
bool AdjustGreatWorkObjectTourismModifier::Remove(PlayerReference player) {
    player->EditCulture()->ChangeGreatWorkObjectTourismModifier(int(m_greatWorkObjectType), Simulation::Tourism::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x234e0c0
bool AdjustPlayerAlwaysFullReligiousTourism::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bEnable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x234e120
bool AdjustPlayerAlwaysFullReligiousTourism::Apply(PlayerReference player) {
    player->EditCulture()->SetAlwaysFullReligiousTourism(m_bEnable);
    return true;
}

// Linux XP2 RVA 0x234e140
bool AdjustPlayerAlwaysFullReligiousTourism::Remove(PlayerReference player) {
    player->EditCulture()->SetAlwaysFullReligiousTourism(!m_bEnable);
    return true;
}

// Linux XP2 RVA 0x23a7f40
bool AdjustPlayerTourismFromNationalParks::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a7fc0
bool AdjustPlayerTourismFromNationalParks::Apply(PlayerReference player) {
    player->EditCulture()->ChangeTourismNationalParksModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a7fe0
bool AdjustPlayerTourismFromNationalParks::Remove(PlayerReference player) {
    player->EditCulture()->ChangeTourismNationalParksModifier(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x234ad10
bool AdjustDistrictTourismChange::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234ad90
bool AdjustDistrictTourismChange::Apply(DistrictReference district) {
    district->ChangeTourismChange(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234adb0
bool AdjustDistrictTourismChange::Remove(DistrictReference district) {
    district->ChangeTourismChange(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cef40
bool AdjustCityImprovementTourism::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cefc0
bool AdjustCityImprovementTourism::Apply(CityReference city) {
    city->EditCulture().ChangeImprovementTourismModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cefe0
bool AdjustCityImprovementTourism::Remove(CityReference city) {
    city->EditCulture().ChangeImprovementTourismModifier(Simulation::Tourism::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23cf020
bool AdjustCityNationalParkTourism::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cf0a0
bool AdjustCityNationalParkTourism::Apply(CityReference city) {
    city->EditCulture().ChangeNationalParkTourismModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cf0c0
bool AdjustCityNationalParkTourism::Remove(CityReference city) {
    city->EditCulture().ChangeNationalParkTourismModifier(Simulation::Tourism::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23cf510
bool AdjustCityTourismPerFeature::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cf590
bool AdjustCityTourismPerFeature::Apply(CityReference city) {
    city->EditCulture().ChangeTourismPerFeature(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cf5b0
bool AdjustCityTourismPerFeature::Remove(CityReference city) {
    city->EditCulture().ChangeTourismPerFeature(Simulation::Tourism::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23cd2f0
bool AdjustAllGreatWorksTourismModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cd370
bool AdjustAllGreatWorksTourismModifier::Apply(PlayerReference player) {
    player->EditCulture()->ChangeAllGreatWorksTourismReplacement(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cd390
bool AdjustAllGreatWorksTourismModifier::Remove(PlayerReference player) {
    player->EditCulture()->ChangeAllGreatWorksTourismReplacement(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23cd3d0
bool AdjustAllGreatWorksYieldsModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cd450
bool AdjustAllGreatWorksYieldsModifier::Apply(PlayerReference player) {
    player->EditCulture()->ChangeAllGreatWorksYieldReplacement(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cd470
bool AdjustAllGreatWorksYieldsModifier::Remove(PlayerReference player) {
    player->EditCulture()->ChangeAllGreatWorksYieldReplacement(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x234ff90
bool AdjustPlayerReligiousTourismReduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Modifier", 0));
    return true;
}

// Linux XP2 RVA 0x2350010
bool AdjustPlayerReligiousTourismReduction::Apply(PlayerReference player) {
    player->EditCulture()->ChangeReligiousTourismReduction(m_iModifier);
    return true;
}

// Linux XP2 RVA 0x2350030
bool AdjustPlayerReligiousTourismReduction::Remove(PlayerReference player) {
    player->EditCulture()->ChangeReligiousTourismReduction(Simulation::Tourism::negate(m_iModifier));
    return true;
}

// Linux XP2 RVA 0x2350d30
bool AdjustPlayerTourism::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2350db0
bool AdjustPlayerTourism::Apply(PlayerReference player) {
    player->EditCulture()->ChangeTourismModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2350dd0
bool AdjustPlayerTourism::Remove(PlayerReference player) {
    player->EditCulture()->ChangeTourismModifier(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x2351410
bool AdjustPlayerTradeRouteTourismModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2351490
bool AdjustPlayerTradeRouteTourismModifier::Apply(PlayerReference player) {
    player->EditCulture()->ChangeExtraTradeRouteTourismModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23514b0
bool AdjustPlayerTradeRouteTourismModifier::Remove(PlayerReference player) {
    player->EditCulture()->ChangeExtraTradeRouteTourismModifier(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d3f10
bool AdjustPlayerOverallTourismReduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Modifier", 0));
    return true;
}

// Linux XP2 RVA 0x23d3f90
bool AdjustPlayerOverallTourismReduction::Apply(PlayerReference player) {
    player->EditCulture()->ChangeOverallTourismReduction(m_iModifier);
    return true;
}

// Linux XP2 RVA 0x23d3fb0
bool AdjustPlayerOverallTourismReduction::Remove(PlayerReference player) {
    player->EditCulture()->ChangeOverallTourismReduction(Simulation::Tourism::negate(m_iModifier));
    return true;
}

// Linux XP2 RVA 0x23cd2d0
const char* AdjustAllGreatWorksTourismModifier::GetTypeName() { return "EFFECT_ADJUST_ALL_GREAT_WORKS_TOURISM_MODIFIER"; }

// Linux XP2 RVA 0x23cd2e0
void AdjustAllGreatWorksTourismModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cd3b0
const char* AdjustAllGreatWorksYieldsModifier::GetTypeName() { return "EFFECT_ADJUST_ALL_GREAT_WORKS_YIELDS_MODIFIER"; }

// Linux XP2 RVA 0x23cd3c0
void AdjustAllGreatWorksYieldsModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cdce0
const char* AdjustAutoThemedBuildingsWithXSlots::GetTypeName() { return "EFFECT_ADJUST_AUTO_THEMED_BUILDINGS_WITH_X_SLOTS"; }

// Linux XP2 RVA 0x23cdcf0
void AdjustAutoThemedBuildingsWithXSlots::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2346980
const char* AdjustCityGreatWorkYield::GetTypeName() { return "EFFECT_ADJUST_CITY_GREATWORK_YIELD"; }

// Linux XP2 RVA 0x2346990
void AdjustCityGreatWorkYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cee50
void AdjustCityGreenEnergyTourism::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cef20
const char* AdjustCityImprovementTourism::GetTypeName() { return "EFFECT_ADJUST_CITY_IMPROVEMENT_TOURISM"; }

// Linux XP2 RVA 0x23cef30
void AdjustCityImprovementTourism::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cf000
const char* AdjustCityNationalParkTourism::GetTypeName() { return "EFFECT_ADJUST_CITY_NATIONAL_PARK_TOURISM"; }

// Linux XP2 RVA 0x23cf010
void AdjustCityNationalParkTourism::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a3c10
const char* AdjustCityTourism::GetTypeName() { return "EFFECT_ADJUST_CITY_TOURISM"; }

// Linux XP2 RVA 0x23a3c20
void AdjustCityTourism::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2347f10
const char* AdjustCityTourismLateEras::GetTypeName() { return "EFFECT_ADJUST_CITY_TOURISM_LATE_ERAS"; }

// Linux XP2 RVA 0x2347f20
void AdjustCityTourismLateEras::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cf4f0
const char* AdjustCityTourismPerFeature::GetTypeName() { return "EFFECT_ADJUST_CITY_TOURISM_PER_FEATURE"; }

// Linux XP2 RVA 0x23cf500
void AdjustCityTourismPerFeature::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234abd0
const char* AdjustDistrictTourismAdjacencyYieldModifier::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_TOURISM_ADJACENCY_YIELD_MOFIFIER"; }

// Linux XP2 RVA 0x234abe0
void AdjustDistrictTourismAdjacencyYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234acf0
const char* AdjustDistrictTourismChange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_TOURISM_CHANGE"; }

// Linux XP2 RVA 0x234ad00
void AdjustDistrictTourismChange::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234b6c0
const char* AdjustExtraGreatWorkSlots::GetTypeName() { return "EFFECT_ADJUST_EXTRA_GREAT_WORK_SLOTS"; }

// Linux XP2 RVA 0x234b6d0
void AdjustExtraGreatWorkSlots::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d12a0
const char* AdjustGreatWorkObjectNoTourism::GetTypeName() { return "EFFECT_ADJUST_GREAT_WORK_OBJECT_NO_TOURISM"; }

// Linux XP2 RVA 0x23d12b0
void AdjustGreatWorkObjectNoTourism::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d13b0
const char* AdjustGreatWorkObjectTourismModifier::GetTypeName() { return "EFFECT_ADJUST_GREAT_WORK_OBJECT_TOURISM_MODIFIER"; }

// Linux XP2 RVA 0x23d13c0
void AdjustGreatWorkObjectTourismModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234e0a0
const char* AdjustPlayerAlwaysFullReligiousTourism::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALWAYS_FULL_RELIGIOUS_TOURISM"; }

// Linux XP2 RVA 0x234e0b0
void AdjustPlayerAlwaysFullReligiousTourism::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234e170
const char* AdjustPlayerAutoThemedBuilding::GetTypeName() { return "EFFECT_ADJUST_PLAYER_AUTO_THEMED_BUILDING"; }

// Linux XP2 RVA 0x234e180
void AdjustPlayerAutoThemedBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d3ef0
const char* AdjustPlayerOverallTourismReduction::GetTypeName() { return "EFFECT_ADJUST_PLAYER_OVERALL_TOURISM_REDUCTION"; }

// Linux XP2 RVA 0x23d3f00
void AdjustPlayerOverallTourismReduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234ff70
const char* AdjustPlayerReligiousTourismReduction::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RELIGIOUS_TOURISM_REDUCTION"; }

// Linux XP2 RVA 0x234ff80
void AdjustPlayerReligiousTourismReduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2350cf0
const char* AdjustPlayerTourism::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOURISM"; }

// Linux XP2 RVA 0x2350d00
void AdjustPlayerTourism::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x23a7f00
const char* AdjustPlayerTourismFromNationalParks::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOURISM_FROM_NATIONAL_PARKS"; }

// Linux XP2 RVA 0x23a7f10
void AdjustPlayerTourismFromNationalParks::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x23513f0
const char* AdjustPlayerTradeRouteTourismModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_TOURISM_MODIFIER"; }

// Linux XP2 RVA 0x2351400
void AdjustPlayerTradeRouteTourismModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236f2e0
const char* GrantYieldPerGreatWorkInCity::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_GREAT_WORK_IN_CITY"; }

// Linux XP2 RVA 0x236f2f0
void GrantYieldPerGreatWorkInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
