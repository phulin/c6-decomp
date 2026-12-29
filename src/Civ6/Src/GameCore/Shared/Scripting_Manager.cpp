#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_List.parts/List.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#ifdef C6_NATIVE_SCRIPTS
#include "Host/Scripting/WorldCongress.hpp"
#include "au/GameCore/Scripting/Manager.cpp.h"
#endif

namespace GameCore::Scripting {

// Linux XP2 RVA 0x2d4d170
bool Manager::Initialize() {
    Uninitialize();
    return true;
}

// Linux XP2 RVA 0x2d4d0c0
void Manager::Uninitialize() {
#ifdef C6_NATIVE_SCRIPTS
    // Frees the C++ WorldCongress.lua with the Lua states.
    Host::Scripting::WorldCongress::Unload();
#endif
    auto* scripts = Context::Globals::GetScriptSystem();
    for (auto it = m_aLuaStates.begin(); it != m_aLuaStates.end(); ++it)
        scripts->FreeLuaThread((*it).m_pkState);
    m_aLuaStates.clear();
}

// Linux XP2 RVA 0x2d4d1a0
bool Manager::IsGameCoreState(lua_State* state) const {
    lua_getglobal(state, "GameCoreState");
    const bool isState = !lua_isnil(state, -1);
    lua_pop(state, 1);
    return isState;
}

// Linux XP2 RVA 0x2d4d1e0
bool Manager::LoadGameplayScripts() {
#ifdef C6_NATIVE_SCRIPTS
    // The expansion's Scripts/WorldCongress.lua, which this ruleset always
    // loads, in C++. Reloading starts fresh, as LoadState does.
    Host::Scripting::WorldCongress::Load();
#endif
    bool success = true;
    auto* scripts = Context::Globals::GetScriptSystem();
    if (scripts) {
        const unsigned int count = scripts->GetGameplayScriptCount();
        for (unsigned int index = 0; index < count; ++index) {
            const auto* script = scripts->GetGameplayScript(index);
            success &= LoadState(script, true, true);
        }
    }
    return success;
}

// Linux XP2 RVA 0x2d4d190
void Manager::ShutdownGame() { Uninitialize(); }

// Linux XP2 RVA 0x2d4d630
GameCore::Scripting::Manager & Manager::GetInstance() {
    return Context::Globals::GetContext()->GetScripting();
}

// Linux XP2 RVA 0x2d4d7e0
Manager::StateEntry::StateEntry()
    : m_pkState(nullptr) {}

} // namespace GameCore::Scripting

namespace GameCore::Scripting {
Manager::Manager() = default;
}

void GameCore::Scripting::Manager::StartupGame() {
}

namespace GameCore::Scripting {

Manager::~Manager() { Uninitialize(); }

} // namespace GameCore::Scripting
