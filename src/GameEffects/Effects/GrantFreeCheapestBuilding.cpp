#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Player/Instance.inl"
#include <algorithm>

#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameEffects/Effects/GrantFreeCheapestBuilding.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/Civic.inl"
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
#include "au/GameEffects/Effects/GrantFreeCheapestBuilding.cpp.h"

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
    ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > freeBuildings;
    for (int i = 0; i < m_Amount; ++i) {
        int iCheapestCost = -1;
        GameCore::BuildingTypes eBuilding = static_cast<GameCore::BuildingTypes>(-1);
        const auto & kBuildings = GameCore::Definitions::GetBuildingDefinitions();
        for (auto it = kBuildings.begin(); it != kBuildings.end(); ++it) {
            if (city->GetBuildings().HasBuilding(static_cast<GameCore::BuildingTypes>(
                    (*it)->GetCollectionIndex()))) continue;
            if (std::find(freeBuildings.begin(), freeBuildings.end(),
                    static_cast<GameCore::BuildingTypes>((*it)->GetCollectionIndex())) != freeBuildings.end()) continue;
            if (!city->GetBuildQueue().CanConstruct(static_cast<GameCore::BuildingTypes>(
                    (*it)->GetCollectionIndex()), false, city->GetPlot()->GetLocation(),
                    nullptr, false, false, false, false, false)) continue;

            bool bHasCivic = false;
            auto & player = GameCore::Context::Globals::GetPlayer(city->GetOwner());
            const auto *const building = GameCore::Definitions::GetBuildingDefinitions().At(
                    (*it)->GetCollectionIndex());
            if (building->GetPrereqCivic()) {
                unsigned int prereqHash = GameCore::Utilities::MakeHash(
                        building->GetPrereqCivic());
                const auto & kCivics = GameCore::Definitions::GetCivicDefinitions();
                auto civic = std::find_if(kCivics.begin(), kCivics.end(),
                        [&prereqHash](const GameCore::Definition::Civic * const & candidate) {
                    return candidate->GetTypeHash() == prereqHash;
                });
                if (civic != kCivics.end()) {
                    bHasCivic = player.GetCulture().HasCivic(
                            static_cast<GameCore::CivicTypes>((*civic)->GetCollectionIndex()));
                }
            }
            if (bHasCivic || !building->GetPrereqCivic()) {
                bool bHasTech = false;
                if (building->GetPrereqTech()) {
                    auto & owner = GameCore::Context::Globals::GetPlayer(city->GetOwner());
                    unsigned int prereqHash = GameCore::Utilities::MakeHash(
                            building->GetPrereqTech());
                    const auto & kTechs = GameCore::Definitions::GetTechnologyDefinitions();
                    auto technology = std::find_if(kTechs.begin(), kTechs.end(),
                            [&prereqHash](const GameCore::Definition::Technology * const & candidate) {
                        return candidate->GetTypeHash() == prereqHash;
                    });
                    if (technology != kTechs.end()) {
                        bHasTech = owner.GetTechs().HasTech(
                                static_cast<GameCore::TechTypes>((*technology)->GetCollectionIndex()));
                    }
                }
                if (bHasTech || !building->GetPrereqTech()) {
                    const int iCost = building->GetCost();
                    if (building->GetMaxWorldInstances() == -1
                            && building->GetMaxPlayerInstances() == -1
                            && !building->IsIsWonder()
                            && (iCheapestCost < 0 || iCost < iCheapestCost)) {
                        eBuilding = static_cast<GameCore::BuildingTypes>(
                                (*it)->GetCollectionIndex());
                        iCheapestCost = iCost;
                    }
                }
            }
        }
        freeBuildings.push_back(eBuilding);
    }

    int size = freeBuildings.size();
    GameCore::PlotCoord kPlotCoord = city->GetPlot()->GetLocation();
    for (int i = 0; i < size; ++i) {
        if (freeBuildings.at(i) != static_cast<GameCore::BuildingTypes>(-1)) {
            city->EditBuildQueue().CreateBuilding(freeBuildings.at(i), kPlotCoord, 100, false, false);
        }
    }
    return false;
}

// Linux XP2 RVA 0x236a970
bool GrantFreeCheapestBuilding::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantFreeCheapestBuilding.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>> autoregGrantFreeCheapestBuilding;
}
