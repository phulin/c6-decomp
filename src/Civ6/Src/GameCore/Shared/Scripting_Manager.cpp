#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Reconstruction/src/String/Buffer.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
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
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.inl"
#include <cstddef>

#ifdef C6_NATIVE_SCRIPTS
#include "Host/Scripting/WorldCongress.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_EASTLAllocators.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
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

Manager::Manager() = default;
}

void GameCore::Scripting::Manager::StartupGame() {
}

namespace GameCore::Scripting {

Manager::~Manager() { Uninitialize(); }

} // namespace GameCore::Scripting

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
