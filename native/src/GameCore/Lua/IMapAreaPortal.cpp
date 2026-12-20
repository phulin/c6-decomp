#include "GameCore/Lua/IMapAreaPortal.hpp"
#include "GameCore/Map/Route/Portal/AreaInstance.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccaa90
void IMapAreaPortal::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ccaba0
const char * IMapAreaPortal::GetTypeName() { return "MapPortal"; }

} // namespace GameCore::Lua
