#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class IScriptSystemArgs1; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Lua::Args {

class Handle {
    GameCore::Interfaces::IScriptSystemArgs1 * m_Ptr;
public:
    // XP2 declaration 0x2d3e750
    Handle();
    // XP2 declaration 0x2d3e780
    Handle(uint uiReserve);
    // XP2 declaration 0x2d3e7b0
    ~Handle();
    // XP2 declaration 0x21de280
    GameCore::Interfaces::IScriptSystemArgs1 * operator->() const;
    // XP2 declaration 0x2171670
    GameCore::Interfaces::IScriptSystemArgs1 * get() const;
};

// Linux XP2 RVA 0x2171670
inline GameCore::Interfaces::IScriptSystemArgs1 * Handle::get() const {
    return m_Ptr;
}

// Linux XP2 RVA 0x21de280
inline GameCore::Interfaces::IScriptSystemArgs1 * Handle::operator->() const {
    return m_Ptr;
}

} // namespace GameCore::Lua::Args

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
namespace GameCore::Lua::Args {
inline Handle::Handle(unsigned int uiReserve) : m_Ptr(nullptr) {
    auto * pScriptSystem = Context::Globals::GetScriptSystem();
    if (pScriptSystem) {
        m_Ptr = pScriptSystem->CreateArgs(uiReserve);
    }
}
}
