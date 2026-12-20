#include "GameCore/Lua/INotificationInstance.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd00c0
void INotificationInstance::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd0670
const char * INotificationInstance::GetTypeName() { return "NotificationInstance"; }

} // namespace GameCore::Lua
