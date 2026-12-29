#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "au/GameCore/Lua/IPlayerReligion.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdbca0
void IPlayerReligion::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetFaithYield, 0, "lGetFaithYield", 0);
    lua_setfield(L, t, "GetFaithYield");
    hks_pushnamedcclosure(L, lGetFaithBalance, 0, "lGetFaithBalance", 0);
    lua_setfield(L, t, "GetFaithBalance");
    hks_pushnamedcclosure(L, lSetFaithBalance, 0, "lSetFaithBalance", 0);
    lua_setfield(L, t, "SetFaithBalance");
    hks_pushnamedcclosure(L, lChangeFaithBalance, 0, "lChangeFaithBalance", 0);
    lua_setfield(L, t, "ChangeFaithBalance");
    hks_pushnamedcclosure(L, lHasLaunchedInquisition, 0, "lHasLaunchedInquisition", 0);
    lua_setfield(L, t, "HasLaunchedInquisition");
    hks_pushnamedcclosure(L, lGetPantheon, 0, "lGetPantheon", 0);
    lua_setfield(L, t, "GetPantheon");
    hks_pushnamedcclosure(L, lCanCreatePantheon, 0, "lCanCreatePantheon", 0);
    lua_setfield(L, t, "CanCreatePantheon");
    hks_pushnamedcclosure(L, lGetReligionInMajorityOfCities, 0, "lGetReligionInMajorityOfCities", 0);
    lua_setfield(L, t, "GetReligionInMajorityOfCities");
    hks_pushnamedcclosure(L, lGetReligionTypeCreated, 0, "lGetReligionTypeCreated", 0);
    lua_setfield(L, t, "GetReligionTypeCreated");
    hks_pushnamedcclosure(L, lSetHolyCity, 0, "lSetHolyCity", 0);
    lua_setfield(L, t, "SetHolyCity");
    hks_pushnamedcclosure(L, lChangeNumBeliefsEarned, 0, "lChangeNumBeliefsEarned", 0);
    lua_setfield(L, t, "ChangeNumBeliefsEarned");
}

// Linux XP2 RVA 0x2cdbed0
int32 IPlayerReligion::lChangeNumBeliefsEarned(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    instance->ChangeNumBeliefsEarned(lua_tointeger(L, 2));
    return 0;
}

// Linux XP2 RVA 0x2cdbe90
int32 IPlayerReligion::lSetHolyCity(lua_State* L) {
    GetInstance(L, 1, true)->SetHolyCity(Utility::GetCityInstance(L, 2));
    return 0;
}

} // namespace GameCore::Lua
