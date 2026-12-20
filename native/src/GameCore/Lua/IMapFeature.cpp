#include "GameCore/Lua/IMapFeature.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5ec0
void IMapFeature::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cc5fc0
const char * IMapFeature::GetTypeName() { return "MapFeature"; }

} // namespace GameCore::Lua
