#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include <algorithm>

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantFreeCheapestBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetTechnologyDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeCheapestBuilding>> autoregGrantFreeCheapestBuilding;
}
