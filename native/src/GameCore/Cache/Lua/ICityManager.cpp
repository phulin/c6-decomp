#include "GameCore/Cache/Lua/ICityManager.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277bc90
void ICityManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lCanStartOperation, "CanStartOperation");
    RegisterMethod(L, lRequestOperation, "RequestOperation");
    RegisterMethod(L, lGetOperationTargets, "GetOperationTargets");
    RegisterMethod(L, lCanStartCommand, "CanStartCommand");
    RegisterMethod(L, lRequestCommand, "RequestCommand");
    RegisterMethod(L, lGetCommandTargets, "GetCommandTargets");
    RegisterMethod(L, lGetCity, "GetCity");
    RegisterMethod(L, lGetCityAt, "GetCityAt");
    RegisterMethod(L, lGetDistrictAt, "GetDistrictAt");
    RegisterMethod(L, lIsCity, "IsCity");
    RegisterMethod(L, lIsDistrict, "IsDistrict");
}

// Linux XP2 RVA 0x277c990
const char * ICityManager::GetInstanceName() { return "CityManager"; }

} // namespace GameCore::Cache::Lua
