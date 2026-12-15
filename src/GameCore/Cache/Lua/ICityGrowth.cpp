#include "GameCore/Cache/Lua/ICityGrowth.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277b060
void ICityGrowth::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<ICityGrowth>();
}

// Linux XP2 RVA 0x277b0e0
void ICityGrowth::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetCity", lGetCity);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsUntilGrowth", lGetTurnsUntilGrowth);
    GameCore::Lua::detail::setMethod(L, t, "GetTurnsUntilStarvation", lGetTurnsUntilStarvation);
    GameCore::Lua::detail::setMethod(L, t, "GetFoodSurplus", lGetFoodSurplus);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingGrowthModifier", lGetHousingGrowthModifier);
    GameCore::Lua::detail::setMethod(L, t, "GetHappinessGrowthModifier", lGetHappinessGrowthModifier);
    GameCore::Lua::detail::setMethod(L, t, "GetOtherGrowthModifier", lGetOtherGrowthModifier);
    GameCore::Lua::detail::setMethod(L, t, "GetOccupationGrowthModifier", lGetOccupationGrowthModifier);
    GameCore::Lua::detail::setMethod(L, t, "GetOverallGrowthModifier", lGetOverallGrowthModifier);
    GameCore::Lua::detail::setMethod(L, t, "GetHousing", lGetHousing);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingFromWater", lGetHousingFromWater);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingFromBuildings", lGetHousingFromBuildings);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingFromImprovements", lGetHousingFromImprovements);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingFromDistricts", lGetHousingFromDistricts);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingFromCivics", lGetHousingFromCivics);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingFromGreatPeople", lGetHousingFromGreatPeople);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingFromStartingEra", lGetHousingFromStartingEra);
    GameCore::Lua::detail::setMethod(L, t, "GetHousingFromGreatWorks", lGetHousingFromGreatWorks);
    GameCore::Lua::detail::setMethod(L, t, "GetFood", lGetFood);
    GameCore::Lua::detail::setMethod(L, t, "GetGrowthThreshold", lGetGrowthThreshold);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesNeeded", lGetAmenitiesNeeded);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenities", lGetAmenities);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromLuxuries", lGetAmenitiesFromLuxuries);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromEntertainment", lGetAmenitiesFromEntertainment);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromCivics", lGetAmenitiesFromCivics);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromGreatPeople", lGetAmenitiesFromGreatPeople);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromCityStates", lGetAmenitiesFromCityStates);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromReligion", lGetAmenitiesFromReligion);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromNationalParks", lGetAmenitiesFromNationalParks);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromStartingEra", lGetAmenitiesFromStartingEra);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromImprovements", lGetAmenitiesFromImprovements);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesLostFromWarWeariness", lGetAmenitiesLostFromWarWeariness);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesLostFromBankruptcy", lGetAmenitiesLostFromBankruptcy);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromDistricts", lGetAmenitiesFromDistricts);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromNaturalWonders", lGetAmenitiesFromNaturalWonders);
    GameCore::Lua::detail::setMethod(L, t, "GetAmenitiesFromTraits", lGetAmenitiesFromTraits);
    GameCore::Lua::detail::setMethod(L, t, "GetHappiness", lGetHappiness);
    GameCore::Lua::detail::setMethod(L, t, "GetHappinessNonFoodYieldModifier", lGetHappinessNonFoodYieldModifier);
}

// XP2 pending 0x277b780
int32_t ICityGrowth::lGetCity(lua_State * L) {
    /* XP2 assembly
    0x277b780: push   rbx
    0x277b781: mov    rbx,rdi
    0x277b784: mov    esi,0x1
    0x277b789: mov    edx,0x1
    0x277b78e: call   1e5f870 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::GetInstance(lua_State*, int, bool)@plt>
    0x277b793: mov    rdi,rax
    0x277b796: call   1f58000 <GameCore::Cache::City::Growth::GetCity() const@plt>
    0x277b79b: mov    rdi,rbx
    0x277b79e: mov    rsi,rax
    0x277b7a1: call   1e6c1d0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance>::Push(lua_State*, GameCore::Cache::City::Instance*)@plt>
    0x277b7a6: mov    eax,0x1
    0x277b7ab: pop    rbx
    0x277b7ac: ret
    */
    xp2::unimplemented(0x277b780);
}

// Linux XP2 RVA 0x277b7b0
ICityGrowth::ICityGrowth() = default;

// XP2 pending 0x277b7d0
int32_t ICityGrowth::lGetTurnsUntilGrowth(lua_State * L) {
    /* XP2 assembly
    0x277b7d0: mov    rsi,QWORD PTR [rip+0x13952c9]        # 3b10aa0 <GameCore::Cache::City::Growth::GetTurnsUntilGrowth() const+0x13f6ba0>
    0x277b7d7: xor    edx,edx
    0x277b7d9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b7d0);
}

// XP2 pending 0x277b7e0
int32_t ICityGrowth::lGetTurnsUntilStarvation(lua_State * L) {
    /* XP2 assembly
    0x277b7e0: mov    rsi,QWORD PTR [rip+0x138f651]        # 3b0ae38 <GameCore::Cache::City::Growth::GetTurnsUntilStarvation() const+0x13f0f28>
    0x277b7e7: xor    edx,edx
    0x277b7e9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b7e0);
}

// XP2 pending 0x277b7f0
int32_t ICityGrowth::lGetFoodSurplus(lua_State * L) {
    /* XP2 assembly
    0x277b7f0: mov    rsi,QWORD PTR [rip+0x1393b81]        # 3b0f378 <GameCore::Cache::City::Growth::GetFoodSurplus() const+0x13f5458>
    0x277b7f7: xor    edx,edx
    0x277b7f9: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b7f0);
}

// XP2 pending 0x277b800
int32_t ICityGrowth::lGetHousingGrowthModifier(lua_State * L) {
    /* XP2 assembly
    0x277b800: mov    rsi,QWORD PTR [rip+0x138d891]        # 3b09098 <GameCore::Cache::City::Growth::GetHousingGrowthModifier() const+0x13ef158>
    0x277b807: xor    edx,edx
    0x277b809: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b800);
}

// XP2 pending 0x277b810
int32_t ICityGrowth::lGetHappinessGrowthModifier(lua_State * L) {
    /* XP2 assembly
    0x277b810: mov    rsi,QWORD PTR [rip+0x13938a1]        # 3b0f0b8 <GameCore::Cache::City::Growth::GetHappinessGrowthModifier() const+0x13f5158>
    0x277b817: xor    edx,edx
    0x277b819: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b810);
}

// XP2 pending 0x277b820
int32_t ICityGrowth::lGetOtherGrowthModifier(lua_State * L) {
    /* XP2 assembly
    0x277b820: mov    rsi,QWORD PTR [rip+0x1392ee9]        # 3b0e710 <GameCore::Cache::City::Growth::GetOtherGrowthModifier() const+0x13f4790>
    0x277b827: xor    edx,edx
    0x277b829: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b820);
}

// XP2 pending 0x277b830
int32_t ICityGrowth::lGetOccupationGrowthModifier(lua_State * L) {
    /* XP2 assembly
    0x277b830: mov    rsi,QWORD PTR [rip+0x13a34e1]        # 3b1ed18 <GameCore::Cache::City::Growth::GetOccupationGrowthModifier() const+0x1404d78>
    0x277b837: xor    edx,edx
    0x277b839: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b830);
}

// XP2 pending 0x277b840
int32_t ICityGrowth::lGetOverallGrowthModifier(lua_State * L) {
    /* XP2 assembly
    0x277b840: mov    rsi,QWORD PTR [rip+0x1395699]        # 3b10ee0 <GameCore::Cache::City::Growth::GetOverallGrowthModifier() const+0x13f6f00>
    0x277b847: xor    edx,edx
    0x277b849: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b840);
}

// XP2 pending 0x277b850
int32_t ICityGrowth::lGetHousing(lua_State * L) {
    /* XP2 assembly
    0x277b850: mov    rsi,QWORD PTR [rip+0x13a5d91]        # 3b215e8 <GameCore::Cache::City::Growth::GetHousing() const+0x14075e8>
    0x277b857: xor    edx,edx
    0x277b859: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b850);
}

// XP2 pending 0x277b860
int32_t ICityGrowth::lGetHousingFromWater(lua_State * L) {
    /* XP2 assembly
    0x277b860: mov    rsi,QWORD PTR [rip+0x1394b81]        # 3b103e8 <GameCore::Cache::City::Growth::GetHousingFromWater() const+0x13f63d8>
    0x277b867: xor    edx,edx
    0x277b869: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b860);
}

// XP2 pending 0x277b870
int32_t ICityGrowth::lGetHousingFromBuildings(lua_State * L) {
    /* XP2 assembly
    0x277b870: mov    rsi,QWORD PTR [rip+0x139b799]        # 3b17010 <GameCore::Cache::City::Growth::GetHousingFromBuildings() const+0x13fcff0>
    0x277b877: xor    edx,edx
    0x277b879: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b870);
}

// XP2 pending 0x277b880
int32_t ICityGrowth::lGetHousingFromImprovements(lua_State * L) {
    /* XP2 assembly
    0x277b880: mov    rsi,QWORD PTR [rip+0x139e331]        # 3b19bb8 <GameCore::Cache::City::Growth::GetHousingFromImprovements() const+0x13ffb88>
    0x277b887: xor    edx,edx
    0x277b889: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b880);
}

// XP2 pending 0x277b890
int32_t ICityGrowth::lGetHousingFromDistricts(lua_State * L) {
    /* XP2 assembly
    0x277b890: mov    rsi,QWORD PTR [rip+0x13a2321]        # 3b1dbb8 <GameCore::Cache::City::Growth::GetHousingFromDistricts() const+0x1403b78>
    0x277b897: xor    edx,edx
    0x277b899: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b890);
}

// XP2 pending 0x277b8a0
int32_t ICityGrowth::lGetHousingFromCivics(lua_State * L) {
    /* XP2 assembly
    0x277b8a0: mov    rsi,QWORD PTR [rip+0x139cbf1]        # 3b18498 <GameCore::Cache::City::Growth::GetHousingFromCivics() const+0x13fe448>
    0x277b8a7: xor    edx,edx
    0x277b8a9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b8a0);
}

// XP2 pending 0x277b8b0
int32_t ICityGrowth::lGetHousingFromGreatPeople(lua_State * L) {
    /* XP2 assembly
    0x277b8b0: mov    rsi,QWORD PTR [rip+0x139c7e1]        # 3b18098 <GameCore::Cache::City::Growth::GetHousingFromGreatPeople() const+0x13fe038>
    0x277b8b7: xor    edx,edx
    0x277b8b9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b8b0);
}

// XP2 pending 0x277b8c0
int32_t ICityGrowth::lGetHousingFromStartingEra(lua_State * L) {
    /* XP2 assembly
    0x277b8c0: mov    rsi,QWORD PTR [rip+0x139afd9]        # 3b168a0 <GameCore::Cache::City::Growth::GetHousingFromStartingEra() const+0x13fc830>
    0x277b8c7: xor    edx,edx
    0x277b8c9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b8c0);
}

// XP2 pending 0x277b8d0
int32_t ICityGrowth::lGetHousingFromGreatWorks(lua_State * L) {
    /* XP2 assembly
    0x277b8d0: mov    rsi,QWORD PTR [rip+0x138db81]        # 3b09458 <GameCore::Cache::City::Growth::GetHousingFromGreatWorks() const+0x13ef3d8>
    0x277b8d7: xor    edx,edx
    0x277b8d9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b8d0);
}

// XP2 pending 0x277b8e0
int32_t ICityGrowth::lGetFood(lua_State * L) {
    /* XP2 assembly
    0x277b8e0: mov    rsi,QWORD PTR [rip+0x139d0d1]        # 3b189b8 <GameCore::Cache::City::Growth::GetFood() const+0x13fe7e8>
    0x277b8e7: xor    edx,edx
    0x277b8e9: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b8e0);
}

// XP2 pending 0x277b8f0
int32_t ICityGrowth::lGetGrowthThreshold(lua_State * L) {
    /* XP2 assembly
    0x277b8f0: mov    rsi,QWORD PTR [rip+0x13911d1]        # 3b0cac8 <GameCore::Cache::City::Growth::GetGrowthThreshold() const+0x13f28d8>
    0x277b8f7: xor    edx,edx
    0x277b8f9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b8f0);
}

// XP2 pending 0x277b900
int32_t ICityGrowth::lGetAmenitiesNeeded(lua_State * L) {
    /* XP2 assembly
    0x277b900: mov    rsi,QWORD PTR [rip+0x138f7d1]        # 3b0b0d8 <GameCore::Cache::City::Growth::GetAmenitiesNeeded() const+0x13f1048>
    0x277b907: xor    edx,edx
    0x277b909: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b900);
}

// XP2 pending 0x277b910
int32_t ICityGrowth::lGetAmenities(lua_State * L) {
    /* XP2 assembly
    0x277b910: mov    rsi,QWORD PTR [rip+0x13a5e29]        # 3b21740 <GameCore::Cache::City::Growth::GetAmenities() const+0x14076a0>
    0x277b917: xor    edx,edx
    0x277b919: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b910);
}

// XP2 pending 0x277b920
int32_t ICityGrowth::lGetAmenitiesFromLuxuries(lua_State * L) {
    /* XP2 assembly
    0x277b920: mov    rsi,QWORD PTR [rip+0x1399231]        # 3b14b58 <GameCore::Cache::City::Growth::GetAmenitiesFromLuxuries() const+0x13faaa8>
    0x277b927: xor    edx,edx
    0x277b929: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b920);
}

// XP2 pending 0x277b930
int32_t ICityGrowth::lGetAmenitiesFromEntertainment(lua_State * L) {
    /* XP2 assembly
    0x277b930: mov    rsi,QWORD PTR [rip+0x13a3ce9]        # 3b1f620 <GameCore::Cache::City::Growth::GetAmenitiesFromEntertainment() const+0x1405560>
    0x277b937: xor    edx,edx
    0x277b939: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b930);
}

// XP2 pending 0x277b940
int32_t ICityGrowth::lGetAmenitiesFromCivics(lua_State * L) {
    /* XP2 assembly
    0x277b940: mov    rsi,QWORD PTR [rip+0x13a6431]        # 3b21d78 <GameCore::Cache::City::Growth::GetAmenitiesFromCivics() const+0x1407ca8>
    0x277b947: xor    edx,edx
    0x277b949: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b940);
}

// XP2 pending 0x277b950
int32_t ICityGrowth::lGetAmenitiesFromGreatPeople(lua_State * L) {
    /* XP2 assembly
    0x277b950: mov    rsi,QWORD PTR [rip+0x139c099]        # 3b179f0 <GameCore::Cache::City::Growth::GetAmenitiesFromGreatPeople() const+0x13fd910>
    0x277b957: xor    edx,edx
    0x277b959: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b950);
}

// XP2 pending 0x277b960
int32_t ICityGrowth::lGetAmenitiesFromCityStates(lua_State * L) {
    /* XP2 assembly
    0x277b960: mov    rsi,QWORD PTR [rip+0x13a6571]        # 3b21ed8 <GameCore::Cache::City::Growth::GetAmenitiesFromCityStates() const+0x1407de8>
    0x277b967: xor    edx,edx
    0x277b969: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b960);
}

// XP2 pending 0x277b970
int32_t ICityGrowth::lGetAmenitiesFromReligion(lua_State * L) {
    /* XP2 assembly
    0x277b970: mov    rsi,QWORD PTR [rip+0x13a4ed1]        # 3b20848 <GameCore::Cache::City::Growth::GetAmenitiesFromReligion() const+0x1406748>
    0x277b977: xor    edx,edx
    0x277b979: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b970);
}

// XP2 pending 0x277b980
int32_t ICityGrowth::lGetAmenitiesFromNationalParks(lua_State * L) {
    /* XP2 assembly
    0x277b980: mov    rsi,QWORD PTR [rip+0x1396da9]        # 3b12730 <GameCore::Cache::City::Growth::GetAmenitiesFromNationalParks() const+0x13f8620>
    0x277b987: xor    edx,edx
    0x277b989: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b980);
}

// XP2 pending 0x277b990
int32_t ICityGrowth::lGetAmenitiesFromStartingEra(lua_State * L) {
    /* XP2 assembly
    0x277b990: mov    rsi,QWORD PTR [rip+0x13904d9]        # 3b0be70 <GameCore::Cache::City::Growth::GetAmenitiesFromStartingEra() const+0x13f1d50>
    0x277b997: xor    edx,edx
    0x277b999: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b990);
}

// XP2 pending 0x277b9a0
int32_t ICityGrowth::lGetAmenitiesFromImprovements(lua_State * L) {
    /* XP2 assembly
    0x277b9a0: mov    rsi,QWORD PTR [rip+0x13a3b59]        # 3b1f500 <GameCore::Cache::City::Growth::GetAmenitiesFromImprovements() const+0x14053d0>
    0x277b9a7: xor    edx,edx
    0x277b9a9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b9a0);
}

// XP2 pending 0x277b9b0
int32_t ICityGrowth::lGetAmenitiesLostFromWarWeariness(lua_State * L) {
    /* XP2 assembly
    0x277b9b0: mov    rsi,QWORD PTR [rip+0x13a3911]        # 3b1f2c8 <GameCore::Cache::City::Growth::GetAmenitiesLostFromWarWeariness() const+0x1405188>
    0x277b9b7: xor    edx,edx
    0x277b9b9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b9b0);
}

// XP2 pending 0x277b9c0
int32_t ICityGrowth::lGetAmenitiesLostFromBankruptcy(lua_State * L) {
    /* XP2 assembly
    0x277b9c0: mov    rsi,QWORD PTR [rip+0x1398af9]        # 3b144c0 <GameCore::Cache::City::Growth::GetAmenitiesLostFromBankruptcy() const+0x13fa370>
    0x277b9c7: xor    edx,edx
    0x277b9c9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b9c0);
}

// XP2 pending 0x277b9d0
int32_t ICityGrowth::lGetAmenitiesFromDistricts(lua_State * L) {
    /* XP2 assembly
    0x277b9d0: mov    rsi,QWORD PTR [rip+0x138ae39]        # 3b06810 <GameCore::Cache::City::Growth::GetAmenitiesFromDistricts() const+0x13ec6a0>
    0x277b9d7: xor    edx,edx
    0x277b9d9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b9d0);
}

// XP2 pending 0x277b9e0
int32_t ICityGrowth::lGetAmenitiesFromNaturalWonders(lua_State * L) {
    /* XP2 assembly
    0x277b9e0: mov    rsi,QWORD PTR [rip+0x139ff99]        # 3b1b980 <GameCore::Cache::City::Growth::GetAmenitiesFromNaturalWonders() const+0x1401800>
    0x277b9e7: xor    edx,edx
    0x277b9e9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b9e0);
}

// XP2 pending 0x277b9f0
int32_t ICityGrowth::lGetAmenitiesFromTraits(lua_State * L) {
    /* XP2 assembly
    0x277b9f0: mov    rsi,QWORD PTR [rip+0x138aeb9]        # 3b068b0 <GameCore::Cache::City::Growth::GetAmenitiesFromTraits() const+0x13ec720>
    0x277b9f7: xor    edx,edx
    0x277b9f9: jmp    1e09f00 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<int>(lua_State*, int (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277b9f0);
}

// XP2 pending 0x277ba00
int32_t ICityGrowth::lGetHappiness(lua_State * L) {
    /* XP2 assembly
    0x277ba00: mov    rsi,QWORD PTR [rip+0x13958f1]        # 3b112f8 <GameCore::Cache::City::Growth::GetHappiness() const+0x13f7158>
    0x277ba07: xor    edx,edx
    0x277ba09: jmp    1f7ec70 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<GameCore::HappinessTypes>(lua_State*, GameCore::HappinessTypes (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277ba00);
}

// XP2 pending 0x277ba10
int32_t ICityGrowth::lGetHappinessNonFoodYieldModifier(lua_State * L) {
    /* XP2 assembly
    0x277ba10: mov    rsi,QWORD PTR [rip+0x138ecc1]        # 3b0a6d8 <GameCore::Cache::City::Growth::GetHappinessNonFoodYieldModifier() const+0x13f0528>
    0x277ba17: xor    edx,edx
    0x277ba19: jmp    1e0b020 <int GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth>::BasicLuaMethod<FixedPointT<8u> >(lua_State*, FixedPointT<8u> (GameCore::Cache::City::Growth::*)() const)@plt>
    */
    xp2::unimplemented(0x277ba10);
}

// Linux XP2 RVA 0x2773e70
const char* ICityGrowth::GetTypeName() { return "CacheCityGrowth"; }

// Linux XP2 RVA 0x277b0d0
void ICityGrowth::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
