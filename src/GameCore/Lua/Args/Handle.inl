#pragma once

#include "GameCore/Lua/Args/Handle.hpp"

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
