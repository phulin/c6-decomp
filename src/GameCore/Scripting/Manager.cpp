#include "GameCore/Scripting/Manager.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ScriptSystem.hpp"
#include "Serialization/GameStream.hpp"

#include <codecvt>
#include <cwchar>
#include <locale>
#include <string>
#include <string_view>

namespace GameCore::Scripting {

namespace {

// Path::GetFileTitle is an external platform service.
Path::FixedBuffer fileTitle(std::wstring_view path) {
    path.remove_prefix(path.find_last_of(L"/\\") + 1);
    Path::FixedBuffer title;
    title.assign(path.substr(0, path.find_last_of(L'.')));
    return title;
}

} // namespace

// Linux XP2 RVA 0x2d4d080
Manager::Manager() = default;

// Linux XP2 RVA 0x2d4d090
Manager::~Manager() { Uninitialize(); }

// Linux XP2 RVA 0x2d4d0c0
void Manager::Uninitialize() {
    auto* scripts = Context::Globals::GetScriptSystem();
    for (auto& entry : m_aLuaStates)
        scripts->FreeLuaThread(entry.m_pkState);
    m_aLuaStates.clear();
}

// Linux XP2 RVA 0x2d4d170
bool Manager::Initialize() {
    Uninitialize();
    return true;
}

// Linux XP2 RVA 0x2d4d180
void Manager::StartupGame() {}

// Linux XP2 RVA 0x2d4d190
void Manager::ShutdownGame() { Uninitialize(); }

// Linux XP2 RVA 0x2d4d1e0
bool Manager::LoadGameplayScripts() {
    auto* scripts = Context::Globals::GetScriptSystem();
    if (!scripts) return true;
    const auto count = scripts->GetGameplayScriptCount();
    bool loaded = true;
    for (unsigned int i = 0; i < count; ++i)
        loaded &= LoadState(scripts->GetGameplayScript(i), true, true);
    return loaded;
}

// Linux XP2 RVA 0x2d4d260
bool Manager::LoadState(const wchar_t* path, bool allowRedirection, bool /*errorOnFail*/) {
    if (!path || !*path) return false;
    UnloadState(path);

    auto* scripts = Context::Globals::GetScriptSystem();
    const auto title = fileTitle(path);
    auto name = std::wstring_convert<std::codecvt_utf8<wchar_t>>{}.to_bytes(title.c_str());
    if (name.size() >= 260) {
        std::size_t end = 259;
        while ((name[end] & 0xc0) == 0x80) --end;
        name.resize(end);
    }
    if (!scripts->FileExists(path, allowRedirection)) return false;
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
void Manager::UnloadState(const wchar_t* path) {
    if (!path || !*path) return;
    auto* scripts = Context::Globals::GetScriptSystem();
    const auto title = fileTitle(path);
    for (auto it = m_aLuaStates.begin(); it != m_aLuaStates.end(); ++it) {
        if (::wcscasecmp(title.c_str(), (*it).m_szPath.c_str()) != 0) continue;
        scripts->FreeLuaThread((*it).m_pkState);
        m_aLuaStates.erase(it);
        break;
    }
}

// Linux XP2 RVA 0x2d4d630
Manager& Manager::GetInstance() {
    return Context::Globals::GetContext()->GetScripting();
}

// Linux XP2 RVA 0x2d4d7e0
Manager::StateEntry::StateEntry() noexcept : m_pkState(nullptr) {}

// Linux XP2 RVA 0x2d4d800
Manager::StateEntry::~StateEntry() = default;

// Linux XP2 RVA 0x2d4e160
Manager::StateEntry::StateEntry(StateEntry&& source) noexcept
    : m_szPath(source.m_szPath), m_pkState(source.m_pkState) {}

// Linux XP2 RVA 0x2d4e190
Manager::StateEntry::StateEntry(const StateEntry&) = default;

} // namespace GameCore::Scripting
