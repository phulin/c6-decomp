#pragma once

#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"

namespace GameCore::Lua::Args {

// Linux XP2 RVA 0x2171670
inline GameCore::Interfaces::IScriptSystemArgs1 * Handle::get() const {
    return m_Ptr;
}

// Linux XP2 RVA 0x21de280
inline GameCore::Interfaces::IScriptSystemArgs1 * Handle::operator->() const {
    return m_Ptr;
}

} // namespace GameCore::Lua::Args
