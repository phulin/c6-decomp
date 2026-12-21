#include <algorithm>

#include "FixedPointT.inl"
#include "GameEffects/Effects/GrantFreeCheapestBuilding.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Definitions/GetTechnologyDefinitions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236a980
bool GameEffects::Effects::GrantFreeCheapestBuilding::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236a420
const char * GrantFreeCheapestBuilding::GetTypeName() { return "EFFECT_GRANT_CHEAPEST_BUILDING_IN_CITY"; }

// Linux XP2 RVA 0x236a430
void GrantFreeCheapestBuilding::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236a440
bool GrantFreeCheapestBuilding::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236a4c0
bool GrantFreeCheapestBuilding::Apply(GameEffects::CityReference city) {
    Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1, 0> > selected;
    for (int pass = 0; pass < m_Amount; ++pass) {
        GameCore::BuildingTypes best = static_cast<GameCore::BuildingTypes>(-1);
        const auto & buildings = GameCore::Definitions::GetBuildingDefinitions();
        auto building = buildings.begin();
        if (building != buildings.end()) {
            int bestCost = -1;
            do {
                if (city->GetBuildings().HasBuilding(static_cast<GameCore::BuildingTypes>(
                        (*building)->GetCollectionIndex()))) continue;

                if (std::find(selected.begin(), selected.end(), static_cast<GameCore::BuildingTypes>(
                        (*building)->GetCollectionIndex())) != selected.end()) continue;

                if (!city->GetBuildQueue().CanConstruct(
                        static_cast<GameCore::BuildingTypes>((*building)->GetCollectionIndex()), false,
                        city->GetPlot()->GetLocation(), nullptr, false, false, false, false, false)) continue;

                auto & player = GameCore::Context::Globals::GetPlayer(city->GetOwner());
                const auto * definition = GameCore::Definitions::GetBuildingDefinitions().At(
                        (*building)->GetCollectionIndex());
                if (definition->GetPrereqCivic()) {
                    const auto hash = GameCore::Utilities::MakeHash(definition->GetPrereqCivic());
                    const auto & civics = GameCore::Definitions::GetCivicDefinitions();
                    const auto civic = std::find_if(civics.begin(), civics.end(), [&hash](const GameCore::Definition::Civic * const & candidate) {
                        return candidate->GetTypeHash() == hash;
                    });
                    if (civic == civics.end() || !player.GetCulture().HasCivic(
                            static_cast<GameCore::CivicTypes>((*civic)->GetCollectionIndex()))) {
                        if (definition->GetPrereqCivic()) continue;
                    }
                }

                if (definition->GetPrereqTech()) {
                    auto & owner = GameCore::Context::Globals::GetPlayer(city->GetOwner());
                    const auto hash = GameCore::Utilities::MakeHash(definition->GetPrereqTech());
                    const auto & technologies = GameCore::Definitions::GetTechnologyDefinitions();
                    const auto technology = std::find_if(technologies.begin(), technologies.end(), [&hash](const GameCore::Definition::Technology * const & candidate) {
                        return candidate->GetTypeHash() == hash;
                    });
                    if (technology == technologies.end() || !owner.GetTechs().HasTech(
                            static_cast<GameCore::TechTypes>((*technology)->GetCollectionIndex()))) {
                        if (definition->GetPrereqTech()) continue;
                    }
                }

                const auto cost = definition->GetCost();
                if (definition->GetMaxWorldInstances() != -1) continue;
                if (definition->GetMaxPlayerInstances() != -1) continue;
                if (definition->IsIsWonder()) continue;
                if (bestCost >= 0 && cost >= bestCost) continue;
                best = static_cast<GameCore::BuildingTypes>((*building)->GetCollectionIndex());
                bestCost = cost;
                ++building;
            } while (building != buildings.end());
        }
        selected.push_back(best);
    }

    const int selectedCount = selected.size();
    const auto location = city->GetPlot()->GetLocation();
    if (selectedCount > 0) {
        for (long index = 0; index < selectedCount; ++index) {
            if (selected.at(index) != static_cast<GameCore::BuildingTypes>(-1)) {
                city->EditBuildQueue().CreateBuilding(selected.at(index), location, 100, false, false);
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x236a970
bool GrantFreeCheapestBuilding::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects
