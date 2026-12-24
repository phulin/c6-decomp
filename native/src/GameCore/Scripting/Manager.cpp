#include "GameCore/Scripting/Manager.hpp"
#include "Types/List.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Lua/API.hpp"
#include "lua_State.hpp"
#include "GameCore/Context/Instance.hpp"
#include "String/Buffer.hpp"
#include "String/Buffer.inl"

#include <cstddef>

namespace Path {
void GetFileTitle(const wchar_t*, wchar_t*, std::size_t);
}

namespace Platform {
int _wcsicmp(const wchar_t*, const wchar_t*);
}

// Linux XP2 RVA 0x2d4d180
void GameCore::Scripting::Manager::StartupGame() {
}

namespace GameCore::Scripting {

// Linux XP2 RVA 0x2d4d090
Manager::~Manager() { Uninitialize(); }

// Linux XP2 RVA 0x2d4d170
bool Manager::Initialize() {
    Uninitialize();
    return true;
}

// Linux XP2 RVA 0x2d4d0c0
void Manager::Uninitialize() {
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

// Linux XP2 RVA 0x2d4d260
bool Manager::LoadState(const ::Types::IOPath* path, bool allowRedirection,
                        bool /*errorOnFail*/) {
    if (!path || !*path) return false;
    UnloadState(path);

    auto* scripts = Context::Globals::GetScriptSystem();
    Path::FixedBuffer title;
    Path::GetFileTitle(path, title.GetBufferWriter(), title.GetBufferSize());

    String::Buffer<260, String::UTF8> name;
    name.TranslateFrom<String::WIDE_CHAR>(title.c_str());
    const bool found = scripts->FileExists(path, allowRedirection);
    if (!found) return false;

    auto* state = scripts->CreateLuaThread(name.c_str(), false);
    if (!scripts->LoadFile(state, path)) {
        scripts->FreeLuaThread(state);
        return false;
    }
    if (state) {
        m_aLuaStates.push_back(StateEntry{});
        m_aLuaStates.back().m_pkState = state;
        m_aLuaStates.back().m_szPath = title;
        scripts->ExposeStateToTuner(state);
    }
    return true;
}

// Linux XP2 RVA 0x2d4d450
void Manager::UnloadState(const ::Types::IOPath* path) {
    if (path && *path) {
        auto* scripts = Context::Globals::GetScriptSystem();
        Path::FixedBuffer title;
        Path::GetFileTitle(path, title.GetBufferWriter(), title.GetBufferSize());

        for (auto it = m_aLuaStates.begin(); it != m_aLuaStates.end(); ++it) {
            if (Platform::_wcsicmp(title.c_str(), (*it).m_szPath.c_str()) != 0) continue;
            scripts->FreeLuaThread((*it).m_pkState);
            m_aLuaStates.erase(it);
            break;
        }
    }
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

// Linux XP2 RVA 0x2d4d080
Manager::Manager() = default;

} // namespace GameCore::Scripting
