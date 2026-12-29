#include "Civ6/Src/GameCore/XP2/Target/Target_Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Game_Instance.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::XP2::Context {

// Linux XP2 RVA 0x3c00658
::Types::GUID CIV6_DLL_GUID = {0x347ab2c4, 0x678f, 0x4ae1, {0xbc, 0xc5, 0x21, 0x1f, 0xb7, 0xa5, 0x3a, 0xb2}};
// Linux XP2 RVA 0x3c00668
const char* CIV6_DLL_VERSION = "1.0.0";
// Linux XP2 RVA 0x3c00670
uint CIV6_SERIALIZATION_MAJOR_VERSION = 1;
// Linux XP2 RVA 0x3c07d10
uint CIV6_SERIALIZATION_MINOR_VERSION = 0;
// Linux XP2 RVA 0x3c00678
const char* CIV6_SERIALIZATION_EXTENDED_VERSION_INFO = "";

constexpr const char* source =
    C6_GAME_FILE(R"(XP2\Target\Target_Context_Instance.cpp)", "XP2/Target/Target_Context_Instance.cpp");

// Linux XP2 RVA 0x2d769d0
GameCore::Game::Instance* Instance::CreateGame() {
    return new (Platform::GetMemBlockType(), source, 0x2b, 0x33, 0)
        GameCore::XP2::Game::Instance(this);
}

// Linux XP2 RVA 0x2d76ad0
::Types::GUID Instance::GetDLLGUID() const { return CIV6_DLL_GUID; }

// Linux XP2 RVA 0x2d76ae0
const char* Instance::GetDLLVersion() const { return CIV6_DLL_VERSION; }

// Linux XP2 RVA 0x2d76af0
void Instance::GetSerializationVersion(uint* major, uint* minor, const char** extended) const {
    if (major) *major = CIV6_SERIALIZATION_MAJOR_VERSION;
    if (minor) *minor = CIV6_SERIALIZATION_MINOR_VERSION;
    if (extended) *extended = CIV6_SERIALIZATION_EXTENDED_VERSION_INFO;
}

// Linux XP2 RVA 0x2d76ac0
void GameCore::XP2::Context::Instance::RegisterComponents(uint) {}

// Linux XP2 RVA 0x2d76a50
GameCore::Cache::Context::Instance * Instance::CreateCacheContext() {
    return new (Platform::GetMemBlockType(), source, 0x32, 0x33, 0)
        GameCore::XP2::Cache::Context::Instance();
}

Instance::Instance() {}
}
