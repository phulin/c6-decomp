#include "GameCore/Lua/ICityGrowth.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca52b0
void ICityGrowth::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsUntilGrowth", lGetTurnsUntilGrowth);
    GameCore::Lua::detail::setMethod(L, t, "GetFoodSurplus", lGetFoodSurplus);
    GameCore::Lua::detail::setMethod(L, t, "GetHousing", lGetHousing);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingFromWater", lGetHousingFromWater);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingFromBuildings", lGetHousingFromBuildings);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingFromImprovements", lGetHousingFromImprovements);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingFromDistricts", lGetHousingFromDistricts);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingFromCivics", lGetHousingFromCivics);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenities", lGetAmenities);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromLuxuries", lGetAmenitiesFromLuxuries);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromEntertainment", lGetAmenitiesFromEntertainment);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromCivics", lGetAmenitiesFromCivics);
    GameCore::Lua::detail::setMethod(L, t, "GetHappiness", lGetHappiness);
}

// XP2 pending 0x2ca5520
int32_t ICityGrowth::lGetTurnsUntilGrowth(lua_State * L) {
    /* XP2 assembly
    0x2ca5520: mov    rsi,QWORD PTR [rip+0xe74591]        # 3b19ab8 <GameCore::City::Growth::GetTurnsUntilGrowth() const+0x128ee28>
    0x2ca5527: xor    edx,edx
    0x2ca5529: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca5520);
}

// XP2 pending 0x2ca5530
int32_t ICityGrowth::lGetFoodSurplus(lua_State * L) {
    /* XP2 assembly
    0x2ca5530: mov    rsi,QWORD PTR [rip+0xe7c921]        # 3b21e58 <GameCore::City::Growth::GetFoodSurplus() const+0x12976c8>
    0x2ca5537: xor    edx,edx
    0x2ca5539: jmp    1f9f1f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca5530);
}

// XP2 pending 0x2ca5540
int32_t ICityGrowth::lGetHousing(lua_State * L) {
    /* XP2 assembly
    0x2ca5540: mov    rsi,QWORD PTR [rip+0xe744e9]        # 3b19a30 <GameCore::City::Growth::GetHousing() const+0x128eac0>
    0x2ca5547: xor    edx,edx
    0x2ca5549: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca5540);
}

// XP2 pending 0x2ca5550
int32_t ICityGrowth::lGetHousingFromWater(lua_State * L) {
    /* XP2 assembly
    0x2ca5550: mov    rsi,QWORD PTR [rip+0xe6e449]        # 3b139a0 <GameCore::City::Growth::GetHousingFromWater() const+0x1288750>
    0x2ca5557: xor    edx,edx
    0x2ca5559: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca5550);
}

// XP2 pending 0x2ca5560
int32_t ICityGrowth::lGetHousingFromBuildings(lua_State * L) {
    /* XP2 assembly
    0x2ca5560: mov    rsi,QWORD PTR [rip+0xe6dc49]        # 3b131b0 <GameCore::City::Growth::GetHousingFromBuildings() const+0x1287e70>
    0x2ca5567: xor    edx,edx
    0x2ca5569: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca5560);
}

// XP2 pending 0x2ca5570
int32_t ICityGrowth::lGetHousingFromImprovements(lua_State * L) {
    /* XP2 assembly
    0x2ca5570: mov    rsi,QWORD PTR [rip+0xe63571]        # 3b08ae8 <GameCore::City::Growth::GetHousingFromImprovements() const+0x127d6f8>
    0x2ca5577: xor    edx,edx
    0x2ca5579: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca5570);
}

// XP2 pending 0x2ca5580
int32_t ICityGrowth::lGetHousingFromDistricts(lua_State * L) {
    /* XP2 assembly
    0x2ca5580: mov    rsi,QWORD PTR [rip+0xe72f59]        # 3b184e0 <GameCore::City::Growth::GetHousingFromDistricts() const+0x128cf80>
    0x2ca5587: xor    edx,edx
    0x2ca5589: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca5580);
}

// XP2 pending 0x2ca5590
int32_t ICityGrowth::lGetHousingFromCivics(lua_State * L) {
    /* XP2 assembly
    0x2ca5590: mov    rsi,QWORD PTR [rip+0xe72729]        # 3b17cc0 <GameCore::City::Growth::GetHousingFromCivics() const+0x13fdab0>
    0x2ca5597: xor    edx,edx
    0x2ca5599: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca5590);
}

// XP2 pending 0x2ca55a0
int32_t ICityGrowth::lGetAmenities(lua_State * L) {
    /* XP2 assembly
    0x2ca55a0: mov    rsi,QWORD PTR [rip+0xe60789]        # 3b05d30 <GameCore::City::Growth::GetAmenities() const+0x127b1c0>
    0x2ca55a7: xor    edx,edx
    0x2ca55a9: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca55a0);
}

// XP2 pending 0x2ca55b0
int32_t ICityGrowth::lGetAmenitiesFromLuxuries(lua_State * L) {
    /* XP2 assembly
    0x2ca55b0: mov    rsi,QWORD PTR [rip+0xe6f709]        # 3b14cc0 <GameCore::City::Growth::GetAmenitiesFromLuxuries() const+0x1289470>
    0x2ca55b7: xor    edx,edx
    0x2ca55b9: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca55b0);
}

// XP2 pending 0x2ca55c0
int32_t ICityGrowth::lGetAmenitiesFromEntertainment(lua_State * L) {
    /* XP2 assembly
    0x2ca55c0: mov    rsi,QWORD PTR [rip+0xe737f9]        # 3b18dc0 <GameCore::City::Growth::GetAmenitiesFromEntertainment() const+0x128d3e0>
    0x2ca55c7: xor    edx,edx
    0x2ca55c9: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca55c0);
}

// XP2 pending 0x2ca55d0
int32_t ICityGrowth::lGetAmenitiesFromCivics(lua_State * L) {
    /* XP2 assembly
    0x2ca55d0: mov    rsi,QWORD PTR [rip+0xe667b9]        # 3b0bd90 <GameCore::City::Growth::GetAmenitiesFromCivics() const+0x13f1b20>
    0x2ca55d7: xor    edx,edx
    0x2ca55d9: jmp    1e60200 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca55d0);
}

// XP2 pending 0x2ca55e0
int32_t ICityGrowth::lGetHappiness(lua_State * L) {
    /* XP2 assembly
    0x2ca55e0: mov    rsi,QWORD PTR [rip+0xe73161]        # 3b18748 <GameCore::City::Growth::GetHappiness() const+0x128d758>
    0x2ca55e7: xor    edx,edx
    0x2ca55e9: jmp    1f00380 <int GameCore::Lua::MethodWrapper<GameCore::Lua::ICityGrowth, GameCore::City::Growth>::BasicLuaMethod<GameCore::HappinessTypes>(lua_State*, GameCore::HappinessTypes (GameCore::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x2ca55e0);
}

// Linux XP2 RVA 0x2ca5500
void ICityGrowth::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca5510
const char* ICityGrowth::GetTypeName() { return "CityGrowth"; }

} // namespace GameCore::Lua
