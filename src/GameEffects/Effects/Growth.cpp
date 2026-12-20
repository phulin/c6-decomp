#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/Effects/Growth.hpp"
#include "GameCore/City/Turn.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

#include <stdexcept>

namespace Simulation::GrowthEffects {
namespace {

int negate(int value) { return static_cast<int>(0u - static_cast<unsigned>(value)); }

} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344850
bool AdjustAddAmenityPerAdjacentLuxury::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_AddAmenity = args.GetBooleanValue("AddAmenity", false);
    return true;
}

// Linux XP2 RVA 0x23448b0
bool AdjustAddAmenityPerAdjacentLuxury::Apply(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAddAmenityPerAdjacentLuxury(m_AddAmenity ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23448e0
bool AdjustAddAmenityPerAdjacentLuxury::Remove(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAddAmenityPerAdjacentLuxury(m_AddAmenity ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x2344ec0
bool AdjustBuildingHousing::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2344f40
bool AdjustBuildingHousing::Apply(CityReference city) {
    city->EditGrowth().sources.housing.ChangeHousingFromBuildingsModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2344f60
bool AdjustBuildingHousing::Remove(CityReference city) {
    city->EditGrowth().sources.housing.ChangeHousingFromBuildingsModifier(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2345830
bool AdjustCitiesFreshWaterBonus::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bHasBonus = args.GetBooleanValue("HasBonus", false);
    return true;
}

// Linux XP2 RVA 0x2345890
bool AdjustCitiesFreshWaterBonus::Apply(PlayerReference player) {
    player->EditCities()->SetCitiesFreshWaterHousingBonus(m_bHasBonus);
    return true;
}

// Linux XP2 RVA 0x23458b0
bool AdjustCitiesFreshWaterBonus::Remove(PlayerReference player) {
    player->EditCities()->SetCitiesFreshWaterHousingBonus(!m_bHasBonus);
    return true;
}

// Linux XP2 RVA 0x2346040
bool AdjustCityAmenitiesFromCityStates::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23460c0
bool AdjustCityAmenitiesFromCityStates::Apply(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromCityStates(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23460e0
bool AdjustCityAmenitiesFromCityStates::Remove(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromCityStates(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2346120
bool AdjustCityAmenitiesFromGreatPeople::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23461a0
bool AdjustCityAmenitiesFromGreatPeople::Apply(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromGreatPeople(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23461c0
bool AdjustCityAmenitiesFromGreatPeople::Remove(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromGreatPeople(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2346200
bool AdjustCityAmenitiesFromReligion::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2346280
bool AdjustCityAmenitiesFromReligion::Apply(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromReligion(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23462a0
bool AdjustCityAmenitiesFromReligion::Remove(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromReligion(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2346720
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Initialize(const EffectParameters& parameters) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    ArgumentProcessor args(parameters);
    m_eBuildingType = GameCore::BuildingTypes(args.GetDefinitionIndex("BuildingType", buildings, -1));
    return m_eBuildingType != GameCore::BuildingTypes(-1);
}

// Linux XP2 RVA 0x23467b0
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Apply(CityReference city) {
    const auto index = city->GetBuildings().GetBuildingLocation(int(m_eBuildingType));
    const auto* map = GameCore::Context::Globals::GetMap();
    if (!map) return false;
    const auto& world = map->GetTerrainBuilder().land;
    const auto* site = map->grid.GetPlot(index);
    if (!site) return false;
    Simulation::GrowthEffects::Id count = world.IsLake(*site);
    for (Simulation::GrowthEffects::Id direction = 0; direction < 6; ++direction) {
        const auto* plot = map->grid.GetAdjacentPlot(site->location, direction);
        if (plot && world.IsLake(*plot)) ++count;
    }
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromEntertainmentModified(count);
    return true;
}

// Linux XP2 RVA 0x2346880
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x2346890
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x2346bd0
bool AdjustCityGrowth::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2346c50
bool AdjustCityGrowth::Apply(CityReference city) {
    city->EditGrowth().ChangeOtherGrowthModifier(GameCore::FixedPoint(static_cast<float>(m_Amount) * 0.01f).GetRaw());
    return true;
}

// Convert the negative percentage independently. Rounding can leave a Q8 remainder.
// Linux XP2 RVA 0x2346c90
bool AdjustCityGrowth::Remove(CityReference city) {
    city->EditGrowth().ChangeOtherGrowthModifier(GameCore::FixedPoint(static_cast<float>(m_Amount) * -0.01f).GetRaw());
    return true;
}

// Linux XP2 RVA 0x2346e60
bool AdjustCityHappinessYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eHappiness = GameCore::HappinessTypes(
        args.GetDefinitionIndex("HappinessType", GameCore::Definitions::GetHappinessDefinitions(), -1));
    m_eYieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2346f50
bool AdjustCityHappinessYield::Apply(CityReference city) {
    city->yields.value().AddCityHappinessModifier(Simulation::Happiness(m_eHappiness), int(m_eYieldType), -1, m_iAmount, 0);
    return true;
}

// Linux XP2 RVA 0x2346f80
bool AdjustCityHappinessYield::Remove(CityReference city) {
    city->yields.value().RemoveCityHappinessModifier(Simulation::Happiness(m_eHappiness), int(m_eYieldType), -1, m_iAmount, 0);
    return true;
}

// Linux XP2 RVA 0x2346fd0
bool AdjustCityHousingFromGreatPeople::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2347050
bool AdjustCityHousingFromGreatPeople::Apply(CityReference city) {
    city->EditGrowth().sources.housing.ChangeHousingFromGreatPeopleModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2347070
bool AdjustCityHousingFromGreatPeople::Remove(CityReference city) {
    city->EditGrowth().sources.housing.ChangeHousingFromGreatPeopleModifier(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23470b0
bool AdjustCityHousingFromGreatWorks::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2347130
bool AdjustCityHousingFromGreatWorks::Apply(CityReference city) {
    city->EditGrowth().sources.housing.ChangeHousingFromGreatWorksModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2347150
bool AdjustCityHousingFromGreatWorks::Remove(CityReference city) {
    city->EditGrowth().sources.housing.ChangeHousingFromGreatWorksModifier(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

namespace {

GameCore::City::Growth& EditDistrictGrowth(DistrictReference district) {
    auto* city = district->EditCity();
    if (!city) throw std::logic_error("district effect requires an owning city");
    return city->EditGrowth();
}

} // namespace

// Linux XP2 RVA 0x234a1c0
bool AdjustDistrictAmenity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234a240
bool AdjustDistrictAmenity::Apply(DistrictReference district) {
    EditDistrictGrowth(district).ChangeAmenitiesFromDistricts(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a270
bool AdjustDistrictAmenity::Remove(DistrictReference district) {
    EditDistrictGrowth(district).ChangeAmenitiesFromDistricts(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a3e0
bool AdjustDistrictExtraEntertainment::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234a460
bool AdjustDistrictExtraEntertainment::Apply(DistrictReference district) {
    district->ChangeExtraEntertainment(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a480
bool AdjustDistrictExtraEntertainment::Remove(DistrictReference district) {
    district->ChangeExtraEntertainment(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a4c0
bool AdjustDistrictExtraRegionalEntertainment::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234a540
bool AdjustDistrictExtraRegionalEntertainment::Apply(DistrictReference district) {
    district->ChangeExtraRegionalEntertainment(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a560
bool AdjustDistrictExtraRegionalEntertainment::Remove(DistrictReference district) {
    district->ChangeExtraRegionalEntertainment(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a5a0
bool AdjustDistrictExtraRegionalRange::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234a620
bool AdjustDistrictExtraRegionalRange::Apply(DistrictReference district) {
    district->ChangeExtraRegionalRange(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a640
bool AdjustDistrictExtraRegionalRange::Remove(DistrictReference district) {
    district->ChangeExtraRegionalRange(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a7a0
bool AdjustDistrictHousing::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234a820
bool AdjustDistrictHousing::Apply(DistrictReference district) {
    EditDistrictGrowth(district).ChangeHousingFromDistrictsModifer(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234a850
bool AdjustDistrictHousing::Remove(DistrictReference district) {
    EditDistrictGrowth(district).ChangeHousingFromDistrictsModifer(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x234d750
bool AdjustImprovementHousing::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234d7d0
bool AdjustImprovementHousing::Apply(CityReference city) {
    city->EditGrowth().sources.housing.ChangeHousingFromImprovementsModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234d7f0
bool AdjustImprovementHousing::Remove(CityReference city) {
    city->EditGrowth().sources.housing.ChangeHousingFromImprovementsModifier(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x234dd50
bool AdjustNoFreshWaterHousing::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_NoHousing = args.GetBooleanValue("NoHousing", false);
    return true;
}

// Linux XP2 RVA 0x234ddb0
bool AdjustNoFreshWaterHousing::Apply(CityReference city) {
    city->EditGrowth().sources.housing.ChangeNoFreshWaterHousing(m_NoHousing ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x234dde0
bool AdjustNoFreshWaterHousing::Remove(CityReference city) {
    city->EditGrowth().sources.housing.ChangeNoFreshWaterHousing(m_NoHousing ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x2353340
bool AdjustPolicyAmenity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23533c0
bool AdjustPolicyAmenity::Apply(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromCivics(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23533e0
bool AdjustPolicyAmenity::Remove(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromCivics(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2353420
bool AdjustPolicyHousing::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23534a0
bool AdjustPolicyHousing::Apply(CityReference city) {
    city->EditGrowth().sources.housing.ChangeHousingFromCivicsModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23534c0
bool AdjustPolicyHousing::Remove(CityReference city) {
    city->EditGrowth().sources.housing.ChangeHousingFromCivicsModifier(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::GrowthEffects {

// Linux XP2 RVA 0x286df40
GameCore::City::Instance* EditCity(const GameCore::Map::Improvement::Builder& world, Id player, std::uint32_t id) {
    if (!world.yields.players.GetValidPlayer(player)) return nullptr;
    const auto it = world.game.players.find(player);
    if (it == world.game.players.end()) return nullptr;
    // FindCity returns a read-only view, even when the owning roster is mutable.
    return const_cast<GameCore::City::Instance*>(TeleportOperations::FindCity(it->second, id));
}

// Linux XP2 RVA 0x286df80
GameCore::City::Instance* EditCity(const GameCore::Map::Improvement::Builder& world, GameCore::Player::ComponentID city) {
    if (!city.IsValid()) return nullptr;
    return EditCity(world, int(city.GetOwner()), city.GetID());
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2353500
bool AdjustPopulationFromPlot::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Owner = parameters.Owner;
    return true;
}

// Linux XP2 RVA 0x23535d0
bool AdjustPopulationFromPlot::Apply(const ModifierObjectReference& object, int) {
    auto* subject = object ? object->QueryInterface<IPlotInterface>() : nullptr;
    if (!subject) return false;
    if (!subject->GetPlotLocation().IsValid() || !subject->GetPlot()) return true;
    const auto* plot = subject->GetPlot();
    auto* city = Simulation::GrowthEffects::EditCity(
        plot->terrain.world.build, Simulation::TeleportOperations::GetOwningCity(plot->tile()));
    if (city && static_cast<int>(unsigned(city->city.GetPopulation()) + unsigned(m_Amount)) > 0) {
        const auto* units = city->GetBuildQueue().effects.units;
        city->city.ChangePopulation(m_Amount, units ? units->population_effects : nullptr);
    }
    return true;
}

// Linux XP2 RVA 0x2353680
bool AdjustPopulationFromPlot::Remove(const ModifierObjectReference&, int) { return false; }

// Linux XP2 RVA 0x2353690
bool AdjustPopulationFromPlot::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x235c640
bool AdjustWaterHousing::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x235c6c0
bool AdjustWaterHousing::Apply(CityReference city) {
    city->EditGrowth().sources.housing.ChangeHousingFromWaterModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x235c6e0
bool AdjustWaterHousing::Remove(CityReference city) {
    city->EditGrowth().sources.housing.ChangeHousingFromWaterModifier(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a2f30
bool AdjustCityHousingPerDistrict::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a2fb0
bool AdjustCityHousingPerDistrict::Apply(CityReference city) {
    city->ChangeHousingPerDistrict(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2fd0
bool AdjustCityHousingPerDistrict::Remove(CityReference city) {
    city->ChangeHousingPerDistrict(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a3aa0
bool AdjustCitySettlerConsumePop::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    b_Consume = args.GetBooleanValue("Enabled", false);
    return true;
}

// Linux XP2 RVA 0x23a3b00
bool AdjustCitySettlerConsumePop::Apply(CityReference city) {
    city->SetSettlerConsumePop(b_Consume);
    return true;
}

// Linux XP2 RVA 0x23a3b20
bool AdjustCitySettlerConsumePop::Remove(CityReference city) {
    city->SetSettlerConsumePop(!b_Consume);
    return true;
}

// Linux XP2 RVA 0x23a5060
bool AdjustExtraStartingPopulationOffHomeContinent::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a50e0
bool AdjustExtraStartingPopulationOffHomeContinent::Apply(PlayerReference player) {
    player->EditCities()->ChangeExtraStartingPopulationOffHomeContinent(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a5100
bool AdjustExtraStartingPopulationOffHomeContinent::Remove(PlayerReference player) {
    player->EditCities()->ChangeExtraStartingPopulationOffHomeContinent(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a5440
bool AdjustImprovementAmenity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a54c0
bool AdjustImprovementAmenity::Apply(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromImprovements(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a54e0
bool AdjustImprovementAmenity::Remove(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromImprovements(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a8f50
bool AdjustTraitAmenity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a8fd0
bool AdjustTraitAmenity::Apply(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromTraits(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a8ff0
bool AdjustTraitAmenity::Remove(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromTraits(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23ce620
bool AdjustCityEntertainment::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23ce6a0
bool AdjustCityEntertainment::Apply(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromEntertainmentModified(m_Amount);
    return false;
}

// Linux XP2 RVA 0x23ce6c0
bool AdjustCityEntertainment::Remove(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromEntertainmentModified(Simulation::GrowthEffects::negate(m_Amount));
    return false;
}

// Linux XP2 RVA 0x23ce6e0
bool AdjustCityEntertainment::SupportsRemove() const {
    return false;
}

namespace {

bool ChangeFreePower(const ModifierObjectReference& object, int amount, GameCore::FreePowerSourceTypes source) {
    auto* subject = object ? object->QueryInterface<ICityInterface>() : nullptr;
    if (!subject || !subject->GetCity()) return false;
    GameCore::PlotCoord location;
    location.SetInvalid();
    if (const auto* plot = object->QueryInterface<IPlotInterface>()) location = plot->GetPlotLocation();
    subject->EditCity()->EditPower().ChangeFreePower(GameCore::FixedPoint(amount), source, location);
    return true;
}

} // namespace

// Linux XP2 RVA 0x23cead0
bool AdjustCityFreePower::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    const auto source = args.GetStringValue("SourceType", "");
    m_SourceType = GameCore::Definition::Utility::NameToFreePowerSourceType(GameCore::Utilities::MakeHash(source.c_str()));
    return true;
}

// Linux XP2 RVA 0x23cebc0
bool AdjustCityFreePower::Apply(const ModifierObjectReference& object, int) {
    return ChangeFreePower(object, m_Amount, m_SourceType);
}

// Linux XP2 RVA 0x23cec90
bool AdjustCityFreePower::Remove(const ModifierObjectReference& object, int) {
    return ChangeFreePower(object, -m_Amount, m_SourceType);
}

// Linux XP2 RVA 0x23cf100
bool AdjustCityPopulationCreateUnit::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_UnitType = GameCore::UnitTypes(args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23cf1c0
bool AdjustCityPopulationCreateUnit::Apply(CityReference city) {
    city->ChangePopulationUnitCreated(m_Amount, int(m_UnitType));
    return true;
}

// Linux XP2 RVA 0x23cf1e0
bool AdjustCityPopulationCreateUnit::Remove(CityReference city) {
    city->ChangePopulationUnitCreated(-m_Amount, int(m_UnitType));
    return true;
}

// Linux XP2 RVA 0x23cf2c0
bool AdjustCityRequiredPower::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cf340
bool AdjustCityRequiredPower::Apply(CityReference city) {
    city->EditPower().ChangeRequiredPowerFromModifiers(GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23cf380
bool AdjustCityRequiredPower::Remove(CityReference city) {
    city->EditPower().ChangeRequiredPowerFromModifiers(GameCore::FixedPoint(-m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d1de0
bool AdjustModifiedFreePowerInCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d1e60
bool AdjustModifiedFreePowerInCity::Apply(CityReference city) {
    city->EditPower().ChangeModifiedFreePower(m_Amount, {city->buildings, city->queue, city->turn.power_rules});
    return true;
}

// Linux XP2 RVA 0x23d1e80
bool AdjustModifiedFreePowerInCity::Remove(CityReference city) {
    city->EditPower().ChangeModifiedFreePower(Simulation::GrowthEffects::negate(m_Amount), {city->buildings, city->queue, city->turn.power_rules});
    return true;
}

// Linux XP2 RVA 0x23d1ea0
bool AdjustModifiedFreePowerInCity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d21c0
bool AdjustNaturalWonderAmenity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d2240
bool AdjustNaturalWonderAmenity::Apply(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromNaturalWonders(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d2260
bool AdjustNaturalWonderAmenity::Remove(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromNaturalWonders(Simulation::GrowthEffects::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d2280
bool AdjustNaturalWonderAmenity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d6110
bool AdjustPopulationAfterConquest::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Percent = GameCore::FixedPoint::AsInt(args.GetNumericValue("Percent", 0));
    return true;
}

// Linux XP2 RVA 0x23d6190
bool AdjustPopulationAfterConquest::Apply(PlayerReference player) {
    if (!player->EditCities()) return false;
    auto& owner = player->roster->player;
    owner.world.city_rules.at(owner.owner).SetPopulationAfterConquest(m_Percent);
    return true;
}

// Linux XP2 RVA 0x23d61b0
bool AdjustPopulationAfterConquest::Remove(PlayerReference player) {
    if (!player->EditCities()) return false;
    auto& owner = player->roster->player;
    owner.world.city_rules.at(owner.owner).SetPopulationAfterConquest(0);
    return true;
}

// Linux XP2 RVA 0x23d6510
bool AdjustReligionAmenitiesForMinimumFollowers::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amenities = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amenities", 0));
    m_Followers = GameCore::FixedPoint::AsInt(args.GetNumericValue("Followers", 0));
    return true;
}

// Linux XP2 RVA 0x23d65e0
bool AdjustReligionAmenitiesForMinimumFollowers::Apply(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromReligionAmenitiesFollowers(m_Amenities);
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromReligionMinimumFollowers(m_Followers);
    return true;
}

// Linux XP2 RVA 0x23d6620
bool AdjustReligionAmenitiesForMinimumFollowers::Remove(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromReligionAmenitiesFollowers(-m_Amenities);
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromReligionMinimumFollowers(-m_Followers);
    return true;
}

// Linux XP2 RVA 0x2344830
const char* AdjustAddAmenityPerAdjacentLuxury::GetTypeName() { return "EFFECT_ADJUST_ADD_AMENITY_PER_ADJACENT_LUXURY"; }

// Linux XP2 RVA 0x2344840
void AdjustAddAmenityPerAdjacentLuxury::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2344ea0
const char* AdjustBuildingHousing::GetTypeName() { return "EFFECT_ADJUST_BUILDING_HOUSING"; }

// Linux XP2 RVA 0x2344eb0
void AdjustBuildingHousing::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2345810
const char* AdjustCitiesFreshWaterBonus::GetTypeName() { return "EFFECT_ADJUST_CITIES_FRESHWATER_HOUSING_BONUS"; }

// Linux XP2 RVA 0x2345820
void AdjustCitiesFreshWaterBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2346020
const char* AdjustCityAmenitiesFromCityStates::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_CITY_STATES"; }

// Linux XP2 RVA 0x2346030
void AdjustCityAmenitiesFromCityStates::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2346100
const char* AdjustCityAmenitiesFromGreatPeople::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_GREAT_PEOPLE"; }

// Linux XP2 RVA 0x2346110
void AdjustCityAmenitiesFromGreatPeople::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23461e0
const char* AdjustCityAmenitiesFromReligion::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_RELIGION"; }

// Linux XP2 RVA 0x23461f0
void AdjustCityAmenitiesFromReligion::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ce600
const char* AdjustCityEntertainment::GetTypeName() { return "EFFECT_ADJUST_CITY_ENTERTAINMENT"; }

// Linux XP2 RVA 0x23ce610
void AdjustCityEntertainment::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2346700
const char* AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeName() { return "EFFECT_ADJUST_CITY_ENTERTAINMENT_FROM_WONDER_ADJACENT_TO_LAKE"; }

// Linux XP2 RVA 0x2346710
void AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ceab0
const char* AdjustCityFreePower::GetTypeName() { return "EFFECT_ADJUST_CITY_FREE_POWER"; }

// Linux XP2 RVA 0x23ceac0
void AdjustCityFreePower::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2346bb0
const char* AdjustCityGrowth::GetTypeName() { return "EFFECT_ADJUST_CITY_GROWTH"; }

// Linux XP2 RVA 0x2346bc0
void AdjustCityGrowth::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2346e40
const char* AdjustCityHappinessYield::GetTypeName() { return "EFFECT_ADJUST_CITY_HAPPINESS_YIELD"; }

// Linux XP2 RVA 0x2346e50
void AdjustCityHappinessYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2346fb0
const char* AdjustCityHousingFromGreatPeople::GetTypeName() { return "EFFECT_ADJUST_CITY_HOUSING_FROM_GREAT_PEOPLE"; }

// Linux XP2 RVA 0x2346fc0
void AdjustCityHousingFromGreatPeople::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2347090
const char* AdjustCityHousingFromGreatWorks::GetTypeName() { return "EFFECT_ADJUST_CITY_HOUSING_FROM_GREAT_WORKS"; }

// Linux XP2 RVA 0x23470a0
void AdjustCityHousingFromGreatWorks::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a2f10
const char* AdjustCityHousingPerDistrict::GetTypeName() { return "EFFECT_ADJUST_CITY_HOUSING_PER_DISTRICT"; }

// Linux XP2 RVA 0x23a2f20
void AdjustCityHousingPerDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cf0e0
const char* AdjustCityPopulationCreateUnit::GetTypeName() { return "EFFECT_ADJUST_CITY_POPULATION_UNIT_CREATED"; }

// Linux XP2 RVA 0x23cf0f0
void AdjustCityPopulationCreateUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cf2a0
const char* AdjustCityRequiredPower::GetTypeName() { return "EFFECT_ADJUST_CITY_REQUIRED_POWER"; }

// Linux XP2 RVA 0x23cf2b0
void AdjustCityRequiredPower::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a3a80
const char* AdjustCitySettlerConsumePop::GetTypeName() { return "EFFECT_ADJUST_CITY_SETTLER_CONSUME_POP"; }

// Linux XP2 RVA 0x23a3a90
void AdjustCitySettlerConsumePop::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234a1a0
const char* AdjustDistrictAmenity::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_AMENITY"; }

// Linux XP2 RVA 0x234a1b0
void AdjustDistrictAmenity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234a3c0
const char* AdjustDistrictExtraEntertainment::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_ENTERTAINMENT"; }

// Linux XP2 RVA 0x234a3d0
void AdjustDistrictExtraEntertainment::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234a4a0
const char* AdjustDistrictExtraRegionalEntertainment::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_ENTERTAINMENT"; }

// Linux XP2 RVA 0x234a4b0
void AdjustDistrictExtraRegionalEntertainment::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234a580
const char* AdjustDistrictExtraRegionalRange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_EXTRA_REGIONAL_RANGE"; }

// Linux XP2 RVA 0x234a590
void AdjustDistrictExtraRegionalRange::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234a780
const char* AdjustDistrictHousing::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_HOUSING"; }

// Linux XP2 RVA 0x234a790
void AdjustDistrictHousing::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a5040
const char* AdjustExtraStartingPopulationOffHomeContinent::GetTypeName() { return "EFFECT_ADJUST_EXTRA_STARTING_POPULATION_OFF_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23a5050
void AdjustExtraStartingPopulationOffHomeContinent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a5420
const char* AdjustImprovementAmenity::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_AMENITY"; }

// Linux XP2 RVA 0x23a5430
void AdjustImprovementAmenity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234d730
const char* AdjustImprovementHousing::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_HOUSING"; }

// Linux XP2 RVA 0x234d740
void AdjustImprovementHousing::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d1dc0
const char* AdjustModifiedFreePowerInCity::GetTypeName() { return "EFFECT_ADJUST_MODIFIED_FREE_POWER_IN_CITY"; }

// Linux XP2 RVA 0x23d1dd0
void AdjustModifiedFreePowerInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d21a0
const char* AdjustNaturalWonderAmenity::GetTypeName() { return "EFFECT_ADJUST_NATURAL_WONDER_AMENITY"; }

// Linux XP2 RVA 0x23d21b0
void AdjustNaturalWonderAmenity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234dd30
const char* AdjustNoFreshWaterHousing::GetTypeName() { return "EFFECT_ADJUST_NO_FRESH_WATER_HOUSING"; }

// Linux XP2 RVA 0x234dd40
void AdjustNoFreshWaterHousing::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2353320
const char* AdjustPolicyAmenity::GetTypeName() { return "EFFECT_ADJUST_POLICY_AMENITY"; }

// Linux XP2 RVA 0x2353330
void AdjustPolicyAmenity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2353400
const char* AdjustPolicyHousing::GetTypeName() { return "EFFECT_ADJUST_POLICY_HOUSING"; }

// Linux XP2 RVA 0x2353410
void AdjustPolicyHousing::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d60f0
const char* AdjustPopulationAfterConquest::GetTypeName() { return "EFFECT_ADJUST_POPULATION_AFTER_CONQUEST"; }

// Linux XP2 RVA 0x23d6100
void AdjustPopulationAfterConquest::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23534e0
const char* AdjustPopulationFromPlot::GetTypeName() { return "EFFECT_ADJUST_POPULATION_FROM_PLOT"; }

// Linux XP2 RVA 0x23534f0
void AdjustPopulationFromPlot::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d64f0
const char* AdjustReligionAmenitiesForMinimumFollowers::GetTypeName() { return "EFFECT_ADJUST_RELIGION_AMENITIES_FOR_MINIMUM_FOLLOWERS"; }

// Linux XP2 RVA 0x23d6500
void AdjustReligionAmenitiesForMinimumFollowers::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a8f30
const char* AdjustTraitAmenity::GetTypeName() { return "EFFECT_ADJUST_TRAIT_AMENITY"; }

// Linux XP2 RVA 0x23a8f40
void AdjustTraitAmenity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235c620
const char* AdjustWaterHousing::GetTypeName() { return "EFFECT_ADJUST_WATER_HOUSING"; }

// Linux XP2 RVA 0x235c630
void AdjustWaterHousing::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
