#include "GameCore/Types/Functions.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/PolicyTypes.hpp"
#include "GameCore/LeaderTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "auto/GameCore/HashID.inl"
#include "GameCore/HashID.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/DefinitionTypes/TypeHash.hpp"
#include "GameCore/Cache/Lua/IDefinitions.hpp"
#include "GameCore/Lua/API.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27803b0
void IDefinitions::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x27803c0
int IDefinitions::pRegister(lua_State* L) {
    lua_createtable(L, 0, 0);
    lua_pushvalue(L, -1);
    lua_setglobal(L, "Definitions");
    hks_pushnamedcclosure(L, lGetTypeHash, 0, "lGetTypeHash", 0);
    lua_setfield(L, -2, "GetTypeHash");
    hks_pushnamedcclosure(L, lGetTypeName, 0, "lGetTypeName", 0);
    lua_setfield(L, -2, "GetTypeName");
    lua_pop(L, 1);
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2780460
int32 IDefinitions::lGetTypeHash(lua_State * L) {
    if (lua_gettop(L) >= 2) {
        const auto value = lua_tointeger(L, 1);
        GameCore::HashID hashID(lua_tointeger(L, 2));
        if (hashID.IsHash()) {
            lua_pushinteger(L, hashID.ID);
            return 1;
        }
        if (hashID.IsIndex()) {
            const auto typeHashFromIndex = GameCore::Cache::Lua::GetTypeHashFromIndex(static_cast<GameCore::DefinitionTypes::TypeHash>(value), hashID.ID);
            if (typeHashFromIndex != 0) {
                lua_pushinteger(L, typeHashFromIndex);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27804f0
int32 IDefinitions::lGetTypeName(lua_State * L) {
    if (lua_gettop(L) >= 2) {
        const auto value = lua_tointeger(L, 1);
        GameCore::HashID hashID(lua_tointeger(L, 2));
        if (value > -546474878) {
            if (value > -8766098) {
                if (value != -8766097) {
                    if (value != 309302318) {
                        if (value == 366026264) {
                            lua_pushstring(L, GameCore::Types::GetNameT<GameCore::UnitTypes>(hashID));
                            return 1;
                        }
                        return 0;
                    }
                    lua_pushstring(L, GameCore::Types::GetNameT<GameCore::CivilizationTypes>(hashID));
                    return 1;
                }
                lua_pushstring(L, GameCore::Types::GetNameT<GameCore::PolicyTypes>(hashID));
                return 1;
            }
            if (value != -546474877) {
                if (value == -85667154) {
                    lua_pushstring(L, GameCore::Types::GetNameT<GameCore::LeaderTypes>(hashID));
                    return 1;
                }
                return 0;
            }
            lua_pushstring(L, GameCore::Types::GetNameT<GameCore::FeatureTypes>(hashID));
            return 1;
        }
        if (value <= -767798967) {
            if (value != -2057463899) {
                if (value == -1309771708) {
                    lua_pushstring(L, GameCore::Types::GetNameT<GameCore::YieldTypes>(hashID));
                    return 1;
                }
                return 0;
            }
            lua_pushstring(L, GameCore::Types::GetNameT<GameCore::ResourceTypes>(hashID));
            return 1;
        }
        if (value != -767798966) {
            if (value == -660405657) {
                lua_pushstring(L, GameCore::Types::GetNameT<GameCore::BuildingTypes>(hashID));
                return 1;
            }
            return 0;
        }
        lua_pushstring(L, GameCore::Types::GetNameT<GameCore::ImprovementTypes>(hashID));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2780610
uint GetTypeHashFromIndex(GameCore::DefinitionTypes::TypeHash eTypeHash, uint uiTypeIndex) {
    switch (static_cast<int>(eTypeHash)) {
    case 366026264: return GameCore::Types::GetHashT<GameCore::UnitTypes>(GameCore::HashID(uiTypeIndex));
    case 309302318: return GameCore::Types::GetHashT<GameCore::CivilizationTypes>(GameCore::HashID(uiTypeIndex));
    case -8766097: return GameCore::Types::GetHashT<GameCore::PolicyTypes>(GameCore::HashID(uiTypeIndex));
    case -85667154: return GameCore::Types::GetHashT<GameCore::LeaderTypes>(GameCore::HashID(uiTypeIndex));
    case -546474877: return GameCore::Types::GetHashT<GameCore::FeatureTypes>(GameCore::HashID(uiTypeIndex));
    case -660405657: return GameCore::Types::GetHashT<GameCore::BuildingTypes>(GameCore::HashID(uiTypeIndex));
    case -767798966: return GameCore::Types::GetHashT<GameCore::ImprovementTypes>(GameCore::HashID(uiTypeIndex));
    case -1309771708: return GameCore::Types::GetHashT<GameCore::YieldTypes>(GameCore::HashID(uiTypeIndex));
    case -2057463899: return GameCore::Types::GetHashT<GameCore::ResourceTypes>(GameCore::HashID(uiTypeIndex));
    }
    return 0;
}

} // namespace GameCore::Cache::Lua
