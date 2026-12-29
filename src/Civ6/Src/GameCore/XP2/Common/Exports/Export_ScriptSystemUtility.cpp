#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_City.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_District.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Plot.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_ScriptSystemUtility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDistrict.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlot.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDistrict.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlot.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.parts/IUnit1.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_ScriptSystemUtility.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92c10
void ScriptSystemUtility::RegisterScriptLibraries(lua_State * L) {
    Lua::Utility::RegisterScriptData(L);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92b60
void ScriptSystemUtility::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c92b70
void * ScriptSystemUtility::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c92bb0
void * ScriptSystemUtility::QueryInterface(::Types::GUID id) {
    if (id == Interfaces::ICvUnknown::GetInterfaceId() ||
        id == Interfaces::IScriptSystemUtility1::GetInterfaceId()) return this;
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
ScriptSystemUtility::ScriptSystemUtility() = default;
}

namespace GameCore::Exports {
ScriptSystemUtility::~ScriptSystemUtility() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92c20
void ScriptSystemUtility::RegisterScriptLibrariesForUI(lua_State * pkMainState, lua_State * pkThreadState) {
    GameCore::Lua::Utility::RegisterScriptDataForUI(pkMainState, pkThreadState);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92d50
const GameCore::Interfaces::ICity1 * ScriptSystemUtility::GetCity(lua_State * L, int idx) {
    auto* instance = GameCore::Cache::Lua::ICity::GetInstance(L, idx, false);
    if (instance) return new GameCore::Exports::City(instance);
    return nullptr;
}

// Linux XP2 RVA 0x2c92db0
const GameCore::Interfaces::IDistrict1 * ScriptSystemUtility::GetDistrict(lua_State * L, int idx) {
    auto* instance = GameCore::Cache::Lua::IDistrict::GetInstance(L, idx, false);
    if (instance) return new GameCore::Exports::District(instance);
    return nullptr;
}

// Linux XP2 RVA 0x2c92c30
const GameCore::Interfaces::IPlayer1 * ScriptSystemUtility::GetPlayer(lua_State * L, int idx) {
    auto* playerInstance = GameCore::Cache::Lua::IPlayer::GetPlayerInstance(L, idx);
    if (playerInstance) return new GameCore::Exports::Player(playerInstance);
    return nullptr;
}

// Linux XP2 RVA 0x2c92c90
const GameCore::Interfaces::IPlot1 * ScriptSystemUtility::GetPlot(lua_State * L, int idx) {
    auto* instance = GameCore::Lua::IMapPlot::GetInstance(L, idx, false);
    if (instance) return new GameCore::Exports::Plot(instance);
    return nullptr;
}

// Linux XP2 RVA 0x2c92cf0
const GameCore::Interfaces::IUnit1 * ScriptSystemUtility::GetUnit(lua_State * L, int idx) {
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, idx, false);
    if (instance) return new GameCore::Exports::Unit(instance);
    return nullptr;
}

} // namespace GameCore::Exports
