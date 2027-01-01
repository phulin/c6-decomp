#include "CivTech/Libs/Lua/Lua_Common.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDefinitions.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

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

// Linux XP2 RVA 0x2780610
uint GetTypeHashFromIndex(GameCore::DefinitionTypes::TypeHash eTypeHash, uint uiTypeIndex) {
    switch (static_cast<uint>(eTypeHash)) {
    case 0xd23c514au: return GameCore::Types::GetHashT<GameCore::ImprovementTypes>(GameCore::HashID(uiTypeIndex));
    case 0xd8a30267u: return GameCore::Types::GetHashT<GameCore::BuildingTypes>(GameCore::HashID(uiTypeIndex));
    case 0x15d11e18u: return GameCore::Types::GetHashT<GameCore::UnitTypes>(GameCore::HashID(uiTypeIndex));
    case 0xdf6d7483u: return GameCore::Types::GetHashT<GameCore::FeatureTypes>(GameCore::HashID(uiTypeIndex));
    case 0x855d97a5u: return GameCore::Types::GetHashT<GameCore::ResourceTypes>(GameCore::HashID(uiTypeIndex));
    case 0x126f942eu: return GameCore::Types::GetHashT<GameCore::CivilizationTypes>(GameCore::HashID(uiTypeIndex));
    case 0xfae4d2aeu: return GameCore::Types::GetHashT<GameCore::LeaderTypes>(GameCore::HashID(uiTypeIndex));
    case 0xb1ee7844u: return GameCore::Types::GetHashT<GameCore::YieldTypes>(GameCore::HashID(uiTypeIndex));
    case 0xff7a3d6fu: return GameCore::Types::GetHashT<GameCore::PolicyTypes>(GameCore::HashID(uiTypeIndex));
    }
    return 0;
}

// Linux XP2 RVA 0x2780460
int32 IDefinitions::lGetTypeHash(lua_State * L) {
    const int iParamCount = lua_gettop(L);
    if (iParamCount >= 2) {
        const int iTypeID = lua_tointeger(L, 1);
        const GameCore::HashID iTypeValue(lua_tointeger(L, 2));
        if (iTypeValue.IsHash()) {
            lua_pushinteger(L, iTypeValue.ID);
            return 1;
        }
        if (iTypeValue.IsIndex()) {
            const uint id = GameCore::Cache::Lua::GetTypeHashFromIndex(
                static_cast<GameCore::DefinitionTypes::TypeHash>(iTypeID), iTypeValue.ID);
            if (id != 0) {
                lua_pushinteger(L, id);
                return 1;
            }
        }
    }
    return 0;
}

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
