#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IMapConfiguration.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "au/GameCore/Lua/IMapConfiguration.cpp.h"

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

} // namespace GameCore::Lua
