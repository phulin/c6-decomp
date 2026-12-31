#include "CivTech/Libs/FileSystem/Common/Path_Builder.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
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
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_EASTLAllocators.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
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

Manager::Manager() = default;
}

void GameCore::Scripting::Manager::StartupGame() {
}

namespace GameCore::Scripting {

Manager::~Manager() { Uninitialize(); }

} // namespace GameCore::Scripting

namespace GameCore::Scripting {

// Linux XP2 RVA 0x2d4d260
bool Manager::LoadState(const ::Types::IOPath* path, bool allowRedirection,
                        bool /*errorOnFail*/) {
    bool bLoaded = false;
    if (path && *path) {
        UnloadState(path);

        auto* scripts = Context::Globals::GetScriptSystem();
        Path::FixedBuffer title;
        Path::GetFileTitle(path, title.GetBufferWriter(), title.GetBufferSize());

        String::Buffer<260, String::UTF8> name;
        name.TranslateFrom<String::IOPathEncoding>(title.c_str());
        const bool bFound = scripts->FileExists(path, allowRedirection);
        if (bFound) {
            auto* state = scripts->CreateLuaThread(name.c_str(), false);
            bLoaded = scripts->LoadFile(state, path);
            if (!bLoaded) {
                scripts->FreeLuaThread(state);
                state = nullptr;
            }
            if (state) {
                m_aLuaStates.push_back(StateEntry());
                m_aLuaStates.back().m_pkState = state;
                m_aLuaStates.back().m_szPath = title;
                scripts->ExposeStateToTuner(state);
            }
        }
    }
    return bLoaded;
}

// Linux XP2 RVA 0x2d4d450
void Manager::UnloadState(const ::Types::IOPath* path) {
    if (path && *path) {
        auto* scripts = Context::Globals::GetScriptSystem();
        Path::FixedBuffer title;
        Path::GetFileTitle(path, title.GetBufferWriter(), title.GetBufferSize());

        for (auto it = m_aLuaStates.begin(); it != m_aLuaStates.end(); ++it) {
            if (Platform::_stricmp(title.c_str(), (*it).m_szPath.c_str()) == 0) {
            scripts->FreeLuaThread((*it).m_pkState);
            m_aLuaStates.erase(it);
            break;
            }
        }
    }
}

} // namespace GameCore::Scripting
