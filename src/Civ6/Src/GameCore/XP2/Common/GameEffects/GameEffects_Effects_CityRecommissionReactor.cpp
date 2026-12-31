#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_CityRecommissionReactor.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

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
    if (object->GetLocation().IsValid()) {
        GameCore::Game::Fallout::Manager & falloutManager = GameCore::Game::Fallout::Manager::GetInstance();
        const auto & buildingXP2Definitions = GameCore::Definitions::GetBuilding_XP2Definitions();
        auto buildingXP2 = buildingXP2Definitions.begin();
        const auto buildingXP2End = buildingXP2Definitions.end();
        for (; buildingXP2 != buildingXP2End; ++buildingXP2) {
            const auto * buildingXP2Definition = *buildingXP2;
            if (buildingXP2Definition->IsNuclearReactor()) {
                const auto * building = GameCore::Definitions::GetBuildingDefinitions().Find(buildingXP2Definition->GetTypeHash());
                if (building) {
                    const int location = object->GetBuildings().GetBuildingLocation(
                        static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex()));
                    if (location >= 0) {
                        falloutManager.ResetReactorAge(location);
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x23d99f0
bool CityRecommissionReactor::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::CityRecommissionReactor>> autoregCityRecommissionReactor;
}
