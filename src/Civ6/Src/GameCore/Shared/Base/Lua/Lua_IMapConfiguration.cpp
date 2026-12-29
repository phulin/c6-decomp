#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IMapConfiguration.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Palette.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_List.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5b40
const char * IMapConfiguration::GetInstanceName() { return "MapConfiguration"; }

// Linux XP2 RVA 0x2cc5b70
void IMapConfiguration::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetValue, "GetValue");
}

// Linux XP2 RVA 0x2cc5b90
int32 IMapConfiguration::lGetValue(lua_State* L) {
    const Configuration::Game::Instance& kConfig =
        Context::Globals::GetContext()->GetConfiguration();
    Data::VariantKey hKey;
    if (lua_isnumber(L, 1)) {
        hKey = static_cast<Data::VariantKey>(lua_tointeger(L, 1));
    } else {
        if (!lua_isstring(L, 1)) return 0;
        const char* pszString = lua_tostring(L, 1);
        if (!*pszString) return 0;
        hKey = Utilities::MakeHash(pszString);
    }

    const Data::TypedVariant* pkVariant =
        kConfig.GetMapConfiguration().GetValues().FindVariant(hKey);
    if (pkVariant) {
        Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *pkVariant);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc5b50
const Configuration::Map::Instance* IMapConfiguration::GetInstance(lua_State*, int) {
    return &Context::Globals::GetContext()->GetConfiguration().GetMapConfiguration();
}

} // namespace GameCore::Lua
