#include "GameCore/Lua/IMapTerritory.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccef80
const char * IMapTerritory::GetTypeName() { return "Territory"; }

// Linux XP2 RVA 0x2ccf5f0
void IMapTerritory::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
