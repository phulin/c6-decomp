#include "GameCore/Lua/ITradeManager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb55a0
const char * ITradeManager::GetTypeName() { return "TradeManager"; }

// Linux XP2 RVA 0x2ce0e30
void ITradeManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
