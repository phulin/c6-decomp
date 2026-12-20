#include "GameCore/Cache/Lua/IUnitArchaeology.hpp"
#include "GameCore/Cache/Unit/Archaeology.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27af690
const char * IUnitArchaeology::GetTypeName() { return "CacheUnitArchaeology"; }

// Linux XP2 RVA 0x27afdd0
void IUnitArchaeology::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
