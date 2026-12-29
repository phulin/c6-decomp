#include "Civ6/Src/GameCore/Shared/Tuner_Manager.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"

namespace GameCore::Tuner {

// Linux XP2 RVA 0x2d56390
Manager::Manager() : m_pkPrimaryLuaState(nullptr) {}

// Linux XP2 RVA 0x2d563a0
Manager::~Manager() {
    Uninitialize();
}

// Linux XP2 RVA 0x2d563e0
void Manager::Uninitialize() {
    auto* scripts = Context::Globals::GetScriptSystem();
    if (m_pkPrimaryLuaState) {
        scripts->FreeLuaThread(m_pkPrimaryLuaState);
        m_pkPrimaryLuaState = nullptr;
    }
    for (auto it = m_aLuaStates.begin(); it != m_aLuaStates.end(); ++it)
        scripts->FreeLuaThread((*it).m_pkState);
    m_aLuaStates.clear();
}

// Linux XP2 RVA 0x2d564b0
void Manager::Initialize() {
    Uninitialize();
    auto* scripts = Context::Globals::GetScriptSystem();
    m_pkPrimaryLuaState = scripts->CreateLuaThread("GameCore_Tuner", true);
    if (m_pkPrimaryLuaState) scripts->ExposeStateToTuner(m_pkPrimaryLuaState);
}

// Linux XP2 RVA 0x2d56c70
Manager::StateEntry::StateEntry() {
    m_pkState = nullptr;
}

} // namespace GameCore::Tuner

#ifdef _MSC_VER
#include "Host/Windows/ListConst.inl"
namespace Path { void GetFileTitle(const wchar_t*, wchar_t*, std::size_t); }
namespace Platform { int _wcsicmp(const wchar_t*, const wchar_t*); }

namespace GameCore::Tuner {

bool Manager::IsStateLoaded(const ::Types::IOPath* path) const {
    if (!path || !*path) return false;
    Path::FixedBuffer title;
    Path::GetFileTitle(path, title.GetBufferWriter(), title.GetBufferSize());
    for (auto it = m_aLuaStates.begin(); it != m_aLuaStates.end(); ++it) {
        if (Platform::_wcsicmp(title.c_str(), (*it).m_szPath.c_str()) == 0) return true;
    }
    return false;
}

void Manager::LoadState(const ::Types::IOPath* path) {
    if (!path || !*path) return;
    UnloadState(path);
    auto* scripts = Context::Globals::GetScriptSystem();
    Path::FixedBuffer title;
    Path::GetFileTitle(path, title.GetBufferWriter(), title.GetBufferSize());
    String::Buffer<260, String::UTF8> name;
    name.TranslateFrom<String::WIDE_CHAR>(title.c_str());
    auto* state = scripts->CreateLuaThread(name.c_str(), true);
    if (!scripts->LoadFile(state, path)) {
        scripts->FreeLuaThread(state);
        return;
    }
    if (state) {
        m_aLuaStates.push_back(StateEntry{});
        m_aLuaStates.back().m_pkState = state;
        m_aLuaStates.back().m_szPath = title;
        scripts->ExposeStateToTuner(state);
    }
}

void Manager::UnloadState(const ::Types::IOPath* path) {
    if (!path || !*path) return;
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

} // namespace GameCore::Tuner
#endif
