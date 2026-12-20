#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameEffects/Effects/Production.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Effects/CityOwner.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"

#include <algorithm>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace Simulation::ProductionModifiers {
using Index = std::int32_t;
namespace {

int negate(int value) { return static_cast<int>(0u - static_cast<unsigned>(value)); }

template<class T>
T& Bound(T* value) {
    if (!value) throw std::invalid_argument("missing production effect binding");
    return *value;
}

void ChangeBuildings(GameCore::City::Instance& city, std::span<const GameCore::DistrictTypes> districts,
                     std::span<const GameCore::BuildingTypes> buildings, const int& modifier, bool remove) {
    auto& queue = city.EditBuildQueue();
    const auto& player = Modifiers::CityEffectOwner(city.GetOwner());
    // Construction leaves the scalar untouched. XP2 reads it only for an actual write.
    const auto amount = [&] {
        return remove ? static_cast<int>(0u - static_cast<unsigned>(modifier)) : modifier;
    };
    for (const auto district : districts) {
        if (static_cast<int>(district) == -1) continue;
        for (const auto& row : GameCore::Definitions::GetBuildingDefinitions()) {
            if (row->GetPrereqDistrict() &&
                row->GetPrereqDistrictReference()->GetCollectionIndex() == static_cast<unsigned>(district))
                queue.ChangeProductionModifier(GameCore::BuildingTypes(row->GetCollectionIndex()), amount());
        }
    }
    for (const auto type : buildings) {
        const auto& production = Bound(Bound(player.GetCities()).production);
        const auto index = production.GetBuildBuilding(static_cast<int>(type));
        if (index != -1) queue.ChangeProductionModifier(GameCore::BuildingTypes(index), amount());
    }
}

void ChangeProjects(GameCore::City::Instance& city, int amount, bool spaceOnly) {
    for (const auto& row : GameCore::Definitions::GetProjectDefinitions()) {
        if (row && (!spaceOnly || row->IsSpaceRace()))
            city.EditBuildQueue().ChangeProductionModifier(GameCore::ProjectTypes(row->GetCollectionIndex()), amount);
    }
}

void ChangeDomain(GameCore::City::BuildQueue& queue, const std::string& domain, int amount, bool discount) {
    for (const auto& row : GameCore::Definitions::GetUnitDefinitions()) {
        const auto type = GameCore::UnitTypes(row->GetCollectionIndex());
        if (domain != row->GetDomain()) continue;
        if (discount) queue.ChangeCorpsArmiesProductionDiscount(type, amount);
        else queue.ChangeProductionModifier(type, amount);
    }
}

struct EraRange {
    const GameCore::Definition::EraCollection& eras = GameCore::Definitions::GetEraDefinitions();
    int first, last;

    EraRange(int start, int end) {
        const auto count = eras.GetCount();
        first = Bound(start == -1 ? eras.At(0) : eras.Find(start)).GetChronologyIndex();
        last = Bound(end == -1 ? eras.At(count ? count - 1 : 0) : eras.Find(end)).GetChronologyIndex();
    }

    bool Contains(const auto* prerequisite) const {
        if (!prerequisite) return true;
        const int chronology = Bound(eras.At(prerequisite->GetEraReference())).GetChronologyIndex();
        return first <= chronology && chronology <= last;
    }
};

void ChangeEraBuildings(GameCore::City::Instance& city, int start, int end, bool wonders, int amount) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    const EraRange range(start, end);
    for (const auto& row : buildings) {
        const auto type = GameCore::BuildingTypes(row->GetCollectionIndex());
        const bool civic = range.Contains(row->GetPrereqCivicReference());
        const bool tech = range.Contains(row->GetPrereqTechReference());
        if (civic && tech && (!wonders || row->IsIsWonder()))
            city.EditBuildQueue().ChangeProductionModifier(type, amount);
    }
}

void ChangeMilitary(GameCore::City::BuildQueue& queue, int start, int end, const std::string& promotion, int amount) {
    const EraRange range(start, end);
    for (const auto& row : GameCore::Definitions::GetUnitDefinitions()) {
        const auto type = GameCore::UnitTypes(row->GetCollectionIndex());
        const auto* formation = row->GetFormationClass();
        if (!formation || Harvest::NameToFormationClassType(GameCore::Utilities::MakeHash(formation)) == 2) continue;
        const bool civic = range.Contains(row->GetPrereqCivicReference());
        const bool tech = range.Contains(row->GetPrereqTechReference());
        const auto* name = row->GetPromotionClass();
        if (name && std::strcmp(promotion.c_str(), "XXX_NO_PROMOTION_CLASS_GIVEN_XXX") != 0 &&
            std::strcmp(promotion.c_str(), name) != 0) continue;
        if (civic && tech) queue.ChangeProductionModifier(type, amount);
    }
}

void ChangePromotion(GameCore::City::BuildQueue& queue, const std::string& tag, GameCore::EraTypes era, int amount) {
    for (const auto& row : GameCore::Definitions::GetUnitDefinitions()) {
        const auto type = GameCore::UnitTypes(row->GetCollectionIndex());
        const auto* name = row->GetPromotionClass();
        if (!name || tag != name) continue;
        const auto& game = Bound(GameCore::Context::Globals::GetContext()).GetStream().game;
        const auto& manager = Bound(GameCore::Unit::Manager::Get(Bound(game.components)));
        if (manager.GetEra(row.get()) == era || era == GameCore::EraTypes(-1))
            queue.ChangeProductionModifier(type, amount);
    }
}

const UnitTraining& Training(GameCore::Player::Instance& player) {
    const auto& units = Bound(player.EditUnits());
    return Initialization::UnitManager::ForPlayer(Bound(units.grants), player.GetID()).training;
}

PlayerUnitProduction& UnitProduction(GameCore::Player::Instance& player) {
    return Training(player).player;
}

template<class Target>
bool ChangeUnits(Target& target, const GameCore::Player::Instance& player,
                 std::span<const GameCore::UnitTypes> units, std::span<const int> amounts, bool remove) {
    for (std::size_t i = 0; i < units.size(); ++i) {
        const auto index = Bound(player.GetUnits()).GetBuildUnit(static_cast<int>(units[i]));
        if (index == -1) continue;
        const auto amount = amounts[i < amounts.size() ? i : 0];
        target.ChangeProductionModifier(GameCore::UnitTypes(index), remove ? negate(amount) : amount);
    }
    return true;
}

template<class Action>
bool DispatchUnitProduction(const GameEffects::ModifierObjectReference& object, Action action) {
    if (!object) return false;
    auto* city = object->TryQueryInterface<GameEffects::ICityInterface>();
    auto* player = object->TryQueryInterface<GameEffects::IPlayerInterface>();
    if (city) {
        auto* instance = city->EditCity();
        return instance && action(instance);
    }
    auto* instance = player ? player->EditPlayer() : nullptr;
    return instance && action(instance);
}

} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344930
bool AdjustAllDistrictProductionModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23449b0
bool AdjustAllDistrictProductionModifier::Apply(CityReference city) {
    city->EditBuildQueue().ChangeDistrictProductionModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23449d0
bool AdjustAllDistrictProductionModifier::Remove(CityReference city) {
    city->EditBuildQueue().ChangeDistrictProductionModifier(Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2353ee0
bool AdjustRiverDistrictProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2353f60
bool AdjustRiverDistrictProduction::Apply(CityReference city) {
    city->EditBuildQueue().ChangeRiverDistrictProductionModifier(m_ProductionModifier);
    return true;
}

// Linux XP2 RVA 0x2353f80
bool AdjustRiverDistrictProduction::Remove(CityReference city) {
    city->EditBuildQueue().ChangeRiverDistrictProductionModifier(
        Simulation::ProductionModifiers::negate(m_ProductionModifier));
    return true;
}

// Linux XP2 RVA 0x2353fc0
bool AdjustRiverWonderProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2354040
bool AdjustRiverWonderProduction::Apply(CityReference city) {
    city->EditBuildQueue().ChangeRiverWonderProductionModifier(m_amount);
    return true;
}

// Linux XP2 RVA 0x2354060
bool AdjustRiverWonderProduction::Remove(CityReference city) {
    city->EditBuildQueue().ChangeRiverWonderProductionModifier(Simulation::ProductionModifiers::negate(m_amount));
    return true;
}

// Linux XP2 RVA 0x235cbd0
bool AdjustWonderProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x235cc50
bool AdjustWonderProduction::Apply(CityReference city) {
    city->EditBuildQueue().ChangeWonderProductionModifier(m_amount);
    return true;
}

// Linux XP2 RVA 0x235cc70
bool AdjustWonderProduction::Remove(CityReference city) {
    city->EditBuildQueue().ChangeWonderProductionModifier(Simulation::ProductionModifiers::negate(m_amount));
    return true;
}

// Linux XP2 RVA 0x23a1980
bool AdjustAllUnitProductionModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a1a00
bool AdjustAllUnitProductionModifier::Apply(CityReference city) {
    city->EditBuildQueue().ChangeCityUnitProductionModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a1a20
bool AdjustAllUnitProductionModifier::Remove(CityReference city) {
    city->EditBuildQueue().ChangeCityUnitProductionModifier(Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23cceb0
bool AdjustAdjacentCityRiverBuildingProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23ccf30
bool AdjustAdjacentCityRiverBuildingProduction::Apply(CityReference city) {
    city->EditBuildQueue().ChangeAdjacentCityRiverBuildingProductionModifier(m_ProductionModifier);
    return true;
}

// Linux XP2 RVA 0x23ccf50
bool AdjustAdjacentCityRiverBuildingProduction::Remove(CityReference city) {
    city->EditBuildQueue().ChangeAdjacentCityRiverBuildingProductionModifier(
        Simulation::ProductionModifiers::negate(m_ProductionModifier));
    return true;
}

// Linux XP2 RVA 0x23ccf90
bool AdjustAdjacentCityRiverDistrictProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cd010
bool AdjustAdjacentCityRiverDistrictProduction::Apply(CityReference city) {
    city->EditBuildQueue().ChangeAdjacentCityRiverDistrictProductionModifier(m_ProductionModifier);
    return true;
}

// Linux XP2 RVA 0x23cd030
bool AdjustAdjacentCityRiverDistrictProduction::Remove(CityReference city) {
    city->EditBuildQueue().ChangeAdjacentCityRiverDistrictProductionModifier(
        Simulation::ProductionModifiers::negate(m_ProductionModifier));
    return true;
}

// Linux XP2 RVA 0x23cf430
bool AdjustCityStrategicResourceRequirementModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iDelta = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cf4b0
bool AdjustCityStrategicResourceRequirementModifier::Apply(CityReference city) {
    city->EditBuildQueue().ChangeStrategicResourceRequirementModifier(m_iDelta);
    return true;
}

// Linux XP2 RVA 0x23cf4d0
bool AdjustCityStrategicResourceRequirementModifier::Remove(CityReference city) {
    city->EditBuildQueue().ChangeStrategicResourceRequirementModifier(
        Simulation::ProductionModifiers::negate(m_iDelta));
    return true;
}

// Linux XP2 RVA 0x23a16b0
bool AdjustAllBuildingProductionModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_bIsWonder = args.GetBooleanValue("IsWonder", true);
    return true;
}

// Linux XP2 RVA 0x23a1760
bool AdjustAllBuildingProductionModifier::Apply(CityReference city) {
    auto& queue = city->EditBuildQueue();
    if (m_bIsWonder) queue.ChangeBuildingProductionModifier(m_Amount);
    else queue.ChangeBuildingNonWonderProductionModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a1790
bool AdjustAllBuildingProductionModifier::Remove(CityReference city) {
    auto& queue = city->EditBuildQueue();
    if (m_bIsWonder) queue.ChangeBuildingProductionModifier(Simulation::ProductionModifiers::negate(m_Amount));
    else queue.ChangeBuildingNonWonderProductionModifier(Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2347420
bool AdjustCityProductionBuilding::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23474b0
bool AdjustCityProductionBuilding::Apply(CityReference city) {
    if (city) city->ChangeBuildingProductionBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23474d0
bool AdjustCityProductionBuilding::Remove(CityReference city) {
    if (city) city->ChangeBuildingProductionBonus(Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2347510
bool AdjustCityProductionDistrict::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2347590
bool AdjustCityProductionDistrict::Apply(CityReference city) {
    if (city) city->ChangeDistrictProductionBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23475b0
bool AdjustCityProductionDistrict::Remove(CityReference city) {
    if (city) city->ChangeDistrictProductionBonus(Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23475f0
bool AdjustCityProductionUnit::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2347670
bool AdjustCityProductionUnit::Apply(CityReference city) {
    if (city) city->ChangeUnitProductionBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2347690
bool AdjustCityProductionUnit::Remove(CityReference city) {
    if (city) city->ChangeUnitProductionBonus(Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23cfce0
bool AdjustDistrictAdjacentNaturalWonderProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Feature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23cfda0
bool AdjustDistrictAdjacentNaturalWonderProduction::Apply(CityReference city) {
    if (m_Feature != GameCore::FeatureTypes(-1))
        city->EditBuildQueue().ChangeDistrictAdjacentNaturalWonderProductionModifier(m_ProductionModifier, m_Feature);
    return true;
}

// Linux XP2 RVA 0x23cfdd0
bool AdjustDistrictAdjacentNaturalWonderProduction::Remove(CityReference city) {
    if (m_Feature != GameCore::FeatureTypes(-1))
        city->EditBuildQueue().ChangeDistrictAdjacentNaturalWonderProductionModifier(
            Simulation::ProductionModifiers::negate(m_ProductionModifier), m_Feature);
    return true;
}

// Linux XP2 RVA 0x23d8880
bool AdjustWonderAdjacentNaturalWonderProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Feature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d8940
bool AdjustWonderAdjacentNaturalWonderProduction::Apply(CityReference city) {
    if (m_Feature != GameCore::FeatureTypes(-1))
        city->EditBuildQueue().ChangeWonderAdjacentNaturalWonderProductionModifier(m_amount, m_Feature);
    return true;
}

// Linux XP2 RVA 0x23d8970
bool AdjustWonderAdjacentNaturalWonderProduction::Remove(CityReference city) {
    if (m_Feature != GameCore::FeatureTypes(-1))
        city->EditBuildQueue().ChangeWonderAdjacentNaturalWonderProductionModifier(
            Simulation::ProductionModifiers::negate(m_amount), m_Feature);
    return true;
}

// Linux XP2 RVA 0x23cff30
bool AdjustDistrictBuildingProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_DistrictType = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23cfff0
bool AdjustDistrictBuildingProduction::Apply(CityReference city) {
    if (m_DistrictType != GameCore::DistrictTypes(-1))
        city->EditBuildQueue().AddDistrictBuildingModifier(m_DistrictType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d0020
bool AdjustDistrictBuildingProduction::Remove(CityReference city) {
    if (m_DistrictType != GameCore::DistrictTypes(-1))
        city->EditBuildQueue().RemoveDistrictBuildingModifier(m_DistrictType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2344c20
bool AdjustAllProjectsProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2344ca0
bool AdjustAllProjectsProduction::Apply(CityReference city) {
    Simulation::ProductionModifiers::ChangeProjects(*city, m_Amount, false);
    return true;
}

// Linux XP2 RVA 0x2344d30
bool AdjustAllProjectsProduction::Remove(CityReference city) {
    Simulation::ProductionModifiers::ChangeProjects(*city, Simulation::ProductionModifiers::negate(m_Amount), false);
    return true;
}

// Linux XP2 RVA 0x23540a0
bool AdjustSpaceRaceProjectsProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2354120
bool AdjustSpaceRaceProjectsProduction::Apply(CityReference city) {
    Simulation::ProductionModifiers::ChangeProjects(*city, m_Amount, true);
    return true;
}

// Linux XP2 RVA 0x23541b0
bool AdjustSpaceRaceProjectsProduction::Remove(CityReference city) {
    Simulation::ProductionModifiers::ChangeProjects(*city, Simulation::ProductionModifiers::negate(m_Amount), true);
    return true;
}

// Linux XP2 RVA 0x23a84f0
bool AdjustProjectProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ProjectType = GameCore::ProjectTypes(
        args.GetDefinitionIndex("ProjectType", GameCore::Definitions::GetProjectDefinitions(), UINT32_MAX));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a85b0
bool AdjustProjectProduction::Apply(CityReference city) {
    if (m_ProjectType != GameCore::ProjectTypes(-1))
        city->EditBuildQueue().ChangeProductionModifier(m_ProjectType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a85e0
bool AdjustProjectProduction::Remove(CityReference city) {
    if (m_ProjectType != GameCore::ProjectTypes(-1))
        city->EditBuildQueue().ChangeProductionModifier(m_ProjectType,
            Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x234a8a0
bool AdjustDistrictProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234a960
bool AdjustDistrictProduction::Apply(CityReference city) {
    auto& queue = city->EditBuildQueue();
    const auto& player = Simulation::Modifiers::CityEffectOwner(city->GetOwner());
    const auto& districts = Simulation::ProductionModifiers::Bound(player.GetDistricts());
    m_District = GameCore::DistrictTypes(districts.GetBuildDistrict(int(m_District)));
    if (m_District != GameCore::DistrictTypes(-1))
        queue.ChangeProductionModifier(m_District, m_ProductionModifier);
    return true;
}

// Linux XP2 RVA 0x234a9c0
bool AdjustDistrictProduction::Remove(CityReference city) {
    auto& queue = city->EditBuildQueue();
    const auto& player = Simulation::Modifiers::CityEffectOwner(city->GetOwner());
    const auto& districts = Simulation::ProductionModifiers::Bound(player.GetDistricts());
    m_District = GameCore::DistrictTypes(districts.GetBuildDistrict(int(m_District)));
    if (m_District != GameCore::DistrictTypes(-1))
        queue.ChangeProductionModifier(m_District, Simulation::ProductionModifiers::negate(m_ProductionModifier));
    return true;
}

// Linux XP2 RVA 0x2344a10
bool AdjustAllDistrictsProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_NotSpecialty = args.GetBooleanValue("NotSpecialty", false);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2344ac0
bool AdjustAllDistrictsProduction::Apply(CityReference city) {
    for (const auto& row : GameCore::Definitions::GetDistrictDefinitions()) {
        if (row && (!m_NotSpecialty || !row->IsRequiresPopulation()))
            city->EditBuildQueue().ChangeProductionModifier(GameCore::DistrictTypes(row->GetCollectionIndex()), m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x2344b60
bool AdjustAllDistrictsProduction::Remove(CityReference city) {
    // XP2 reverses the population test on removal (0x2344bb9).
    for (const auto& row : GameCore::Definitions::GetDistrictDefinitions()) {
        if (row && (!m_NotSpecialty || row->IsRequiresPopulation()))
            city->EditBuildQueue().ChangeProductionModifier(GameCore::DistrictTypes(row->GetCollectionIndex()),
                Simulation::ProductionModifiers::negate(m_Amount));
    }
    return true;
}

// Linux XP2 RVA 0x246e630
AdjustBuildingProduction::AdjustBuildingProduction() = default;

// Linux XP2 RVA 0x2344fa0
bool AdjustBuildingProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));

    ArgumentProcessor::ArgumentIndexList buildings;
    const auto end = args.GetDefinitionIndices("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), buildings);
    m_Buildings.clear();
    m_Buildings.reserve(buildings.size());
    for (auto it = buildings.begin(); it != end; ++it)
        m_Buildings.push_back(GameCore::BuildingTypes(*it));

    ArgumentProcessor::ArgumentIndexList districts;
    const auto last = args.GetDefinitionIndices("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), districts);
    m_Districts.clear();
    m_Districts.reserve(districts.size());
    for (auto it = districts.begin(); it != last; ++it)
        m_Districts.push_back(GameCore::DistrictTypes(*it));
    return true;
}

// Linux XP2 RVA 0x2345150
bool AdjustBuildingProduction::Apply(CityReference city) {
    Simulation::ProductionModifiers::ChangeBuildings(*city, m_Districts, m_Buildings, m_ProductionModifier, false);
    return true;
}

// Linux XP2 RVA 0x23452a0
bool AdjustBuildingProduction::Remove(CityReference city) {
    Simulation::ProductionModifiers::ChangeBuildings(*city, m_Districts, m_Buildings, m_ProductionModifier, true);
    return true;
}

// Linux XP2 RVA 0x235c720
bool AdjustWonderEraProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_bIsWonder = args.GetBooleanValue("IsWonder", false);
    m_StartEra = static_cast<int>(
        args.GetDefinitionIndex("StartEra", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    m_EndEra = static_cast<int>(
        args.GetDefinitionIndex("EndEra", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x235c840
bool AdjustWonderEraProduction::Apply(CityReference city) {
    Simulation::ProductionModifiers::ChangeEraBuildings(*city, m_StartEra, m_EndEra, m_bIsWonder, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x235c9f0
bool AdjustWonderEraProduction::Remove(CityReference city) {
    Simulation::ProductionModifiers::ChangeEraBuildings(*city, m_StartEra, m_EndEra, m_bIsWonder,
        Simulation::ProductionModifiers::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23459f0
bool AdjustCityAllMilitaryUnitsProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_StartEra = static_cast<int>(
        args.GetDefinitionIndex("StartEra", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    m_EndEra = static_cast<int>(
        args.GetDefinitionIndex("EndEra", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    m_PromotionClass = args.GetStringValue("PromotionClass", "XXX_NO_PROMOTION_CLASS_GIVEN_XXX");
    return true;
}

// Linux XP2 RVA 0x2345ba0
bool AdjustCityAllMilitaryUnitsProduction::Apply(CityReference city) {
    Simulation::ProductionModifiers::ChangeMilitary(city->EditBuildQueue(), m_StartEra, m_EndEra, m_PromotionClass, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2345de0
bool AdjustCityAllMilitaryUnitsProduction::Remove(CityReference city) {
    Simulation::ProductionModifiers::ChangeMilitary(city->EditBuildQueue(), m_StartEra, m_EndEra, m_PromotionClass,
        Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2356ac0
bool AdjustUnitDomainProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Domain = args.GetStringValue("Domain", "");
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2356c00
bool AdjustUnitDomainProduction::Apply(CityReference city) {
    Simulation::ProductionModifiers::ChangeDomain(city->EditBuildQueue(), m_Domain, m_Amount, false);
    return true;
}

// Linux XP2 RVA 0x2356d00
bool AdjustUnitDomainProduction::Remove(CityReference city) {
    Simulation::ProductionModifiers::ChangeDomain(city->EditBuildQueue(), m_Domain,
        Simulation::ProductionModifiers::negate(m_Amount), false);
    return true;
}

// Linux XP2 RVA 0x23463c0
bool AdjustCityCorpsArmyProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_UnitDomain = args.GetStringValue("UnitDomain", "");
    return true;
}

// Linux XP2 RVA 0x2346500
bool AdjustCityCorpsArmyProduction::Apply(CityReference city) {
    Simulation::ProductionModifiers::ChangeDomain(city->EditBuildQueue(), m_UnitDomain, m_amount, true);
    return true;
}

// Linux XP2 RVA 0x2346600
bool AdjustCityCorpsArmyProduction::Remove(CityReference city) {
    Simulation::ProductionModifiers::ChangeDomain(city->EditBuildQueue(), m_UnitDomain,
        Simulation::ProductionModifiers::negate(m_amount), true);
    return true;
}

// Linux XP2 RVA 0x235b960
bool AdjustUnitTagEraProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ClassTag = args.GetStringValue("UnitPromotionClass", "");
    m_EraType = GameCore::EraTypes(
        args.GetDefinitionIndex("EraType", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x235bad0
bool AdjustUnitTagEraProduction::Apply(CityReference city) {
    Simulation::ProductionModifiers::ChangePromotion(city->EditBuildQueue(), m_ClassTag, m_EraType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x235bbf0
bool AdjustUnitTagEraProduction::Remove(CityReference city) {
    Simulation::ProductionModifiers::ChangePromotion(city->EditBuildQueue(), m_ClassTag, m_EraType,
        Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x24c59c0
AdjustUnitProduction::AdjustUnitProduction() = default;

// Linux XP2 RVA 0x235a230
bool AdjustUnitProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    ArgumentProcessor::ArgumentIndexList units;
    const auto end = args.GetDefinitionIndices("UnitType", GameCore::Definitions::GetUnitDefinitions(), units);
    m_Units.clear();
    m_Units.reserve(units.size());
    for (auto it = units.begin(); it != end; ++it)
        m_Units.push_back(GameCore::UnitTypes(*it));

    std::array<int, 32> amounts;
    const auto last = args.GetNumericValues("Amount", amounts);
    m_ProductionModifiers.clear();
    m_ProductionModifiers.reserve(amounts.size());
    for (auto it = amounts.begin(); it != last; ++it)
        m_ProductionModifiers.push_back(GameCore::FixedPoint::AsInt(*it));
    return true;
}

// Linux XP2 RVA 0x235a390
void AdjustUnitProduction::AttachModifier(int) {}

// Linux XP2 RVA 0x235a3a0
void AdjustUnitProduction::DetachModifier(int) {}

// Linux XP2 RVA 0x24334f0
void AdjustUnitProduction::BeforeUpdate(int) {}

// Linux XP2 RVA 0x2433500
void AdjustUnitProduction::AfterUpdate(int) {}

// Linux XP2 RVA 0x2433510
bool AdjustUnitProduction::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x235a3b0
bool AdjustUnitProduction::Apply(const ModifierObjectReference& object, int) {
    return Simulation::ProductionModifiers::DispatchUnitProduction(object, [this](auto* target) { return Apply(target); });
}

// Linux XP2 RVA 0x235a420
bool AdjustUnitProduction::Apply(CityReference city) {
    if (!m_ProductionModifiers.size()) return false;
    auto& queue = city->EditBuildQueue();
    const auto& player = Simulation::Modifiers::CityEffectOwner(city->GetOwner());
    return Simulation::ProductionModifiers::ChangeUnits(queue, player, m_Units, m_ProductionModifiers, false);
}

// Linux XP2 RVA 0x235a500
bool AdjustUnitProduction::Apply(PlayerReference player) {
    if (!m_ProductionModifiers.size()) return false;
    auto& production = Simulation::ProductionModifiers::UnitProduction(*player);
    return Simulation::ProductionModifiers::ChangeUnits(production, *player, m_Units, m_ProductionModifiers, false);
}

// Linux XP2 RVA 0x235a5d0
bool AdjustUnitProduction::Remove(const ModifierObjectReference& object, int) {
    return Simulation::ProductionModifiers::DispatchUnitProduction(object, [this](auto* target) { return Remove(target); });
}

// Linux XP2 RVA 0x235a640
bool AdjustUnitProduction::Remove(CityReference city) {
    if (!m_ProductionModifiers.size()) return false;
    auto& queue = city->EditBuildQueue();
    const auto& player = Simulation::Modifiers::CityEffectOwner(city->GetOwner());
    return Simulation::ProductionModifiers::ChangeUnits(queue, player, m_Units, m_ProductionModifiers, true);
}

// Linux XP2 RVA 0x235a730
bool AdjustUnitProduction::Remove(PlayerReference player) {
    if (!m_ProductionModifiers.size()) return false;
    auto& production = Simulation::ProductionModifiers::UnitProduction(*player);
    return Simulation::ProductionModifiers::ChangeUnits(production, *player, m_Units, m_ProductionModifiers, true);
}

// Linux XP2 RVA 0x234b8b0
bool AdjustExtraUnitCopy::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Unit = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234b970
void AdjustExtraUnitCopy::AttachModifier(int) {}

// Linux XP2 RVA 0x234b980
void AdjustExtraUnitCopy::DetachModifier(int) {}

// Linux XP2 RVA 0x2431b20
void AdjustExtraUnitCopy::BeforeUpdate(int) {}

// Linux XP2 RVA 0x2431b30
void AdjustExtraUnitCopy::AfterUpdate(int) {}

// Linux XP2 RVA 0x2431b40
bool AdjustExtraUnitCopy::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234b990
bool AdjustExtraUnitCopy::Apply(const ModifierObjectReference& object, int) {
    return Simulation::ProductionModifiers::DispatchUnitProduction(object, [this](auto* target) { return Apply(target); });
}

// Linux XP2 RVA 0x234ba00
bool AdjustExtraUnitCopy::Apply(CityReference city) {
    city->EditBuildQueue().ChangeExtraUnitCopy(int(m_Unit), m_Amount);
    return true;
}

// Linux XP2 RVA 0x234ba20
bool AdjustExtraUnitCopy::Apply(PlayerReference player) {
    Simulation::ProductionModifiers::UnitProduction(*player).ChangeExtraUnitCopy(int(m_Unit), m_Amount);
    return true;
}

// Linux XP2 RVA 0x234ba40
bool AdjustExtraUnitCopy::Remove(const ModifierObjectReference& object, int) {
    return Simulation::ProductionModifiers::DispatchUnitProduction(object, [this](auto* target) { return Remove(target); });
}

// Linux XP2 RVA 0x234bab0
bool AdjustExtraUnitCopy::Remove(CityReference city) {
    city->EditBuildQueue().ChangeExtraUnitCopy(int(m_Unit), Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x234bad0
bool AdjustExtraUnitCopy::Remove(PlayerReference player) {
    Simulation::ProductionModifiers::UnitProduction(*player).ChangeExtraUnitCopy(int(m_Unit), Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x234bb40
bool AdjustExtraUnitCopyTag::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Tag = args.GetStringValue("Tag", "");
    return true;
}

// Linux XP2 RVA 0x234bc80
void AdjustExtraUnitCopyTag::AttachModifier(int) {}

// Linux XP2 RVA 0x234bc90
void AdjustExtraUnitCopyTag::DetachModifier(int) {}

// Linux XP2 RVA 0x2431b80
void AdjustExtraUnitCopyTag::BeforeUpdate(int) {}

// Linux XP2 RVA 0x2431b90
void AdjustExtraUnitCopyTag::AfterUpdate(int) {}

// Linux XP2 RVA 0x2431ba0
bool AdjustExtraUnitCopyTag::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234bca0
bool AdjustExtraUnitCopyTag::Apply(const ModifierObjectReference& object, int) {
    return Simulation::ProductionModifiers::DispatchUnitProduction(object, [this](auto* target) { return Apply(target); });
}

// Linux XP2 RVA 0x234bd10
bool AdjustExtraUnitCopyTag::Apply(CityReference city) {
    city->EditBuildQueue().ChangeExtraUnitCopyTag(m_Tag, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234bd80
bool AdjustExtraUnitCopyTag::Apply(PlayerReference player) {
    const auto& training = Simulation::ProductionModifiers::Training(*player);
    training.player.ChangeExtraUnitCopyTag(m_Tag, m_Amount, training.definitions,
        Simulation::ProductionModifiers::Bound(training.tags));
    return true;
}

// Linux XP2 RVA 0x234bdf0
bool AdjustExtraUnitCopyTag::Remove(const ModifierObjectReference& object, int) {
    return Simulation::ProductionModifiers::DispatchUnitProduction(object, [this](auto* target) { return Remove(target); });
}

// Linux XP2 RVA 0x234be60
bool AdjustExtraUnitCopyTag::Remove(CityReference city) {
    city->EditBuildQueue().ChangeExtraUnitCopyTag(m_Tag, Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x234bed0
bool AdjustExtraUnitCopyTag::Remove(PlayerReference player) {
    const auto& training = Simulation::ProductionModifiers::Training(*player);
    training.player.ChangeExtraUnitCopyTag(m_Tag, Simulation::ProductionModifiers::negate(m_Amount), training.definitions,
        Simulation::ProductionModifiers::Bound(training.tags));
    return true;
}

// Linux XP2 RVA 0x2369e00
bool GrantCityYieldBuildingCreated::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bIncludeWonder = args.GetBooleanValue("IncludeWonder", true);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_BuildingProductionPercent = GameCore::FixedPoint::AsInt(args.GetNumericValue("BuildingProductionPercent", 0));
    return true;
}

// Linux XP2 RVA 0x2369ef0
bool GrantCityYieldBuildingCreated::Apply(CityReference city) {
    city->ChangeYieldPerBuildingComplete(m_Yield, m_BuildingProductionPercent);
    if (m_bIncludeWonder) city->ChangeYieldPerWonderComplete(m_Yield, m_BuildingProductionPercent);
    return true;
}

// Linux XP2 RVA 0x2369f30
bool GrantCityYieldBuildingCreated::Remove(CityReference city) {
    city->ChangeYieldPerBuildingComplete(m_Yield, Simulation::ProductionModifiers::negate(m_BuildingProductionPercent));
    if (m_bIncludeWonder) city->ChangeYieldPerWonderComplete(m_Yield, Simulation::ProductionModifiers::negate(m_BuildingProductionPercent));
    return true;
}

// Linux XP2 RVA 0x24e3f00
GrantCityYieldUnitCreated::GrantCityYieldUnitCreated() = default;

// Linux XP2 RVA 0x2369f90
bool GrantCityYieldUnitCreated::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), 0));
    m_UnitProductionPercent = GameCore::FixedPoint::AsInt(args.GetNumericValue("UnitProductionPercent", 0));
    return true;
}

// Linux XP2 RVA 0x236a050
bool GrantCityYieldUnitCreated::Apply(CityReference city) {
    city->ChangeYieldPerUnitComplete(m_Yield, m_UnitProductionPercent);
    return true;
}

// Linux XP2 RVA 0x236a070
bool GrantCityYieldUnitCreated::Remove(CityReference city) {
    city->ChangeYieldPerUnitComplete(m_Yield, int(0u - unsigned(m_UnitProductionPercent)));
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::ProductionModifiers {

namespace {

Index CityCenter(const GameCore::City::BuildQueue& queue) {
    const auto& work = Bound(queue.effects.buildings);
    if (work.wonders) {
        const auto& sites = *work.wonders;
        return sites.world.builder.yields.map.GetPlotIndex(sites.city.identity.location);
    }
    if (work.city && work.game && work.game->grants.game.map)
        return work.game->grants.game.map->GetPlotIndex(work.city->identity.location);
    if (queue.effects.districts) return queue.effects.districts->center;
    for (const auto& def : work.definitions) {
        if (def.completion && def.completion->work) return def.completion->work->center;
    }
    return -1;
}

// CanConstruct uses resolved references. The grant checks the prerequisite names
// independently, including names for which there is no corresponding definition.
bool KnowsPrerequisite(const BuildingProduction& work, const BuildingDefinition& def, bool civic) {
    const auto& name = civic ? def.prerequisite_civic_name : def.prerequisite_tech_name;
    auto index = civic ? def.civic : def.technology;
    if (!name && index == -1) return true;
    const auto* game = work.wonders ? &work.wonders->world.builder.game : work.game;
    if (name) {
        const auto hash = GameCore::Utilities::MakeHash(name->c_str());
        const auto hashes = civic ? work.civic_hashes : work.tech_hashes;
        if (civic && hashes.empty() && game) {
            const auto& definitions = game->grants.civics.definitions;
            const auto row = std::ranges::find_if(definitions, [&](const auto& entry) {
                return entry.present && GameEffects::Effects::GrantFreeCheapestBuilding::MatchesCivic(entry.hash, hash);
            });
            if (row == definitions.end()) return false;
            index = static_cast<Index>(row - definitions.begin());
        } else {
            const auto matches = civic ? GameEffects::Effects::GrantFreeCheapestBuilding::MatchesCivic :
                GameEffects::Effects::GrantFreeCheapestBuilding::MatchesTech;
            const auto row = std::ranges::find_if(hashes, [&](auto candidate) { return matches(candidate, hash); });
            if (row == hashes.end()) return false;
            index = static_cast<Index>(row - hashes.begin());
        }
    }
    const auto& knows = civic ? work.has_civic : work.has_tech;
    if (knows) return knows(index);
    const auto* city = work.wonders ? &work.wonders->city : work.city;
    if (!city || !game) return false;
    const auto& grants = game->grants;
    const auto owner = grants.players.find(city->key.owner);
    if (owner == grants.players.end()) return false;
    return civic ? owner->second.culture.HasCivic(grants.civics, index) :
        owner->second.techs.HasTech(grants.techs, index);
}

} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236a170
bool GrantFreeBuilding::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Building = GameCore::BuildingTypes(
        args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    m_bIgnorePrereqs = args.GetBooleanValue("IgnorePrereqs", true);
    return true;
}

// Linux XP2 RVA 0x236a210
bool GrantFreeBuilding::Apply(CityReference city) {
    auto& queue = city->EditBuildQueue();
    const Simulation::ConstructionOptions options{false, m_bIgnorePrereqs, m_bIgnorePrereqs, true};
    if (queue.CanConstruct(int(m_Building), Simulation::ProductionModifiers::CityCenter(queue), false, options))
        queue.CreateBuilding(int(m_Building), -1, 100, true, false);
    return false;
}

// Linux XP2 RVA 0x236a2b0
bool GrantFreeBuilding::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x236a2c0
bool GrantFreeBuilding::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236a2f0
bool GrantFreeBuildingIgnore::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Building = GameCore::BuildingTypes(
        args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x236a360
bool GrantFreeBuildingIgnore::Apply(CityReference city) {
    auto& queue = city->EditBuildQueue();
    const Simulation::ConstructionOptions options{true, true, true, true};
    if (queue.CanConstruct(int(m_Building), Simulation::ProductionModifiers::CityCenter(queue), false, options))
        queue.CreateBuilding(int(m_Building), -1, 100, true, true);
    return false;
}

// Linux XP2 RVA 0x236a400
bool GrantFreeBuildingIgnore::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x236a410
bool GrantFreeBuildingIgnore::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236a440
bool GrantFreeCheapestBuilding::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23fcdb0
bool GrantFreeCheapestBuilding::MatchesCivic(std::uint32_t candidate, std::uint32_t hash) {
    return candidate == hash;
}

// Linux XP2 RVA 0x23fcdd0
bool GrantFreeCheapestBuilding::MatchesTech(std::uint32_t candidate, std::uint32_t hash) {
    return candidate == hash;
}

// Linux XP2 RVA 0x236a4c0
bool GrantFreeCheapestBuilding::Apply(CityReference city) {
    auto& queue = city->EditBuildQueue();
    const auto& work = Simulation::ProductionModifiers::Bound(queue.effects.buildings);
    std::vector<Simulation::ProductionModifiers::Index> selected;
    for (Simulation::ProductionModifiers::Index pass = 0; pass < m_Amount; ++pass) {
        Simulation::ProductionModifiers::Index best = -1, cost = -1;
        for (std::size_t i = 0; i < work.definitions.size(); ++i) {
            const auto& def = work.definitions[i];
            const auto index = static_cast<Simulation::ProductionModifiers::Index>(i);
            if (!def.completion || def.completion->buildings.HasBuilding(index)) continue;
            if (std::ranges::find(selected, index) != selected.end()) continue;
            if (!queue.CanConstruct(index, Simulation::ProductionModifiers::CityCenter(queue))) continue;
            if (!Simulation::ProductionModifiers::KnowsPrerequisite(work, def, true) || !Simulation::ProductionModifiers::KnowsPrerequisite(work, def, false)) continue;
            if (def.max_world != -1 || def.max_player != -1 || def.rules.wonder) continue;
            const auto candidate = def.completion->definition_cost;
            if (cost < 0 || candidate < cost) {
                best = index;
                cost = candidate;
            }
        }
        selected.push_back(best);
    }
    const auto center = Simulation::ProductionModifiers::CityCenter(queue);
    for (const auto index : selected) {
        if (index != -1) queue.CreateBuilding(index, center, 100, false, false);
    }
    return false;
}

// Linux XP2 RVA 0x236a970
bool GrantFreeCheapestBuilding::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x236a980
bool GrantFreeCheapestBuilding::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23468c0
bool AdjustCityExtraDistricts::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2346940
bool AdjustCityExtraDistricts::Apply(CityReference city) {
    Simulation::ProductionModifiers::Bound(city->EditDistricts().production).ChangeExtraDistricts(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2346960
bool AdjustCityExtraDistricts::Remove(CityReference city) {
    Simulation::ProductionModifiers::Bound(city->EditDistricts().production).ChangeExtraDistricts(
        Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a8300
bool AdjustPlayerUnitProjectPercent::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a8380
bool AdjustPlayerUnitProjectPercent::Apply(PlayerReference player) {
    player->EditUnitModifiedProjectPercent(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23a83a0
bool AdjustPlayerUnitProjectPercent::Remove(PlayerReference player) {
    player->EditUnitModifiedProjectPercent(Simulation::ProductionModifiers::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x2351f80
bool AdjustPlayerUnitWonderPercent::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2352000
bool AdjustPlayerUnitWonderPercent::Apply(PlayerReference player) {
    player->EditUnitModifiedWonderPercent(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2352020
bool AdjustPlayerUnitWonderPercent::Remove(PlayerReference player) {
    player->EditUnitModifiedWonderPercent(Simulation::ProductionModifiers::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x235c280
bool AdjustValidFeaturesDistricts::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_Feature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x235c330
bool AdjustValidFeaturesDistricts::Apply(CityReference city) {
    city->EditBuildQueue().SetModifierValidFeatureDistricts(int(m_District), int(m_Feature));
    return true;
}

// Linux XP2 RVA 0x235c350
bool AdjustValidFeaturesDistricts::Remove(CityReference city) {
    city->EditBuildQueue().RemoveModifierValidFeatureDistricts(int(m_District), int(m_Feature));
    return true;
}

// Linux XP2 RVA 0x23d0070
bool AdjustDistrictPrereq::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eDistrict = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_eCivic = GameCore::CivicTypes(
        args.GetDefinitionIndex("CivicType", GameCore::Definitions::GetCivicDefinitions(), -1));
    m_eTech = GameCore::TechTypes(
        args.GetDefinitionIndex("TechType", GameCore::Definitions::GetTechnologyDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23d0150
bool AdjustDistrictPrereq::Apply(PlayerReference player) {
    if (int(m_eCivic) != -1) player->EditDistricts()->SetDistrictUnlockCivic(m_eDistrict, m_eCivic);
    if (int(m_eTech) != -1) player->EditDistricts()->SetDistrictUnlockTech(m_eDistrict, m_eTech);
    return true;
}

// Linux XP2 RVA 0x23d01a0
bool AdjustDistrictPrereq::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x23d01b0
bool AdjustDistrictPrereq::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x236fdd0
bool PlayerAdjustEnvoysNonSpecialty::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236fe50
bool PlayerAdjustEnvoysNonSpecialty::Apply(PlayerReference player) {
    player->EditDistricts()->ChangeEnvoysNonSpecialty(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x236fe70
bool PlayerAdjustEnvoysNonSpecialty::Remove(PlayerReference player) {
    player->EditDistricts()->ChangeEnvoysNonSpecialty(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x236ffb0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x236ffd0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Apply(PlayerReference player) {
    player->EditDistricts()->AddFreeBuildingWhenSpecialtyDistrictConstructed();
    return true;
}

// Linux XP2 RVA 0x236fff0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Remove(PlayerReference player) {
    player->EditDistricts()->RemoveFreeBuildingWhenSpecialtyDistrictConstructed();
    return true;
}

// Linux XP2 RVA 0x2370030
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23700a0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Apply(PlayerReference player) {
    player->EditDistricts()->ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(int(m_District), 1);
    return true;
}

// Linux XP2 RVA 0x23700c0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Remove(PlayerReference player) {
    player->EditDistricts()->ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(int(m_District), -1);
    return true;
}

// Linux XP2 RVA 0x2370240
bool PlayerAdjustSpecificDistrictGrantEnvoys::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2370300
bool PlayerAdjustSpecificDistrictGrantEnvoys::Apply(PlayerReference player) {
    player->EditDistricts()->ChangeSpecificDistrictGrantEnvoys(int(m_District), m_Amount);
    return true;
}

// Linux XP2 RVA 0x2370320
bool PlayerAdjustSpecificDistrictGrantEnvoys::Remove(PlayerReference player) {
    player->EditDistricts()->ChangeSpecificDistrictGrantEnvoys(int(m_District), Simulation::ProductionModifiers::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x2370840
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_DistrictType = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_UnitPromotionClassTypes = GameCore::UnitPromotionClassTypes(
        args.GetDefinitionIndex("UnitPromotionClass", GameCore::Definitions::GetUnitPromotionClassDefinitions(), -1));
    m_UnitAbilityType = GameCore::UnitAbilityTypes(
        args.GetDefinitionIndex("UnitAbilityType", GameCore::Definitions::GetUnitAbilityDefinitions(), -1));
    return int(m_DistrictType) != -1 && int(m_UnitPromotionClassTypes) != -1;
}

// Linux XP2 RVA 0x2370930
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Apply(PlayerReference player) {
    player->EditDistricts()->AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        m_UnitAbilityType, m_DistrictType, m_UnitPromotionClassTypes);
    return true;
}

// Linux XP2 RVA 0x2370960
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Remove(PlayerReference player) {
    player->EditDistricts()->RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(
        m_UnitAbilityType, m_DistrictType, m_UnitPromotionClassTypes);
    return true;
}

// Linux XP2 RVA 0x2370a20
bool PlayerDistrictCreateUnit::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_UnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    m_DistrictType = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2370ad0
bool PlayerDistrictCreateUnit::Apply(PlayerReference player) {
    m_UnitType = GameCore::UnitTypes(player->GetUnits()->GetBuildUnit(int(m_UnitType)));
    if (int(m_UnitType) != -1) player->EditDistricts()->AddDistrictCreateUnit(m_DistrictType, m_UnitType);
    return false;
}

// Linux XP2 RVA 0x2370b20
bool PlayerDistrictCreateUnit::Remove(PlayerReference player) {
    player->EditDistricts()->RemoveDistrictCreateUnit(m_DistrictType);
    return false;
}

// Linux XP2 RVA 0x2370bc0
bool PlayerDistrictCreateYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    m_DistrictType = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_ImprovementType = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));
    m_YieldBasedOnAppeal = args.GetBooleanValue("YieldBasedOnAppeal", false);
    m_MustReplaceImprovement = args.GetBooleanValue("MustReplaceImprovement", false);
    return m_Amount != 0 && int(m_Yield) != -1;
}

// Linux XP2 RVA 0x2370d60
bool PlayerDistrictCreateYield::Apply(PlayerReference player) {
    player->EditDistricts()->AddDistrictCreateYield(m_Yield, m_DistrictType, m_Amount,
        m_YieldBasedOnAppeal, m_MustReplaceImprovement, m_ImprovementType);
    return false;
}

// Linux XP2 RVA 0x2370da0
bool PlayerDistrictCreateYield::Remove(PlayerReference player) {
    player->EditDistricts()->RemoveDistrictCreateYield(m_Yield, m_DistrictType);
    return false;
}

// Linux XP2 RVA 0x23aecd0
bool PlayerUnitBuildDisabled::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_UnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23aed40
bool PlayerUnitBuildDisabled::Apply(PlayerReference player) {
    if (int(m_UnitType) != -1) Simulation::ProductionModifiers::UnitProduction(*player).SetBuildDisabled(int(m_UnitType), true);
    return true;
}

// Linux XP2 RVA 0x23aed70
bool PlayerUnitBuildDisabled::Remove(PlayerReference player) {
    if (int(m_UnitType) != -1) Simulation::ProductionModifiers::UnitProduction(*player).SetBuildDisabled(int(m_UnitType), false);
    return true;
}

// Linux XP2 RVA 0x23d2ec0
bool AdjustPlayerBuffUnitProductionYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eProductionYield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d2f80
bool AdjustPlayerBuffUnitProductionYield::Apply(PlayerReference player) {
    auto& units = Simulation::ProductionModifiers::UnitProduction(*player);
    units.SetFavoredProductionYield(Simulation::PurchaseYield(m_eProductionYield));
    units.ChangeFavoredProductionYieldModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d2fc0
bool AdjustPlayerBuffUnitProductionYield::Remove(PlayerReference player) {
    auto& units = Simulation::ProductionModifiers::UnitProduction(*player);
    units.SetFavoredProductionYield(Simulation::PurchaseYield::none);
    units.ChangeFavoredProductionYieldModifier(Simulation::ProductionModifiers::negate(m_iAmount));
    return true;
}

// Linux XP2 RVA 0x23d3000
bool AdjustPlayerBuffUnitProductionYield::SupportsRemove() const {
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::ProductionModifiers {

namespace {
void ChangeBan(GameCore::Player::Instance& player, int building, int district, int project,
               bool districtBuildings, bool ban) {
    if (building == -1 && district == -1 && project == -1) return;
    auto& cities = Bound(player.EditCities());
    auto& rules = Bound(player.roster).player.world.city_rules.at(player.GetID());
    if (building != -1) {
        Bound(rules.buildings).SetCityProductionBanned(building, ban);
    } else if (district != -1) {
        if (districtBuildings) Bound(rules.buildings).SetDistrictBuildingBanned(district, ban);
        else rules.SetDistrictProductionBanned(cities, district, ban);
    } else {
        rules.SetProjectProductionBanned(cities, project, ban);
    }
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2820
bool AdjustPlayerBanCityProduction::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eBuilding = GameCore::BuildingTypes(
        args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    m_eDistrict = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_eProject = GameCore::ProjectTypes(
        args.GetDefinitionIndex("ProjectType", GameCore::Definitions::GetProjectDefinitions(), -1));
    m_bDistrictBuildings = args.GetBooleanValue("BanDistrictBuildings", false);
    return true;
}

// Linux XP2 RVA 0x23d2920
bool AdjustPlayerBanCityProduction::Apply(PlayerReference player) {
    Simulation::ProductionModifiers::ChangeBan(*player, int(m_eBuilding), int(m_eDistrict), int(m_eProject),
        m_bDistrictBuildings, true);
    return true;
}

// Linux XP2 RVA 0x23d29a0
bool AdjustPlayerBanCityProduction::Remove(PlayerReference player) {
    Simulation::ProductionModifiers::ChangeBan(*player, int(m_eBuilding), int(m_eDistrict), int(m_eProject),
        m_bDistrictBuildings, false);
    return true;
}

// Linux XP2 RVA 0x236c640
bool GrantProductionInCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_KeepOverflow = args.GetBooleanValue("KeepOverflow", true);
    return true;
}

// Linux XP2 RVA 0x236c6f0
bool GrantProductionInCity::Apply(CityReference city) {
    auto& queue = city->EditBuildQueue();
    // KeepOverflow supplies the base production, while the overflow flag is always true.
    queue.AddProgress(queue.CurrentProductionRules(), int(unsigned(m_Amount) << 8), m_KeepOverflow ? 256 : 0, true);
    return true;
}

// Linux XP2 RVA 0x236c750
bool GrantProductionInCity::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x236c760
bool GrantProductionInCity::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x23cce90
const char* AdjustAdjacentCityRiverBuildingProduction::GetTypeName() { return "EFFECT_ADJUST_ADJACENT_CITY_RIVER_BUILDING_PRODUCTION"; }

// Linux XP2 RVA 0x23ccea0
void AdjustAdjacentCityRiverBuildingProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ccf70
const char* AdjustAdjacentCityRiverDistrictProduction::GetTypeName() { return "EFFECT_ADJUST_ADJACENT_CITY_RIVER_DISTRICT_PRODUCTION"; }

// Linux XP2 RVA 0x23ccf80
void AdjustAdjacentCityRiverDistrictProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a1690
const char* AdjustAllBuildingProductionModifier::GetTypeName() { return "EFFECT_ADJUST_ALL_BUILDING_PRODUCTION_MODIFIER"; }

// Linux XP2 RVA 0x23a16a0
void AdjustAllBuildingProductionModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2344910
const char* AdjustAllDistrictProductionModifier::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICT_PRODUCTION_MODIFIER"; }

// Linux XP2 RVA 0x2344920
void AdjustAllDistrictProductionModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23449f0
const char* AdjustAllDistrictsProduction::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICTS_PRODUCTION"; }

// Linux XP2 RVA 0x2344a00
void AdjustAllDistrictsProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2344c00
const char* AdjustAllProjectsProduction::GetTypeName() { return "EFFECT_ADJUST_ALL_PROJECTS_PRODUCTION"; }

// Linux XP2 RVA 0x2344c10
void AdjustAllProjectsProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a1960
const char* AdjustAllUnitProductionModifier::GetTypeName() { return "EFFECT_ADJUST_ALL_UNIT_PRODUCTION_MODIFIER"; }

// Linux XP2 RVA 0x23a1970
void AdjustAllUnitProductionModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2344f80
const char* AdjustBuildingProduction::GetTypeName() { return "EFFECT_ADJUST_BUILDING_PRODUCTION"; }

// Linux XP2 RVA 0x2344f90
void AdjustBuildingProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23459d0
const char* AdjustCityAllMilitaryUnitsProduction::GetTypeName() { return "EFFECT_ADJUST_CITY_ALL_MILITARY_UNITS_PRODUCTION"; }

// Linux XP2 RVA 0x23459e0
void AdjustCityAllMilitaryUnitsProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23463a0
const char* AdjustCityCorpsArmyProduction::GetTypeName() { return "EFFECT_ADJUST_CITY_CORPS_ARMY_PRODUCTION"; }

// Linux XP2 RVA 0x23463b0
void AdjustCityCorpsArmyProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23468a0
const char* AdjustCityExtraDistricts::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_DISTRICTS"; }

// Linux XP2 RVA 0x23468b0
void AdjustCityExtraDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2347410
const char* AdjustCityProductionBuilding::GetTypeName() { return "EFFECT_ADJUST_CITY_PRODUCTION_BUILDING"; }

// Linux XP2 RVA 0x23474a0
void AdjustCityProductionBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23474f0
const char* AdjustCityProductionDistrict::GetTypeName() { return "EFFECT_ADJUST_CITY_PRODUCTION_DISTRICT"; }

// Linux XP2 RVA 0x2347500
void AdjustCityProductionDistrict::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23475d0
const char* AdjustCityProductionUnit::GetTypeName() { return "EFFECT_ADJUST_CITY_PRODUCTION_UNIT"; }

// Linux XP2 RVA 0x23475e0
void AdjustCityProductionUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cf3c0
const char* AdjustCityStrategicResourceRequirementModifier::GetTypeName() { return "EFFECT_ADJUST_CITY_STRATEGIC_RESOURCE_REQUIREMENT_MODIFIER"; }

// Linux XP2 RVA 0x23cf3d0
void AdjustCityStrategicResourceRequirementModifier::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustCityStrategicResourceRequirementModifier");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting the strategic resource cost modifier for units");
    info.Argument("Amount")
        .Description("The integer percent value of discount on strategic resources required for unit production")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x23cfcc0
const char* AdjustDistrictAdjacentNaturalWonderProduction::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_ADJACENT_NATURAL_WONDER_PRODUCTION"; }

// Linux XP2 RVA 0x23cfcd0
void AdjustDistrictAdjacentNaturalWonderProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cff10
const char* AdjustDistrictBuildingProduction::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_BUILDING_PRODUCTION"; }

// Linux XP2 RVA 0x23cff20
void AdjustDistrictBuildingProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d0050
const char* AdjustDistrictPrereq::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_PREREQ"; }

// Linux XP2 RVA 0x23d0060
void AdjustDistrictPrereq::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234a880
const char* AdjustDistrictProduction::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_PRODUCTION"; }

// Linux XP2 RVA 0x234a890
void AdjustDistrictProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234b890
const char* AdjustExtraUnitCopy::GetTypeName() { return "EFFECT_ADJUST_EXTRA_UNIT_COPY"; }

// Linux XP2 RVA 0x234b8a0
void AdjustExtraUnitCopy::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x234baf0
void AdjustExtraUnitCopy::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x234baf0: ret
    */
    ::xp2::unimplemented(0x234baf0);
}

// Linux XP2 RVA 0x234bb00
bool AdjustExtraUnitCopy::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x234bb10
bool AdjustExtraUnitCopy::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// Linux XP2 RVA 0x234bb20
const char* AdjustExtraUnitCopyTag::GetTypeName() { return "EFFECT_ADJUST_EXTRA_UNIT_COPY_TAG"; }

// Linux XP2 RVA 0x234bb30
void AdjustExtraUnitCopyTag::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x234bf40
void AdjustExtraUnitCopyTag::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x234bf40: ret
    */
    ::xp2::unimplemented(0x234bf40);
}

// Linux XP2 RVA 0x234bf50
bool AdjustExtraUnitCopyTag::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x234bf60
bool AdjustExtraUnitCopyTag::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// Linux XP2 RVA 0x23d2800
const char* AdjustPlayerBanCityProduction::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_CITY_PRODUCTION"; }

// Linux XP2 RVA 0x23d2810
void AdjustPlayerBanCityProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d2e10
const char* AdjustPlayerBuffUnitProductionYield::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BUFF_UNIT_PRODUCTION_YIELD"; }

// Linux XP2 RVA 0x23d2e20
void AdjustPlayerBuffUnitProductionYield::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustPlayerBuffUnitProductionYield");
    info.Description("Game Effect for reducing the cost when producing units with the specified production yield type (Production, Gold, or Faith)");
    info.Argument("YieldType")
        .Description("A text value indicating the YieldType to be banned from player use.")
        .ArgumentType("text")
        .DefaultValue("NO_YIELD");
    info.Argument("Amount")
        .Description("An integer value indicating the cost discount for the specified yield type.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x23a82e0
const char* AdjustPlayerUnitProjectPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_PROJECT_PERCENT"; }

// Linux XP2 RVA 0x23a82f0
void AdjustPlayerUnitProjectPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2351f60
const char* AdjustPlayerUnitWonderPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_WONDER_PERCENT"; }

// Linux XP2 RVA 0x2351f70
void AdjustPlayerUnitWonderPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a84d0
const char* AdjustProjectProduction::GetTypeName() { return "EFFECT_ADJUST_PROJECT_PRODUCTION"; }

// Linux XP2 RVA 0x23a84e0
void AdjustProjectProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2353ec0
const char* AdjustRiverDistrictProduction::GetTypeName() { return "EFFECT_ADJUST_RIVER_DISTRICT_PRODUCTION"; }

// Linux XP2 RVA 0x2353ed0
void AdjustRiverDistrictProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2353fa0
const char* AdjustRiverWonderProduction::GetTypeName() { return "EFFECT_ADJUST_RIVER_WONDER_PRODUCTION"; }

// Linux XP2 RVA 0x2353fb0
void AdjustRiverWonderProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2354080
const char* AdjustSpaceRaceProjectsProduction::GetTypeName() { return "EFFECT_ADJUST_SPACE_RACE_PROJECTS_PRODUCTION"; }

// Linux XP2 RVA 0x2354090
void AdjustSpaceRaceProjectsProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2356aa0
const char* AdjustUnitDomainProduction::GetTypeName() { return "EFFECT_ADJUST_UNIT_DOMAIN_PRODUCTION"; }

// Linux XP2 RVA 0x2356ab0
void AdjustUnitDomainProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235a210
const char* AdjustUnitProduction::GetTypeName() { return "EFFECT_ADJUST_UNIT_PRODUCTION"; }

// Linux XP2 RVA 0x235a220
void AdjustUnitProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235a810
void AdjustUnitProduction::PushTextArguments(LocalizedString&, int, ModifierObjectReference) const {}

// Linux XP2 RVA 0x235a820
bool AdjustUnitProduction::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x235a830
bool AdjustUnitProduction::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// Linux XP2 RVA 0x235b940
const char* AdjustUnitTagEraProduction::GetTypeName() { return "EFFECT_ADJUST_UNIT_TAG_ERA_PRODUCTION"; }

// Linux XP2 RVA 0x235b950
void AdjustUnitTagEraProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235c260
const char* AdjustValidFeaturesDistricts::GetTypeName() { return "EFFECT_ADJUST_VALID_FEATURES_DISTRICTS"; }

// Linux XP2 RVA 0x235c270
void AdjustValidFeaturesDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d8860
const char* AdjustWonderAdjacentNaturalWonderProduction::GetTypeName() { return "EFFECT_ADJUST_WONDER_ADJACENT_NATURAL_WONDER_PRODUCTION"; }

// Linux XP2 RVA 0x23d8870
void AdjustWonderAdjacentNaturalWonderProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235c700
const char* AdjustWonderEraProduction::GetTypeName() { return "EFFECT_ADJUST_WONDER_ERA_PRODUCTION"; }

// Linux XP2 RVA 0x235c710
void AdjustWonderEraProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235cbb0
const char* AdjustWonderProduction::GetTypeName() { return "EFFECT_ADJUST_WONDER_PRODUCTION"; }

// Linux XP2 RVA 0x235cbc0
void AdjustWonderProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2369de0
const char* GrantCityYieldBuildingCreated::GetTypeName() { return "EFFECT_GRANT_CITY_YIELD_PERCENT_BUILDING_CREATED_COST"; }

// Linux XP2 RVA 0x2369df0
void GrantCityYieldBuildingCreated::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2369f70
const char* GrantCityYieldUnitCreated::GetTypeName() { return "EFFECT_GRANT_CITY_YIELD_PERCENT_UNIT_CREATED_COST"; }

// Linux XP2 RVA 0x2369f80
void GrantCityYieldUnitCreated::GetTypeInfo(GameEffects::TypeInfo&) {}


// Linux XP2 RVA 0x236a150
const char* GrantFreeBuilding::GetTypeName() { return "EFFECT_GRANT_BUILDING_IN_CITY"; }

// Linux XP2 RVA 0x236a160
void GrantFreeBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236a2d0
const char* GrantFreeBuildingIgnore::GetTypeName() { return "EFFECT_GRANT_BUILDING_IN_CITY_IGNORE"; }

// Linux XP2 RVA 0x236a2e0
void GrantFreeBuildingIgnore::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236a420
const char* GrantFreeCheapestBuilding::GetTypeName() { return "EFFECT_GRANT_CHEAPEST_BUILDING_IN_CITY"; }

// Linux XP2 RVA 0x236a430
void GrantFreeCheapestBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236c620
const char* GrantProductionInCity::GetTypeName() { return "EFFECT_GRANT_PRODUCTION_IN_CITY"; }

// Linux XP2 RVA 0x236c630
void GrantProductionInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236fdb0
const char* PlayerAdjustEnvoysNonSpecialty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ADJUST_ENVOYS_NON_SPECIALTY"; }

// Linux XP2 RVA 0x236fdc0
void PlayerAdjustEnvoysNonSpecialty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236ff90
const char* PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_BUILDING_WHEN_SPECIALTY_DISTRICT_CONSTRUCTED"; }

// Linux XP2 RVA 0x236ffa0
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2370010
const char* PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_BUILDING_WHEN_SPECIALTY_DISTRICT_CONSTRUCTED_EXCEPT"; }

// Linux XP2 RVA 0x2370020
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2370220
const char* PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SPECIFIC_DISTRICT_GRANT_ENVOYS"; }

// Linux XP2 RVA 0x2370230
void PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23707f0
const char* PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DISTRICT_AND_BUILDINGS_CREATE_UNIT_WITH_ABILITY_BY_CLASS"; }

// Linux XP2 RVA 0x2370800
void PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("DistrictType")
        .IsRequired();
    info.Argument("UnitPromotionClass")
        .IsRequired();
    info.Argument("UnitAbilityType");
}

// Linux XP2 RVA 0x2370990
const char* PlayerDistrictCreateUnit::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DISTRICT_CREATE_UNIT"; }

// Linux XP2 RVA 0x23709a0
void PlayerDistrictCreateUnit::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("DistrictType")
        .ArgumentType("database")
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
    info.Argument("UnitType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
}

// Linux XP2 RVA 0x2370b40
const char* PlayerDistrictCreateYield::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DISTRICT_CREATE_YIELD"; }

// Linux XP2 RVA 0x2370b50
void PlayerDistrictCreateYield::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .IsRequired();
    info.Argument("YieldType")
        .IsRequired();
    info.Argument("DistrictType");
    info.Argument("YieldBasedOnAppeal");
    info.Argument("MustReplaceImprovement");
    info.Argument("ImprovementType");
}

// Linux XP2 RVA 0x23aec80
const char* PlayerUnitBuildDisabled::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_BUILD_DISABLED"; }

// Linux XP2 RVA 0x23aec90
void PlayerUnitBuildDisabled::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("UnitType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
}

} // namespace GameEffects::Effects
