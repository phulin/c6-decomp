#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Exports/ScriptSystemUtility.hpp"
#include "GameCore/Interfaces/ICity1.hpp"
#include "GameCore/Interfaces/IDistrict1.hpp"
#include "GameCore/Interfaces/IPlayer1.hpp"
#include "GameCore/Interfaces/IPlot1.hpp"
#include "GameCore/Interfaces/IUnit1.hpp"
#include "lua_State.hpp"

// Linux XP2 RVA 0x2c92c00
void GameCore::Exports::ScriptSystemUtility::Destroy() {
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92c10
void ScriptSystemUtility::RegisterScriptLibraries(lua_State * L) {
    Lua::Utility::RegisterScriptData(L);
}

} // namespace GameCore::Exports
