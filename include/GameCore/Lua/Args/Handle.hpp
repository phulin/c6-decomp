#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Lua::Args {

class Handle {
public:
    // XP2 declaration 0x2171670
    GameCore::Interfaces::IScriptSystemArgs1 * get() const;
    // XP2 declaration 0x21de280
    GameCore::Interfaces::IScriptSystemArgs1 * operator->() const;
    // XP2 declaration 0x2d3e750
    Handle();
    // XP2 declaration 0x2d3e780
    Handle(unsigned int uiReserve);
    // XP2 declaration 0x2d3e7b0
    ~Handle();
    Handle(const Handle&) = delete;
    Handle& operator=(const Handle&) = delete;
private:
    GameCore::Interfaces::IScriptSystemArgs1 * m_Ptr;  // 0x0
};

} // namespace GameCore::Lua::Args
