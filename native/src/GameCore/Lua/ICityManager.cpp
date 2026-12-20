#include "GameCore/Lua/ICityManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Lua/ICity.hpp"
#include "GameCore/Lua/IDistrict.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca5860
void ICityManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetCity, "GetCity");
    RegisterMethod(L, lGetCityAt, "GetCityAt");
    RegisterMethod(L, lDestroyCity, "DestroyCity");
    RegisterMethod(L, lTransferCity, "TransferCity");
    RegisterMethod(L, lTransferCityToFreeCities, "TransferCityToFreeCities");
    RegisterMethod(L, lSetAsCapital, "SetAsCapital");
    RegisterMethod(L, lSetAsOriginalCapital, "SetAsOriginalCapital");
    RegisterMethod(L, lGetDistrict, "GetDistrict");
    RegisterMethod(L, lGetDistrictAt, "GetDistrictAt");
    RegisterMethod(L, lDestroyDistrict, "DestroyDistrict");
}

// Linux XP2 RVA 0x2ca5f50
const char * ICityManager::GetInstanceName() { return "CityManager"; }

// Linux XP2 RVA 0x2ca57e0
void ICityManager::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_unique<ICityManager>();
    RegisterMethods(L);
}

} // namespace GameCore::Lua
