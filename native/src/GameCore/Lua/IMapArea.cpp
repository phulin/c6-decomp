#include "GameCore/Lua/IMapArea.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5360
void IMapArea::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cc5530
const char * IMapArea::GetTypeName() { return "Area"; }

} // namespace GameCore::Lua
