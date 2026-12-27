#include "GameCore/Scripting/Manager.hpp"
#include "Path/FixedBuffer.inl"
#include "Types/List.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Lua/API.hpp"
#include "lua_State.hpp"
#include "String/Buffer.hpp"
#include "String/Buffer.inl"
#include "au/GameCore/Scripting/State.cpp.h"

#include <cstddef>

namespace Path {
void GetFileTitle(const wchar_t*, wchar_t*, std::size_t);
}

namespace Platform {
int _wcsicmp(const wchar_t*, const wchar_t*);
}

namespace GameCore::Scripting {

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

} // namespace GameCore::Scripting
