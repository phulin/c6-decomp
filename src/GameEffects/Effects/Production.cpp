#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/UnitTraining.hpp"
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
#include "GameCore/Unit/Commands/Production.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"

#include <algorithm>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace Simulation::ProductionModifiers {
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
        const auto& game = Bound(GameCore::Context::Globals::GetContext()).stream.game;
        const auto& manager = Bound(GameCore::Unit::Manager::Get(Bound(game.components)));
        if (manager.GetEra(row.get()) == era || era == GameCore::EraTypes(-1))
            queue.ChangeProductionModifier(type, amount);
    }
}

PlayerUnitProduction& UnitProduction(GameCore::Player::Instance& player) {
    const auto& units = Bound(player.EditUnits());
    return Initialization::UnitManager::ForPlayer(Bound(units.grants), player.GetID()).training.player;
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
    auto* city = dynamic_cast<Modifiers::Events::CityInterface*>(object.get());
    auto* player = dynamic_cast<Modifiers::Events::PlayerInterface*>(object.get());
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
bool AdjustExtraUnitCopy::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    unit = args.unit;
    return true;
}

// Linux XP2 RVA 0x234b970
void AdjustExtraUnitCopy::AttachModifier(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x234b980
void AdjustExtraUnitCopy::DetachModifier(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2431b20
void AdjustExtraUnitCopy::BeforeUpdate(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2431b30
void AdjustExtraUnitCopy::AfterUpdate(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2431b40
bool AdjustExtraUnitCopy::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234b990
bool AdjustExtraUnitCopy::Apply(Simulation::ProductionModifiers::UnitTarget target) const {
    if (target.city) return *target.city && Apply(**target.city);
    return target.player && Apply(*target.player);
}

// Linux XP2 RVA 0x234ba00
bool AdjustExtraUnitCopy::Apply(GameCore::City::BuildQueue& queue) const {
    queue.ChangeExtraUnitCopy(unit, amount);
    return true;
}

// Linux XP2 RVA 0x234ba20
bool AdjustExtraUnitCopy::Apply(const Simulation::UnitTraining& training) const {
    training.player.ChangeExtraUnitCopy(unit, amount);
    return true;
}

// Linux XP2 RVA 0x234ba40
bool AdjustExtraUnitCopy::Remove(Simulation::ProductionModifiers::UnitTarget target) const {
    if (target.city) return *target.city && Remove(**target.city);
    return target.player && Remove(*target.player);
}

// Linux XP2 RVA 0x234bab0
bool AdjustExtraUnitCopy::Remove(GameCore::City::BuildQueue& queue) const {
    queue.ChangeExtraUnitCopy(unit, -amount);
    return true;
}

// Linux XP2 RVA 0x234bad0
bool AdjustExtraUnitCopy::Remove(const Simulation::UnitTraining& training) const {
    training.player.ChangeExtraUnitCopy(unit, -amount);
    return true;
}

// Linux XP2 RVA 0x234bb40
bool AdjustExtraUnitCopyTag::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    tag = args.tag;
    return true;
}

// Linux XP2 RVA 0x234bc80
void AdjustExtraUnitCopyTag::AttachModifier(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x234bc90
void AdjustExtraUnitCopyTag::DetachModifier(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2431b80
void AdjustExtraUnitCopyTag::BeforeUpdate(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2431b90
void AdjustExtraUnitCopyTag::AfterUpdate(Simulation::ProductionModifiers::Index) {}

// Linux XP2 RVA 0x2431ba0
bool AdjustExtraUnitCopyTag::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234bca0
bool AdjustExtraUnitCopyTag::Apply(Simulation::ProductionModifiers::UnitTarget target) const {
    if (target.city) return *target.city && Apply(**target.city);
    return target.player && Apply(*target.player);
}

// Linux XP2 RVA 0x234bd10
bool AdjustExtraUnitCopyTag::Apply(GameCore::City::BuildQueue& queue) const {
    queue.ChangeExtraUnitCopyTag(tag, amount);
    return true;
}

// Linux XP2 RVA 0x234bd80
bool AdjustExtraUnitCopyTag::Apply(const Simulation::UnitTraining& training) const {
    training.player.ChangeExtraUnitCopyTag(tag, amount, training.definitions, Simulation::ProductionModifiers::Bound(training.tags));
    return true;
}

// Linux XP2 RVA 0x234bdf0
bool AdjustExtraUnitCopyTag::Remove(Simulation::ProductionModifiers::UnitTarget target) const {
    if (target.city) return *target.city && Remove(**target.city);
    return target.player && Remove(*target.player);
}

// Linux XP2 RVA 0x234be60
bool AdjustExtraUnitCopyTag::Remove(GameCore::City::BuildQueue& queue) const {
    queue.ChangeExtraUnitCopyTag(tag, -amount);
    return true;
}

// Linux XP2 RVA 0x234bed0
bool AdjustExtraUnitCopyTag::Remove(const Simulation::UnitTraining& training) const {
    training.player.ChangeExtraUnitCopyTag(tag, -amount, training.definitions, Simulation::ProductionModifiers::Bound(training.tags));
    return true;
}

// Linux XP2 RVA 0x2369e00
bool GrantCityYieldBuildingCreated::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    include_wonder = args.include_wonder;
    yield = args.yield.value_or(0);
    percent = args.building_production_percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2369ef0
bool GrantCityYieldBuildingCreated::Apply(Simulation::CompletionYields& city, Simulation::Wonders::Construction& wonders) const {
    city.ChangeYieldPerBuildingComplete(yield, percent);
    if (include_wonder) wonders.ChangeYieldPerWonderComplete(yield, percent);
    return true;
}

// Linux XP2 RVA 0x2369f30
bool GrantCityYieldBuildingCreated::Remove(Simulation::CompletionYields& city, Simulation::Wonders::Construction& wonders) const {
    city.ChangeYieldPerBuildingComplete(yield, -percent);
    if (include_wonder) wonders.ChangeYieldPerWonderComplete(yield, -percent);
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
bool GrantFreeBuilding::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    building = args.building;
    ignore_prereqs = args.ignore_prereqs;
    return true;
}

// Linux XP2 RVA 0x236a210
bool GrantFreeBuilding::Apply(GameCore::City::BuildQueue& queue) const {
    const Simulation::ConstructionOptions options{false, ignore_prereqs, ignore_prereqs, true};
    if (queue.CanConstruct(building, Simulation::ProductionModifiers::CityCenter(queue), false, options))
        queue.CreateBuilding(building, -1, 100, true, false);
    return false;
}

// Linux XP2 RVA 0x236a2b0
bool GrantFreeBuilding::Remove(GameCore::City::BuildQueue&) const { return false; }

// Linux XP2 RVA 0x236a2c0
bool GrantFreeBuilding::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236a2f0
bool GrantFreeBuildingIgnore::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    building = args.building;
    return true;
}

// Linux XP2 RVA 0x236a360
bool GrantFreeBuildingIgnore::Apply(GameCore::City::BuildQueue& queue) const {
    const Simulation::ConstructionOptions options{true, true, true, true};
    if (queue.CanConstruct(building, Simulation::ProductionModifiers::CityCenter(queue), false, options))
        queue.CreateBuilding(building, -1, 100, true, true);
    return false;
}

// Linux XP2 RVA 0x236a400
bool GrantFreeBuildingIgnore::Remove(GameCore::City::BuildQueue&) const { return false; }

// Linux XP2 RVA 0x236a410
bool GrantFreeBuildingIgnore::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236a440
bool GrantFreeCheapestBuilding::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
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
bool GrantFreeCheapestBuilding::Apply(GameCore::City::BuildQueue& queue) const {
    const auto& work = Simulation::ProductionModifiers::Bound(queue.effects.buildings);
    std::vector<Simulation::ProductionModifiers::Index> selected;
    for (Simulation::ProductionModifiers::Index pass = 0; pass < amount; ++pass) {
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
bool GrantFreeCheapestBuilding::Remove(GameCore::City::BuildQueue&) const { return false; }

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
bool AdjustPlayerUnitProjectPercent::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a8380
bool AdjustPlayerUnitProjectPercent::Apply(Simulation::ProductionCommands::Player& player) const {
    player.EditUnitModifiedProjectPercent(amount);
    return true;
}

// Linux XP2 RVA 0x23a83a0
bool AdjustPlayerUnitProjectPercent::Remove(Simulation::ProductionCommands::Player& player) const {
    player.EditUnitModifiedProjectPercent(-amount);
    return true;
}

// Linux XP2 RVA 0x2351f80
bool AdjustPlayerUnitWonderPercent::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2352000
bool AdjustPlayerUnitWonderPercent::Apply(Simulation::ProductionCommands::Player& player) const {
    player.EditUnitModifiedWonderPercent(amount);
    return true;
}

// Linux XP2 RVA 0x2352020
bool AdjustPlayerUnitWonderPercent::Remove(Simulation::ProductionCommands::Player& player) const {
    player.EditUnitModifiedWonderPercent(-amount);
    return true;
}

// Linux XP2 RVA 0x235c280
bool AdjustValidFeaturesDistricts::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    district = args.district;
    feature = args.feature;
    return true;
}

// Linux XP2 RVA 0x235c330
bool AdjustValidFeaturesDistricts::Apply(GameCore::City::BuildQueue& queue) const {
    queue.SetModifierValidFeatureDistricts(district, feature);
    return true;
}

// Linux XP2 RVA 0x235c350
bool AdjustValidFeaturesDistricts::Remove(GameCore::City::BuildQueue& queue) const {
    queue.RemoveModifierValidFeatureDistricts(district, feature);
    return true;
}

// Linux XP2 RVA 0x23d0070
bool AdjustDistrictPrereq::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    district = args.district;
    civic = args.civic;
    tech = args.tech;
    return true;
}

// Linux XP2 RVA 0x23d0150
bool AdjustDistrictPrereq::Apply(GameCore::Player::Districts& player) const {
    if (civic != -1) player.SetDistrictUnlockCivic(GameCore::DistrictTypes(district), GameCore::CivicTypes(civic));
    if (tech != -1) player.SetDistrictUnlockTech(GameCore::DistrictTypes(district), GameCore::TechTypes(tech));
    return true;
}

// Linux XP2 RVA 0x23d01a0
bool AdjustDistrictPrereq::Remove(GameCore::Player::Districts&) const {
    return false;
}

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
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Initialize(const Simulation::ProductionModifiers::Arguments&) {
    return true;
}

// Linux XP2 RVA 0x236ffd0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Apply(GameCore::Player::Districts& player) const {
    player.AddFreeBuildingWhenSpecialtyDistrictConstructed();
    return true;
}

// Linux XP2 RVA 0x236fff0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Remove(GameCore::Player::Districts& player) const {
    player.RemoveFreeBuildingWhenSpecialtyDistrictConstructed();
    return true;
}

// Linux XP2 RVA 0x2370030
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    district = args.district;
    return true;
}

// Linux XP2 RVA 0x23700a0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Apply(GameCore::Player::Districts& player) const {
    player.ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(district, 1);
    return true;
}

// Linux XP2 RVA 0x23700c0
bool PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Remove(GameCore::Player::Districts& player) const {
    player.ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(district, -1);
    return true;
}

// Linux XP2 RVA 0x2370240
bool PlayerAdjustSpecificDistrictGrantEnvoys::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    district = args.district;
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2370300
bool PlayerAdjustSpecificDistrictGrantEnvoys::Apply(GameCore::Player::Districts& player) const {
    player.ChangeSpecificDistrictGrantEnvoys(district, amount);
    return true;
}

// Linux XP2 RVA 0x2370320
bool PlayerAdjustSpecificDistrictGrantEnvoys::Remove(GameCore::Player::Districts& player) const {
    player.ChangeSpecificDistrictGrantEnvoys(district, -amount);
    return true;
}

// Linux XP2 RVA 0x2370840
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    district = args.district;
    promotion_class = args.unit_promotion_class_index;
    ability = args.unit_ability;
    return district != -1 && promotion_class != -1;
}

// Linux XP2 RVA 0x2370930
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Apply(GameCore::Player::Districts& player) const {
    player.AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(ability), GameCore::DistrictTypes(district), GameCore::UnitPromotionClassTypes(promotion_class));
    return true;
}

// Linux XP2 RVA 0x2370960
bool PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Remove(GameCore::Player::Districts& player) const {
    player.RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(
        GameCore::UnitAbilityTypes(ability), GameCore::DistrictTypes(district), GameCore::UnitPromotionClassTypes(promotion_class));
    return true;
}

// Linux XP2 RVA 0x2370a20
bool PlayerDistrictCreateUnit::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    unit = args.unit;
    district = args.district;
    return true;
}

// Linux XP2 RVA 0x2370ad0
bool PlayerDistrictCreateUnit::Apply(GameCore::Player::Districts& player) {
    unit = Simulation::ProductionModifiers::Bound(player.GetPlayer().GetUnits()).GetBuildUnit(unit);
    if (unit != -1) player.AddDistrictCreateUnit(GameCore::DistrictTypes(district), GameCore::UnitTypes(unit));
    return false;
}

// Linux XP2 RVA 0x2370b20
bool PlayerDistrictCreateUnit::Remove(GameCore::Player::Districts& player) const {
    player.RemoveDistrictCreateUnit(GameCore::DistrictTypes(district));
    return false;
}

// Linux XP2 RVA 0x2370bc0
bool PlayerDistrictCreateYield::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    yield = args.yield.value_or(-1);
    district = args.district;
    improvement = args.improvement;
    per_appeal = args.yield_based_on_appeal;
    require_improvement = args.must_replace_improvement;
    return amount != 0 && yield != -1;
}

// Linux XP2 RVA 0x2370d60
bool PlayerDistrictCreateYield::Apply(GameCore::Player::Districts& player) const {
    player.AddDistrictCreateYield(GameCore::YieldTypes(yield), GameCore::DistrictTypes(district), amount, per_appeal, require_improvement,
        GameCore::ImprovementTypes(improvement));
    return false;
}

// Linux XP2 RVA 0x2370da0
bool PlayerDistrictCreateYield::Remove(GameCore::Player::Districts& player) const {
    player.RemoveDistrictCreateYield(GameCore::YieldTypes(yield), GameCore::DistrictTypes(district));
    return false;
}

// Linux XP2 RVA 0x23aecd0
bool PlayerUnitBuildDisabled::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    unit = args.unit;
    return true;
}

// Linux XP2 RVA 0x23aed40
bool PlayerUnitBuildDisabled::Apply(Simulation::PlayerUnitProduction& player) const {
    if (unit != -1) player.SetBuildDisabled(unit, true);
    return true;
}

// Linux XP2 RVA 0x23aed70
bool PlayerUnitBuildDisabled::Remove(Simulation::PlayerUnitProduction& player) const {
    if (unit != -1) player.SetBuildDisabled(unit, false);
    return true;
}

// Linux XP2 RVA 0x23d2ec0
bool AdjustPlayerBuffUnitProductionYield::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    yield = static_cast<Simulation::PurchaseYield>(args.yield.value_or(-1));
    amount = args.amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d2f80
bool AdjustPlayerBuffUnitProductionYield::Apply(Simulation::PlayerUnitProduction& player) const {
    player.SetFavoredProductionYield(yield);
    player.ChangeFavoredProductionYieldModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d2fc0
bool AdjustPlayerBuffUnitProductionYield::Remove(Simulation::PlayerUnitProduction& player) const {
    player.SetFavoredProductionYield(Simulation::PurchaseYield::none);
    player.ChangeFavoredProductionYieldModifier(-amount);
    return true;
}

// Linux XP2 RVA 0x23d3000
bool AdjustPlayerBuffUnitProductionYield::SupportsRemove() const {
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::ProductionModifiers {

namespace {
void ChangeBan(const GameEffects::Effects::AdjustPlayerBanCityProduction& effect, CityTransfer::CityRules& rules,
    FoundCity::Player& cities, bool ban) {
    if (effect.building != -1) {
        Bound(rules.buildings).SetCityProductionBanned(effect.building, ban);
    } else if (effect.district != -1) {
        if (effect.ban_district_buildings)
            Bound(rules.buildings).SetDistrictBuildingBanned(effect.district, ban);
        else
            rules.SetDistrictProductionBanned(cities, effect.district, ban);
    } else if (effect.project != -1) {
        rules.SetProjectProductionBanned(cities, effect.project, ban);
    }
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2820
bool AdjustPlayerBanCityProduction::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    building = args.building;
    district = args.district;
    project = args.project;
    ban_district_buildings = args.ban_district_buildings;
    return true;
}

// Linux XP2 RVA 0x23d2920
bool AdjustPlayerBanCityProduction::Apply(Simulation::CityTransfer::CityRules& rules, Simulation::FoundCity::Player& cities) const {
    Simulation::ProductionModifiers::ChangeBan(*this, rules, cities, true);
    return true;
}

// Linux XP2 RVA 0x23d29a0
bool AdjustPlayerBanCityProduction::Remove(Simulation::CityTransfer::CityRules& rules, Simulation::FoundCity::Player& cities) const {
    Simulation::ProductionModifiers::ChangeBan(*this, rules, cities, false);
    return true;
}

// Linux XP2 RVA 0x236c640
bool GrantProductionInCity::Initialize(const Simulation::ProductionModifiers::Arguments& args) {
    amount = args.amount_q8 >> 8;
    keep_overflow = args.keep_overflow;
    return true;
}

// Linux XP2 RVA 0x236c6f0
bool GrantProductionInCity::Apply(GameCore::City::BuildQueue& queue, const Simulation::ProductionRules& rules) const {
    // KeepOverflow is converted to a second whole Q8 input. The fourth argument is always true.
    queue.AddProgress(rules, amount * 256, keep_overflow ? 256 : 0, true);
    return true;
}

// Linux XP2 RVA 0x236c750
bool GrantProductionInCity::Remove(GameCore::City::BuildQueue&) const {
    return false;
}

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

// XP2 pending 0x25f1580
void AdjustDistrictPrereq::Construct() {
    /* XP2 assembly
    0x25f1580: push   rbx
    0x25f1581: mov    rbx,rdi
    0x25f1584: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f1589: mov    rax,QWORD PTR [rip+0x1526160]        # 3b176f0 <vtable for GameEffects::Effects::AdjustDistrictPrereq+0xbdf68>
    0x25f1590: add    rax,0x10
    0x25f1594: mov    QWORD PTR [rbx],rax
    0x25f1597: pop    rbx
    0x25f1598: ret
    */
    ::xp2::unimplemented(0x25f1580);
}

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

// XP2 pending 0x2488490
void AdjustExtraUnitCopy::Construct() {
    /* XP2 assembly
    0x2488490: push   rbx
    0x2488491: mov    rbx,rdi
    0x2488494: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x2488499: mov    rax,QWORD PTR [rip+0x168ac68]        # 3b13108 <vtable for GameEffects::Effects::AdjustExtraUnitCopy+0xd5da0>
    0x24884a0: add    rax,0x10
    0x24884a4: mov    QWORD PTR [rbx],rax
    0x24884a7: pop    rbx
    0x24884a8: ret
    */
    ::xp2::unimplemented(0x2488490);
}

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

// XP2 pending 0x2488a10
void AdjustExtraUnitCopyTag::Construct() {
    /* XP2 assembly
    0x2488a10: push   rbx
    0x2488a11: mov    rbx,rdi
    0x2488a14: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x2488a19: mov    rax,QWORD PTR [rip+0x1692c20]        # 3b1b640 <vtable for GameEffects::Effects::AdjustExtraUnitCopyTag+0xde248>
    0x2488a20: add    rax,0x10
    0x2488a24: mov    QWORD PTR [rbx],rax
    0x2488a27: xorps  xmm0,xmm0
    0x2488a2a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2488a2e: mov    QWORD PTR [rbx+0x18],0x0
    0x2488a36: pop    rbx
    0x2488a37: ret
    */
    ::xp2::unimplemented(0x2488a10);
}

// Linux XP2 RVA 0x23d2800
const char* AdjustPlayerBanCityProduction::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_CITY_PRODUCTION"; }

// Linux XP2 RVA 0x23d2810
void AdjustPlayerBanCityProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25fb430
void AdjustPlayerBanCityProduction::Construct() {
    /* XP2 assembly
    0x25fb430: push   rbx
    0x25fb431: mov    rbx,rdi
    0x25fb434: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fb439: mov    rax,QWORD PTR [rip+0x1514738]        # 3b0fb78 <vtable for GameEffects::Effects::AdjustPlayerBanCityProduction+0xb51d0>
    0x25fb440: add    rax,0x10
    0x25fb444: mov    QWORD PTR [rbx],rax
    0x25fb447: pop    rbx
    0x25fb448: ret
    */
    ::xp2::unimplemented(0x25fb430);
}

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

// XP2 pending 0x25fcf10
void AdjustPlayerBuffUnitProductionYield::Construct() {
    /* XP2 assembly
    0x25fcf10: push   rbx
    0x25fcf11: mov    rbx,rdi
    0x25fcf14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fcf19: mov    rax,QWORD PTR [rip+0x15177e0]        # 3b14700 <vtable for GameEffects::Effects::AdjustPlayerBuffUnitProductionYield+0xb9a38>
    0x25fcf20: add    rax,0x10
    0x25fcf24: mov    QWORD PTR [rbx],rax
    0x25fcf27: pop    rbx
    0x25fcf28: ret
    */
    ::xp2::unimplemented(0x25fcf10);
}

// Linux XP2 RVA 0x23a82e0
const char* AdjustPlayerUnitProjectPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_PROJECT_PERCENT"; }

// Linux XP2 RVA 0x23a82f0
void AdjustPlayerUnitProjectPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2590c50
void AdjustPlayerUnitProjectPercent::Construct() {
    /* XP2 assembly
    0x2590c50: push   rbx
    0x2590c51: mov    rbx,rdi
    0x2590c54: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2590c59: mov    rax,QWORD PTR [rip+0x1589238]        # 3b19e98 <vtable for GameEffects::Effects::AdjustPlayerUnitProjectPercent+0xc6a80>
    0x2590c60: add    rax,0x10
    0x2590c64: mov    QWORD PTR [rbx],rax
    0x2590c67: pop    rbx
    0x2590c68: ret
    */
    ::xp2::unimplemented(0x2590c50);
}

// Linux XP2 RVA 0x2351f60
const char* AdjustPlayerUnitWonderPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_WONDER_PERCENT"; }

// Linux XP2 RVA 0x2351f70
void AdjustPlayerUnitWonderPercent::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a2ce0
void AdjustPlayerUnitWonderPercent::Construct() {
    /* XP2 assembly
    0x24a2ce0: push   rbx
    0x24a2ce1: mov    rbx,rdi
    0x24a2ce4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a2ce9: mov    rax,QWORD PTR [rip+0x166ff20]        # 3b12c10 <vtable for GameEffects::Effects::AdjustPlayerUnitWonderPercent+0xd2808>
    0x24a2cf0: add    rax,0x10
    0x24a2cf4: mov    QWORD PTR [rbx],rax
    0x24a2cf7: pop    rbx
    0x24a2cf8: ret
    */
    ::xp2::unimplemented(0x24a2ce0);
}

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

// XP2 pending 0x24cc0e0
void AdjustValidFeaturesDistricts::Construct() {
    /* XP2 assembly
    0x24cc0e0: push   rbx
    0x24cc0e1: mov    rbx,rdi
    0x24cc0e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24cc0e9: mov    rax,QWORD PTR [rip+0x163fad0]        # 3b0bbc0 <vtable for GameEffects::Effects::AdjustValidFeaturesDistricts+0xc6c58>
    0x24cc0f0: add    rax,0x10
    0x24cc0f4: mov    QWORD PTR [rbx],rax
    0x24cc0f7: pop    rbx
    0x24cc0f8: ret
    */
    ::xp2::unimplemented(0x24cc0e0);
}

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

// XP2 pending 0x24e39a0
void GrantCityYieldBuildingCreated::Construct() {
    /* XP2 assembly
    0x24e39a0: push   rbx
    0x24e39a1: mov    rbx,rdi
    0x24e39a4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e39a9: mov    rax,QWORD PTR [rip+0x162d748]        # 3b110f8 <vtable for GameEffects::Effects::GrantCityYieldBuildingCreated+0xc9240>
    0x24e39b0: add    rax,0x10
    0x24e39b4: mov    QWORD PTR [rbx],rax
    0x24e39b7: pop    rbx
    0x24e39b8: ret
    */
    ::xp2::unimplemented(0x24e39a0);
}

// Linux XP2 RVA 0x2369f70
const char* GrantCityYieldUnitCreated::GetTypeName() { return "EFFECT_GRANT_CITY_YIELD_PERCENT_UNIT_CREATED_COST"; }

// Linux XP2 RVA 0x2369f80
void GrantCityYieldUnitCreated::GetTypeInfo(GameEffects::TypeInfo&) {}


// Linux XP2 RVA 0x236a150
const char* GrantFreeBuilding::GetTypeName() { return "EFFECT_GRANT_BUILDING_IN_CITY"; }

// Linux XP2 RVA 0x236a160
void GrantFreeBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e49c0
void GrantFreeBuilding::Construct() {
    /* XP2 assembly
    0x24e49c0: push   rbx
    0x24e49c1: mov    rbx,rdi
    0x24e49c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e49c9: mov    rax,QWORD PTR [rip+0x16367d0]        # 3b1b1a0 <vtable for GameEffects::Effects::GrantFreeBuilding+0xd3108>
    0x24e49d0: add    rax,0x10
    0x24e49d4: mov    QWORD PTR [rbx],rax
    0x24e49d7: pop    rbx
    0x24e49d8: ret
    */
    ::xp2::unimplemented(0x24e49c0);
}

// Linux XP2 RVA 0x236a2d0
const char* GrantFreeBuildingIgnore::GetTypeName() { return "EFFECT_GRANT_BUILDING_IN_CITY_IGNORE"; }

// Linux XP2 RVA 0x236a2e0
void GrantFreeBuildingIgnore::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e4f20
void GrantFreeBuildingIgnore::Construct() {
    /* XP2 assembly
    0x24e4f20: push   rbx
    0x24e4f21: mov    rbx,rdi
    0x24e4f24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e4f29: mov    rax,QWORD PTR [rip+0x162d070]        # 3b11fa0 <vtable for GameEffects::Effects::GrantFreeBuildingIgnore+0xc9e68>
    0x24e4f30: add    rax,0x10
    0x24e4f34: mov    QWORD PTR [rbx],rax
    0x24e4f37: pop    rbx
    0x24e4f38: ret
    */
    ::xp2::unimplemented(0x24e4f20);
}

// Linux XP2 RVA 0x236a420
const char* GrantFreeCheapestBuilding::GetTypeName() { return "EFFECT_GRANT_CHEAPEST_BUILDING_IN_CITY"; }

// Linux XP2 RVA 0x236a430
void GrantFreeCheapestBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e5480
void GrantFreeCheapestBuilding::Construct() {
    /* XP2 assembly
    0x24e5480: push   rbx
    0x24e5481: mov    rbx,rdi
    0x24e5484: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e5489: mov    rax,QWORD PTR [rip+0x1630eb0]        # 3b16340 <vtable for GameEffects::Effects::GrantFreeCheapestBuilding+0xce168>
    0x24e5490: add    rax,0x10
    0x24e5494: mov    QWORD PTR [rbx],rax
    0x24e5497: pop    rbx
    0x24e5498: ret
    */
    ::xp2::unimplemented(0x24e5480);
}

// Linux XP2 RVA 0x236c620
const char* GrantProductionInCity::GetTypeName() { return "EFFECT_GRANT_PRODUCTION_IN_CITY"; }

// Linux XP2 RVA 0x236c630
void GrantProductionInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24ec770
void GrantProductionInCity::Construct() {
    /* XP2 assembly
    0x24ec770: push   rbx
    0x24ec771: mov    rbx,rdi
    0x24ec774: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24ec779: mov    rax,QWORD PTR [rip+0x1621598]        # 3b0dd18 <vtable for GameEffects::Effects::GrantProductionInCity+0xc4e70>
    0x24ec780: add    rax,0x10
    0x24ec784: mov    QWORD PTR [rbx],rax
    0x24ec787: pop    rbx
    0x24ec788: ret
    */
    ::xp2::unimplemented(0x24ec770);
}

// Linux XP2 RVA 0x236fdb0
const char* PlayerAdjustEnvoysNonSpecialty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ADJUST_ENVOYS_NON_SPECIALTY"; }

// Linux XP2 RVA 0x236fdc0
void PlayerAdjustEnvoysNonSpecialty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236ff90
const char* PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_BUILDING_WHEN_SPECIALTY_DISTRICT_CONSTRUCTED"; }

// Linux XP2 RVA 0x236ffa0
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f6120
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed::Construct() {
    /* XP2 assembly
    0x24f6120: push   rbx
    0x24f6121: mov    rbx,rdi
    0x24f6124: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f6129: mov    rax,QWORD PTR [rip+0x1615738]        # 3b0b868 <vtable for GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructed+0xc1870>
    0x24f6130: add    rax,0x10
    0x24f6134: mov    QWORD PTR [rbx],rax
    0x24f6137: pop    rbx
    0x24f6138: ret
    */
    ::xp2::unimplemented(0x24f6120);
}

// Linux XP2 RVA 0x2370010
const char* PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FREE_BUILDING_WHEN_SPECIALTY_DISTRICT_CONSTRUCTED_EXCEPT"; }

// Linux XP2 RVA 0x2370020
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f6680
void PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept::Construct() {
    /* XP2 assembly
    0x24f6680: push   rbx
    0x24f6681: mov    rbx,rdi
    0x24f6684: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f6689: mov    rax,QWORD PTR [rip+0x162ad18]        # 3b213a8 <vtable for GameEffects::Effects::PlayerAdjustFreeBuildingWhenSpecialtyDistrictConstructedExcept+0xd7310>
    0x24f6690: add    rax,0x10
    0x24f6694: mov    QWORD PTR [rbx],rax
    0x24f6697: pop    rbx
    0x24f6698: ret
    */
    ::xp2::unimplemented(0x24f6680);
}

// Linux XP2 RVA 0x2370220
const char* PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SPECIFIC_DISTRICT_GRANT_ENVOYS"; }

// Linux XP2 RVA 0x2370230
void PlayerAdjustSpecificDistrictGrantEnvoys::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f7130
void PlayerAdjustSpecificDistrictGrantEnvoys::Construct() {
    /* XP2 assembly
    0x24f7130: push   rbx
    0x24f7131: mov    rbx,rdi
    0x24f7134: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f7139: mov    rax,QWORD PTR [rip+0x16171e0]        # 3b0e320 <vtable for GameEffects::Effects::PlayerAdjustSpecificDistrictGrantEnvoys+0xc4148>
    0x24f7140: add    rax,0x10
    0x24f7144: mov    QWORD PTR [rbx],rax
    0x24f7147: pop    rbx
    0x24f7148: ret
    */
    ::xp2::unimplemented(0x24f7130);
}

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

// XP2 pending 0x24f86b0
void PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass::Construct() {
    /* XP2 assembly
    0x24f86b0: push   rbx
    0x24f86b1: mov    rbx,rdi
    0x24f86b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f86b9: mov    rax,QWORD PTR [rip+0x161d040]        # 3b15700 <vtable for GameEffects::Effects::PlayerDistrictAndBuildingsCreateUnitWithAbilityByClass+0xcb2a8>
    0x24f86c0: add    rax,0x10
    0x24f86c4: mov    QWORD PTR [rbx],rax
    0x24f86c7: pop    rbx
    0x24f86c8: ret
    */
    ::xp2::unimplemented(0x24f86b0);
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

// XP2 pending 0x24f8c10
void PlayerDistrictCreateUnit::Construct() {
    /* XP2 assembly
    0x24f8c10: push   rbx
    0x24f8c11: mov    rbx,rdi
    0x24f8c14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f8c19: mov    rax,QWORD PTR [rip+0x160e2c0]        # 3b06ee0 <vtable for GameEffects::Effects::PlayerDistrictCreateUnit+0xbc9e8>
    0x24f8c20: add    rax,0x10
    0x24f8c24: mov    QWORD PTR [rbx],rax
    0x24f8c27: pop    rbx
    0x24f8c28: ret
    */
    ::xp2::unimplemented(0x24f8c10);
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

// XP2 pending 0x24f9160
void PlayerDistrictCreateYield::Construct() {
    /* XP2 assembly
    0x24f9160: push   rbx
    0x24f9161: mov    rbx,rdi
    0x24f9164: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f9169: mov    rax,QWORD PTR [rip+0x161a458]        # 3b135c8 <vtable for GameEffects::Effects::PlayerDistrictCreateYield+0xc9030>
    0x24f9170: add    rax,0x10
    0x24f9174: mov    QWORD PTR [rbx],rax
    0x24f9177: pop    rbx
    0x24f9178: ret
    */
    ::xp2::unimplemented(0x24f9160);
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

// XP2 pending 0x25a24d0
void PlayerUnitBuildDisabled::Construct() {
    /* XP2 assembly
    0x25a24d0: push   rbx
    0x25a24d1: mov    rbx,rdi
    0x25a24d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25a24d9: mov    rax,QWORD PTR [rip+0x1575430]        # 3b17910 <vtable for GameEffects::Effects::PlayerUnitBuildDisabled+0xc2338>
    0x25a24e0: add    rax,0x10
    0x25a24e4: mov    QWORD PTR [rbx],rax
    0x25a24e7: pop    rbx
    0x25a24e8: ret
    */
    ::xp2::unimplemented(0x25a24d0);
}

} // namespace GameEffects::Effects
