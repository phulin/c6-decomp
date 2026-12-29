#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ICityGrowth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca5510
const char * ICityGrowth::GetTypeName() { return "CityGrowth"; }

template City::Growth* ScopedInstance<ICityGrowth, City::Growth>::GetInstance(lua_State*, int, bool);

// Linux XP2 RVA 0x2ca52b0
void ICityGrowth::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetTurnsUntilGrowth, 0, "lGetTurnsUntilGrowth", 0);
    lua_setfield(L, t, "GetTurnsUntilGrowth");
    hks_pushnamedcclosure(L, lGetFoodSurplus, 0, "lGetFoodSurplus", 0);
    lua_setfield(L, t, "GetFoodSurplus");
    hks_pushnamedcclosure(L, lGetHousing, 0, "lGetHousing", 0);
    lua_setfield(L, t, "GetHousing");
    hks_pushnamedcclosure(L, lGetHousingFromWater, 0, "lGetHousingFromWater", 0);
    lua_setfield(L, t, "GetHousingFromWater");
    hks_pushnamedcclosure(L, lGetHousingFromBuildings, 0, "lGetHousingFromBuildings", 0);
    lua_setfield(L, t, "GetHousingFromBuildings");
    hks_pushnamedcclosure(L, lGetHousingFromImprovements, 0, "lGetHousingFromImprovements", 0);
    lua_setfield(L, t, "GetHousingFromImprovements");
    hks_pushnamedcclosure(L, lGetHousingFromDistricts, 0, "lGetHousingFromDistricts", 0);
    lua_setfield(L, t, "GetHousingFromDistricts");
    hks_pushnamedcclosure(L, lGetHousingFromCivics, 0, "lGetHousingFromCivics", 0);
    lua_setfield(L, t, "GetHousingFromCivics");
    hks_pushnamedcclosure(L, lGetAmenities, 0, "lGetAmenities", 0);
    lua_setfield(L, t, "GetAmenities");
    hks_pushnamedcclosure(L, lGetAmenitiesFromLuxuries, 0, "lGetAmenitiesFromLuxuries", 0);
    lua_setfield(L, t, "GetAmenitiesFromLuxuries");
    hks_pushnamedcclosure(L, lGetAmenitiesFromEntertainment, 0, "lGetAmenitiesFromEntertainment", 0);
    lua_setfield(L, t, "GetAmenitiesFromEntertainment");
    hks_pushnamedcclosure(L, lGetAmenitiesFromCivics, 0, "lGetAmenitiesFromCivics", 0);
    lua_setfield(L, t, "GetAmenitiesFromCivics");
    hks_pushnamedcclosure(L, lGetHappiness, 0, "lGetHappiness", 0);
    lua_setfield(L, t, "GetHappiness");
}

// Linux XP2 RVA 0x2ca5500
void ICityGrowth::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
