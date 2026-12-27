#include "GameEffects/Effects/CityRecommissionReactor.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/CityRecommissionReactor.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d98e0
const char * CityRecommissionReactor::GetTypeName() { return "EFFECT_CITY_RECOMMISSION_REACTOR"; }

// Linux XP2 RVA 0x23d98f0
void CityRecommissionReactor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d9900
bool CityRecommissionReactor::Initialize(const GameEffects::EffectParameters &) {
    return true;
}

// Linux XP2 RVA 0x23d9910
bool CityRecommissionReactor::Apply(GameEffects::CityReference object) {
    if (!object->GetLocation().IsValid()) return false;

    GameCore::Game::Fallout::Manager & falloutManager = GameCore::Game::Fallout::Manager::GetInstance();
    const auto & buildingXP2Definitions = GameCore::Definitions::GetBuilding_XP2Definitions();
    auto buildingXP2 = buildingXP2Definitions.begin();
    const auto buildingXP2End = buildingXP2Definitions.end();
    for (; buildingXP2 != buildingXP2End; ++buildingXP2) {
        const auto * buildingXP2Definition = *buildingXP2;
        if (!buildingXP2Definition->IsNuclearReactor()) continue;

        const auto * building = GameCore::Definitions::GetBuildingDefinitions().Find(buildingXP2Definition->GetTypeHash());
        if (!building) continue;

        const int location = object->GetBuildings().GetBuildingLocation(
            static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex()));
        if (location >= 0) {
            falloutManager.ResetReactorAge(location);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x23d99f0
bool CityRecommissionReactor::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/CityRecommissionReactor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>> autoregCityRecommissionReactor;
}
