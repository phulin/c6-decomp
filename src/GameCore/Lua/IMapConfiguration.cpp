#include "GameCore/Lua/IMapConfiguration.hpp"
#include "GameCore/Configuration/Map/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Lua/API.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "au/GameCore/Lua/IMapConfiguration.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5b40
const char * IMapConfiguration::GetInstanceName() { return "MapConfiguration"; }

// Linux XP2 RVA 0x2cc5b70
void IMapConfiguration::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetValue, "GetValue");
}

// Linux XP2 RVA 0x2cc5b50
const Configuration::Map::Instance* IMapConfiguration::GetInstance(lua_State*, int) {
    return &Context::Globals::GetContext()->GetConfiguration().GetMapConfiguration();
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
    int32 result = 0;
    if (pkVariant) {
        Context::Globals::GetScriptSystem()->PushDataVariantValue(L, *pkVariant);
        result = 1;
    }
    return result;
}

} // namespace GameCore::Lua
