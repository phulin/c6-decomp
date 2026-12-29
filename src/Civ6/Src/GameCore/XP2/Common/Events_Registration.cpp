#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"

namespace GameCore::Events {

// Tells the engine which value of each event names the object it is about.
// Linux XP2 RVA 0x293b000
void Register() {
    constexpr uint UnitParameter = 0xf0548bb7;
    constexpr uint CityParameter = 0x23739f42;
    constexpr uint DistrictParameter = 0xf343dc5a;
    Interfaces::IEngineUtility1& engine = *Context::Globals::GetEngineUtility();
    engine.RegisterEventParameter(UNIT_VISIBILITY_CHANGED, UnitParameter, 1);
    engine.RegisterEventParameter(UNIT_OPERATION_DEACTIVATED, UnitParameter, 1);
    engine.RegisterEventParameter(UNIT_ACTIVITY_CHANGED, UnitParameter, 1);
    engine.RegisterEventParameter(UNIT_MOVEMENT_POINTS_CHANGED, UnitParameter, 1);
    engine.RegisterEventParameter(UNIT_MOVEMENT_POINTS_CLEARED, UnitParameter, 1);
    engine.RegisterEventParameter(UNIT_MOVEMENT_POINTS_RESTORED, UnitParameter, 1);
    engine.RegisterEventParameter(CITY_VISIBILITY_CHANGED, CityParameter, 1);
    engine.RegisterEventParameter(CITY_PRODUCTION_CHANGED, CityParameter, 1);
    engine.RegisterEventParameter(CITY_PRODUCTION_UPDATED, CityParameter, 1);
    engine.RegisterEventParameter(CITY_PRODUCTION_COMPLETED, CityParameter, 1);
    engine.RegisterEventParameter(CITY_POPULATION_CHANGED, CityParameter, 1);
    engine.RegisterEventParameter(CITY_RELIGION_CHANGED, CityParameter, 1);
    engine.RegisterEventParameter(CITY_RELIGION_FOLLOWERS_CHANGED, CityParameter, 1);
    engine.RegisterEventParameter(CITY_MADE_PURCHASE, CityParameter, 1);
    engine.RegisterEventParameter(CITY_FORCE_WORKER, CityParameter, 1);
    engine.RegisterEventParameter(DISTRICT_DAMAGE_CHANGED, DistrictParameter, 1);
}

} // namespace GameCore::Events
