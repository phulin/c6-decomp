#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include <string>
#include <type_traits>

namespace GameCore::Lua::Args {

// Linux XP2 template Args.toValue
template<class T>
inline T toValue(lua_State* L, int idx) { return static_cast<T>(lua_tointeger(L, idx)); }
template<>
inline bool toValue<bool>(lua_State* L, int idx) { return lua_toboolean(L, idx); }
template<>
inline const char* toValue<const char*>(lua_State* L, int idx) { return lua_tostring(L, idx); }
template<>
inline FixedPointT<8> toValue<FixedPointT<8>>(lua_State* L, int idx) { return FixedPointT<8>{static_cast<float>(lua_tonumber(L, idx))}; }

// What Lua holds for an argument, before it becomes the parameter's own type.
template<class T> struct Raw { typedef int type; };
template<> struct Raw<const char*> { typedef const char* type; };
template<> struct Raw<FixedPointT<8>> { typedef FixedPointT<8> type; };
template<class T>
inline typename Raw<T>::type read(lua_State* L, int idx) { return lua_tointeger(L, idx); }
template<>
inline int read<bool>(lua_State* L, int idx) { return hksi_lua_toboolean(L, idx); }
template<>
inline const char* read<const char*>(lua_State* L, int idx) { return lua_tostring(L, idx); }
template<>
inline FixedPointT<8> read<FixedPointT<8>>(lua_State* L, int idx) { return toValue<FixedPointT<8>>(L, idx); }
template<class T>
inline T convert(typename Raw<T>::type value) { return static_cast<T>(value); }
template<>
inline bool convert<bool>(int value) { return value != 0; }

// Linux XP2 template Args.pushValue
template<class T>
inline void pushValue(lua_State* L, T value) { lua_pushinteger(L, static_cast<int>(value)); }
template<>
inline void pushValue<bool>(lua_State* L, bool value) { lua_pushboolean(L, value); }
template<>
inline void pushValue<const char*>(lua_State* L, const char* value) { lua_pushstring(L, value); }
template<>
inline void pushValue<std::string>(lua_State* L, std::string value) { lua_pushstring(L, value.c_str()); }
template<>
inline void pushValue<FixedPointT<8>>(lua_State* L, FixedPointT<8> value) { lua_pushnumber(L, value.AsFloat()); }

} // namespace GameCore::Lua::Args

namespace GameCore::Lua {

template<class Derived, class InstanceType>
class MethodWrapper {
protected:
    static int32 BasicLuaMethod(lua_State * L, void (InstanceType::* func)() const);
    // XP2 declaration 0x2ca02d0
    // XP2 declaration 0x2cd8830
    // XP2 declaration 0x2cd96d0
    // XP2 declaration 0x2cde730
    static int32 BasicLuaMethod(lua_State * L, void (InstanceType::* func)());
    // XP2 declaration 0x276e4e0
    // XP2 declaration 0x276e650
    // XP2 declaration 0x276e6d0
    // XP2 declaration 0x276e750
    // XP2 declaration 0x276fab0
    // XP2 declaration 0x276fb30
    // XP2 declaration 0x276fbb0
    // XP2 declaration 0x276fca0
    // XP2 declaration 0x276fdc0
    // XP2 declaration 0x2776220
    // XP2 declaration 0x27762b0
    // XP2 declaration 0x2776440
    // XP2 declaration 0x27764d0
    // XP2 declaration 0x2776540
    // XP2 declaration 0x27765b0
    // XP2 declaration 0x2776a10
    // XP2 declaration 0x277aab0
    // XP2 declaration 0x277f740
    // XP2 declaration 0x277ffd0
    // XP2 declaration 0x2782160
    // XP2 declaration 0x2782250
    // XP2 declaration 0x278ad80
    // XP2 declaration 0x278af30
    // XP2 declaration 0x278c510
    // XP2 declaration 0x278ea90
    // XP2 declaration 0x278eb10
    // XP2 declaration 0x278fec0
    // XP2 declaration 0x2792af0
    // XP2 declaration 0x2796710
    // XP2 declaration 0x2796810
    // XP2 declaration 0x27a1210
    // XP2 declaration 0x27a12f0
    // XP2 declaration 0x27a1370
    // XP2 declaration 0x27a13f0
    // XP2 declaration 0x27a14c0
    // XP2 declaration 0x27a1570
    // XP2 declaration 0x27a16f0
    // XP2 declaration 0x27a1770
    // XP2 declaration 0x27a17e0
    // XP2 declaration 0x27a3100
    // XP2 declaration 0x27a3180
    // XP2 declaration 0x27a3240
    // XP2 declaration 0x27a4ac0
    // XP2 declaration 0x27a4cf0
    // XP2 declaration 0x27a56f0
    // XP2 declaration 0x27a5820
    // XP2 declaration 0x27a65b0
    // XP2 declaration 0x27a7a40
    // XP2 declaration 0x27a8000
    // XP2 declaration 0x27a8170
    // XP2 declaration 0x27a8c80
    // XP2 declaration 0x27a8d60
    // XP2 declaration 0x27a8dd0
    // XP2 declaration 0x27a9270
    // XP2 declaration 0x280f250
    // XP2 declaration 0x280f660
    // XP2 declaration 0x2813820
    // XP2 declaration 0x28142c0
    // XP2 declaration 0x2c9f810
    // XP2 declaration 0x2c9f880
    // XP2 declaration 0x2ca4240
    // XP2 declaration 0x2ca42c0
    // XP2 declaration 0x2ca4550
    // XP2 declaration 0x2ca5020
    // XP2 declaration 0x2cac1b0
    // XP2 declaration 0x2cac330
    // XP2 declaration 0x2cb5300
    // XP2 declaration 0x2cbd9f0
    // XP2 declaration 0x2cbf360
    // XP2 declaration 0x2cbf460
    // XP2 declaration 0x2cc9ec0
    // XP2 declaration 0x2cc9fa0
    // XP2 declaration 0x2cd7310
    // XP2 declaration 0x2cd80c0
    // XP2 declaration 0x2cd8130
    // XP2 declaration 0x2cd8280
    // XP2 declaration 0x2cd8300
    // XP2 declaration 0x2cd83f0
    // XP2 declaration 0x2cd8460
    // XP2 declaration 0x2cd87c0
    // XP2 declaration 0x2cd9210
    // XP2 declaration 0x2cd9410
    // XP2 declaration 0x2cd9560
    // XP2 declaration 0x2cda3a0
    // XP2 declaration 0x2cdaa80
    // XP2 declaration 0x2cdc220
    // XP2 declaration 0x2cdcb00
    // XP2 declaration 0x2cdd540
    // XP2 declaration 0x2cdd5b0
    // XP2 declaration 0x2cdd630
    // XP2 declaration 0x2cde5d0
    // XP2 declaration 0x2ce4530
    // XP2 declaration 0x2ceabb0
    template<class MethodT0, class MethodT1>
    static int32 BasicLuaMethod(lua_State * L, MethodT0 (InstanceType::* func)(MethodT1) const);
    // XP2 declaration 0x276fa10
    // XP2 declaration 0x276fc20
    // XP2 declaration 0x2776320
    // XP2 declaration 0x27763b0
    // XP2 declaration 0x2776620
    // XP2 declaration 0x27766b0
    // XP2 declaration 0x278c470
    // XP2 declaration 0x278f880
    // XP2 declaration 0x278f920
    // XP2 declaration 0x2796790
    // XP2 declaration 0x2796890
    // XP2 declaration 0x27a3350
    // XP2 declaration 0x2cbda70
    // XP2 declaration 0x2cbdaf0
    // XP2 declaration 0x2cbf3e0
    // XP2 declaration 0x2cbf4d0
    // XP2 declaration 0x2cc9cb0
    // XP2 declaration 0x2cca0d0
    // XP2 declaration 0x2cd9650
    template<class MethodT0, class MethodT1, class MethodT2>
    static int32 BasicLuaMethod(lua_State * L, MethodT0 (InstanceType::* func)(MethodT1, MethodT2) const);
    // XP2 declaration 0x276fd20
    // XP2 declaration 0x277a9a0
    // XP2 declaration 0x278f9a0
    // XP2 declaration 0x278fa40
    // XP2 declaration 0x27ab280
    // XP2 declaration 0x27acc00
    // XP2 declaration 0x2ca5170
    // XP2 declaration 0x2ca5210
    // XP2 declaration 0x2cbdb70
    // XP2 declaration 0x2cbdc10
    // XP2 declaration 0x2cdf670
    template<class MethodT0, class MethodT1, class MethodT2, class MethodT3>
    static int32 BasicLuaMethod(lua_State * L, MethodT0 (InstanceType::* func)(MethodT1, MethodT2, MethodT3) const);
    // XP2 declaration 0x2773970
    // XP2 declaration 0x27739e0
    // XP2 declaration 0x2773a50
    // XP2 declaration 0x2773ad0
    // XP2 declaration 0x2779890
    // XP2 declaration 0x2779950
    // XP2 declaration 0x27799b0
    // XP2 declaration 0x2779a10
    // XP2 declaration 0x2779a80
    // XP2 declaration 0x2779ad0
    // XP2 declaration 0x2779fc0
    // XP2 declaration 0x277a010
    // XP2 declaration 0x277aa60
    // XP2 declaration 0x277bb00
    // XP2 declaration 0x277bb50
    // XP2 declaration 0x277bbb0
    // XP2 declaration 0x277ebf0
    // XP2 declaration 0x277ed00
    // XP2 declaration 0x277f620
    // XP2 declaration 0x277f680
    // XP2 declaration 0x277f6e0
    // XP2 declaration 0x277f7e0
    // XP2 declaration 0x2781fa0
    // XP2 declaration 0x2782010
    // XP2 declaration 0x2782060
    // XP2 declaration 0x27820b0
    // XP2 declaration 0x2782100
    // XP2 declaration 0x27821f0
    // XP2 declaration 0x2786a60
    // XP2 declaration 0x278ace0
    // XP2 declaration 0x278ad40
    // XP2 declaration 0x278ae50
    // XP2 declaration 0x278aea0
    // XP2 declaration 0x278aee0
    // XP2 declaration 0x278e9e0
    // XP2 declaration 0x278ea40
    // XP2 declaration 0x2792b80
    // XP2 declaration 0x2796910
    // XP2 declaration 0x27974a0
    // XP2 declaration 0x2797500
    // XP2 declaration 0x2797560
    // XP2 declaration 0x27975c0
    // XP2 declaration 0x2797650
    // XP2 declaration 0x27996c0
    // XP2 declaration 0x27a10c0
    // XP2 declaration 0x27a1120
    // XP2 declaration 0x27a11c0
    // XP2 declaration 0x27a1290
    // XP2 declaration 0x27a1630
    // XP2 declaration 0x27a1850
    // XP2 declaration 0x27a30b0
    // XP2 declaration 0x27a31f0
    // XP2 declaration 0x27a4890
    // XP2 declaration 0x27a48f0
    // XP2 declaration 0x27a4970
    // XP2 declaration 0x27a4a40
    // XP2 declaration 0x27a55c0
    // XP2 declaration 0x27a5770
    // XP2 declaration 0x27a57d0
    // XP2 declaration 0x27a58f0
    // XP2 declaration 0x27a6520
    // XP2 declaration 0x27a6bd0
    // XP2 declaration 0x27a6c30
    // XP2 declaration 0x27a6cb0
    // XP2 declaration 0x27a6d00
    // XP2 declaration 0x27a6d50
    // XP2 declaration 0x27a6da0
    // XP2 declaration 0x27a7ed0
    // XP2 declaration 0x27a8090
    // XP2 declaration 0x27a80f0
    // XP2 declaration 0x27a8b80
    // XP2 declaration 0x27a8c00
    // XP2 declaration 0x27a8d00
    // XP2 declaration 0x27a9140
    // XP2 declaration 0x27a97b0
    // XP2 declaration 0x27a9810
    // XP2 declaration 0x27a9890
    // XP2 declaration 0x27aef40
    // XP2 declaration 0x27aefb0
    // XP2 declaration 0x27af000
    // XP2 declaration 0x27af050
    // XP2 declaration 0x27af0d0
    // XP2 declaration 0x27af270
    // XP2 declaration 0x27af3c0
    // XP2 declaration 0x27af430
    // XP2 declaration 0x27af480
    // XP2 declaration 0x27af4e0
    // XP2 declaration 0x27af550
    // XP2 declaration 0x27af5f0
    // XP2 declaration 0x27b0350
    // XP2 declaration 0x27b03b0
    // XP2 declaration 0x27b0410
    // XP2 declaration 0x27b0470
    // XP2 declaration 0x27b10b0
    // XP2 declaration 0x27b1100
    // XP2 declaration 0x27b1160
    // XP2 declaration 0x27b11c0
    // XP2 declaration 0x27b4850
    // XP2 declaration 0x27b48a0
    // XP2 declaration 0x2c9f8f0
    // XP2 declaration 0x2c9ff70
    // XP2 declaration 0x2ca2f60
    // XP2 declaration 0x2ca5600
    // XP2 declaration 0x2ca5730
    // XP2 declaration 0x2ca5790
    // XP2 declaration 0x2ca6450
    // XP2 declaration 0x2ca64a0
    // XP2 declaration 0x2ca9b70
    // XP2 declaration 0x2caad90
    // XP2 declaration 0x2caade0
    // XP2 declaration 0x2caaea0
    // XP2 declaration 0x2caaf00
    // XP2 declaration 0x2cac020
    // XP2 declaration 0x2cac070
    // XP2 declaration 0x2cac0c0
    // XP2 declaration 0x2cac110
    // XP2 declaration 0x2cac160
    // XP2 declaration 0x2cb2640
    // XP2 declaration 0x2cb26c0
    // XP2 declaration 0x2cb5220
    // XP2 declaration 0x2cb52c0
    // XP2 declaration 0x2cb5360
    // XP2 declaration 0x2cb5480
    // XP2 declaration 0x2cb54c0
    // XP2 declaration 0x2cbd210
    // XP2 declaration 0x2cc9c60
    // XP2 declaration 0x2cc9d60
    // XP2 declaration 0x2cc9db0
    // XP2 declaration 0x2cc9f40
    // XP2 declaration 0x2cca010
    // XP2 declaration 0x2cca070
    // XP2 declaration 0x2cd0370
    // XP2 declaration 0x2cd03c0
    // XP2 declaration 0x2cd0430
    // XP2 declaration 0x2cd04a0
    // XP2 declaration 0x2cd0510
    // XP2 declaration 0x2cd0570
    // XP2 declaration 0x2cd05e0
    // XP2 declaration 0x2cd72b0
    // XP2 declaration 0x2cd7390
    // XP2 declaration 0x2cd73e0
    // XP2 declaration 0x2cd7440
    // XP2 declaration 0x2cd74a0
    // XP2 declaration 0x2cd7500
    // XP2 declaration 0x2cd7560
    // XP2 declaration 0x2cd7f20
    // XP2 declaration 0x2cd8600
    // XP2 declaration 0x2cd8650
    // XP2 declaration 0x2cd8710
    // XP2 declaration 0x2cd9290
    // XP2 declaration 0x2cd9d40
    // XP2 declaration 0x2cd9f20
    // XP2 declaration 0x2cda8c0
    // XP2 declaration 0x2cda910
    // XP2 declaration 0x2cda970
    // XP2 declaration 0x2cdaa30
    // XP2 declaration 0x2cdbbb0
    // XP2 declaration 0x2cdc0a0
    // XP2 declaration 0x2cdc180
    // XP2 declaration 0x2cdc1d0
    // XP2 declaration 0x2cdc290
    // XP2 declaration 0x2cdcb80
    // XP2 declaration 0x2cdd410
    // XP2 declaration 0x2cdd4f0
    // XP2 declaration 0x2cdda20
    // XP2 declaration 0x2cddf20
    // XP2 declaration 0x2cde000
    // XP2 declaration 0x2ce3980
    // XP2 declaration 0x2ce4400
    // XP2 declaration 0x2ce4610
    // XP2 declaration 0x2ce48c0
    // XP2 declaration 0x2ce4910
    // XP2 declaration 0x2ce4960
    // XP2 declaration 0x2ce61e0
    // XP2 declaration 0x2ce62b0
    // XP2 declaration 0x2ce6300
    // XP2 declaration 0x2ce6410
    // XP2 declaration 0x2ce64d0
    // XP2 declaration 0x2ce66c0
    // XP2 declaration 0x2ce6800
    // XP2 declaration 0x2ceb0c0
    // XP2 declaration 0x2ceb9a0
    // XP2 declaration 0x2d42110
    // XP2 declaration 0x2d421c0
    template<class MethodT0>
    static int32 BasicLuaMethod(lua_State * L, MethodT0 (InstanceType::* func)() const);
    // XP2 declaration 0x277ab20
    // XP2 declaration 0x2c9fc70
    template<class MethodT0, class MethodT1, class MethodT2, class MethodT3, class MethodT4>
    static int32 BasicLuaMethod(lua_State * L, MethodT0 (InstanceType::* func)(MethodT1, MethodT2, MethodT3, MethodT4) const);
    // XP2 declaration 0x278adf0
    // XP2 declaration 0x278ffe0
    // XP2 declaration 0x27a3420
    // XP2 declaration 0x2ca9a30
    // XP2 declaration 0x2cb5420
    // XP2 declaration 0x2cd7f80
    // XP2 declaration 0x2cd8380
    // XP2 declaration 0x2cd86a0
    // XP2 declaration 0x2cda430
    // XP2 declaration 0x2cdd470
    // XP2 declaration 0x2cdd870
    // XP2 declaration 0x2cde6c0
    // XP2 declaration 0x2ce3890
    template<class MethodT0, class MethodT1>
    static int32 BasicLuaMethod(lua_State * L, MethodT0 (InstanceType::* func)(MethodT1));
    // XP2 declaration 0x278ff50
    // XP2 declaration 0x27a32c0
    // XP2 declaration 0x27a34a0
    // XP2 declaration 0x2ca00e0
    // XP2 declaration 0x2ca0910
    // XP2 declaration 0x2ca0aa0
    // XP2 declaration 0x2cd8030
    // XP2 declaration 0x2cdd7e0
    template<class MethodT0, class MethodT1, class MethodT2>
    static int32 BasicLuaMethod(lua_State * L, MethodT0 (InstanceType::* func)(MethodT1, MethodT2));
    // XP2 declaration 0x27a1690
    // XP2 declaration 0x27a49d0
    // XP2 declaration 0x27a5890
    // XP2 declaration 0x2c9f940
    // XP2 declaration 0x2c9fea0
    // XP2 declaration 0x2c9ffc0
    // XP2 declaration 0x2ca0200
    // XP2 declaration 0x2ca0380
    // XP2 declaration 0x2ca2fb0
    // XP2 declaration 0x2ca3020
    // XP2 declaration 0x2ca4330
    // XP2 declaration 0x2ca9ab0
    // XP2 declaration 0x2ca9b10
    // XP2 declaration 0x2caae30
    // XP2 declaration 0x2caaf50
    // XP2 declaration 0x2caafb0
    // XP2 declaration 0x2cb5260
    // XP2 declaration 0x2cb53b0
    // XP2 declaration 0x2cb79c0
    // XP2 declaration 0x2cd8220
    // XP2 declaration 0x2cd8540
    // XP2 declaration 0x2cd85a0
    // XP2 declaration 0x2cd8760
    // XP2 declaration 0x2cd9500
    // XP2 declaration 0x2cda060
    // XP2 declaration 0x2cda9c0
    // XP2 declaration 0x2cdc100
    // XP2 declaration 0x2cdcbd0
    // XP2 declaration 0x2cdd780
    // XP2 declaration 0x2cddf80
    // XP2 declaration 0x2ce3920
    // XP2 declaration 0x2ce4450
    // XP2 declaration 0x2ce44c0
    // XP2 declaration 0x2ce45b0
    // XP2 declaration 0x2ce6230
    // XP2 declaration 0x2ce6370
    // XP2 declaration 0x2ce6470
    // XP2 declaration 0x2ce6530
    // XP2 declaration 0x2cebbf0
    // XP2 declaration 0x2d42150
    template<class MethodT0>
    static int32 BasicLuaMethod(lua_State * L, void (InstanceType::* func)(MethodT0));
    // XP2 declaration 0x27a33d0
    template<class MethodT0>
    static int32 BasicLuaMethod(lua_State * L, MethodT0 (InstanceType::* func)());
    // XP2 declaration 0x27ac8b0
    // XP2 declaration 0x27ac980
    // XP2 declaration 0x27acb30
    // XP2 declaration 0x2ca50a0
    template<class MethodT0, class MethodT1, class MethodT2, class MethodT3, class MethodT4, class MethodT5>
    static int32 BasicLuaMethod(lua_State * L, MethodT0 (InstanceType::* func)(MethodT1, MethodT2, MethodT3, MethodT4, MethodT5) const);
    // XP2 declaration 0x27aca50
    template<class MethodT0, class MethodT1, class MethodT2, class MethodT3, class MethodT4, class MethodT5, class MethodT6>
    static int32 BasicLuaMethod(lua_State * L, MethodT0 (InstanceType::* func)(MethodT1, MethodT2, MethodT3, MethodT4, MethodT5, MethodT6) const);
    // XP2 declaration 0x2c9f790
    // XP2 declaration 0x2c9fe30
    // XP2 declaration 0x2ca0260
    // XP2 declaration 0x2ca46b0
    // XP2 declaration 0x2cac230
    // XP2 declaration 0x2cbf550
    // XP2 declaration 0x2cbf650
    // XP2 declaration 0x2cc98c0
    // XP2 declaration 0x2cd81a0
    // XP2 declaration 0x2cd84d0
    // XP2 declaration 0x2cd93a0
    // XP2 declaration 0x2cd9480
    // XP2 declaration 0x2cd95d0
    // XP2 declaration 0x2cdd6a0
    // XP2 declaration 0x2cdd710
    // XP2 declaration 0x2cde650
    template<class MethodT0, class MethodT1>
    static int32 BasicLuaMethod(lua_State * L, void (InstanceType::* func)(MethodT0, MethodT1));
    // XP2 declaration 0x2ca0020
    // XP2 declaration 0x2ca0c00
    template<class MethodT0, class MethodT1, class MethodT2, class MethodT3, class MethodT4>
    static int32 BasicLuaMethod(lua_State * L, MethodT0 (InstanceType::* func)(MethodT1, MethodT2, MethodT3, MethodT4));
    // XP2 declaration 0x2ca0160
    // XP2 declaration 0x2cac2a0
    // XP2 declaration 0x2cbf5c0
    // XP2 declaration 0x2cd9710
    template<class MethodT0, class MethodT1, class MethodT2>
    static int32 BasicLuaMethod(lua_State * L, void (InstanceType::* func)(MethodT0, MethodT1, MethodT2));
    // XP2 declaration 0x2ca0b30
    template<class MethodT0, class MethodT1, class MethodT2, class MethodT3, class MethodT4, class MethodT5>
    static int32 BasicLuaMethod(lua_State * L, MethodT0 (InstanceType::* func)(MethodT1, MethodT2, MethodT3, MethodT4, MethodT5));
    // XP2 declaration 0x2ca4390
    template<class MethodT0, class MethodT1, class MethodT2, class MethodT3>
    static int32 BasicLuaMethod(lua_State * L, void (InstanceType::* func)(MethodT0, MethodT1, MethodT2, MethodT3));
    // XP2 declaration 0x2cd92e0
    template<class MethodT0, class MethodT1, class MethodT2, class MethodT3, class MethodT4>
    static int32 BasicLuaMethod(lua_State * L, void (InstanceType::* func)(MethodT0, MethodT1, MethodT2, MethodT3, MethodT4));
};

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 template MethodWrapper.BasicLuaMethodConst
template<class Derived, class InstanceType>
template<class R>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)() const) {
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)());
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1) const) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(Args::convert<A1>(Args::read<A1>(L, first))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2) const) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3) const) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4) const) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4, class A5>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4, A5) const) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3)),
        Args::convert<A5>(Args::read<A5>(L, first + 4))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4, class A5, class A6>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4, A5, A6) const) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3)),
        Args::convert<A5>(Args::read<A5>(L, first + 4)), Args::convert<A6>(Args::read<A6>(L, first + 5))));
    return 1;
}

// Linux XP2 template MethodWrapper.BasicLuaMethod
template<class Derived, class InstanceType>
template<class R>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)()) {
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)());
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(Args::convert<A1>(Args::read<A1>(L, first))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3))));
    return 1;
}

template<class Derived, class InstanceType>
template<class R, class A1, class A2, class A3, class A4, class A5>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, R (InstanceType::*func)(A1, A2, A3, A4, A5)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    Args::pushValue<R>(L, (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3)),
        Args::convert<A5>(Args::read<A5>(L, first + 4))));
    return 1;
}

template<class Derived, class InstanceType>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)() const) {
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)();
    return 0;
}

template<class Derived, class InstanceType>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)()) {
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)();
    return 0;
}

template<class Derived, class InstanceType>
template<class A1>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)(Args::convert<A1>(Args::read<A1>(L, first)));
    return 0;
}

template<class Derived, class InstanceType>
template<class A1, class A2>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1, A2)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)(Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)));
    return 0;
}

template<class Derived, class InstanceType>
template<class A1, class A2, class A3>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1, A2, A3)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)));
    return 0;
}

template<class Derived, class InstanceType>
template<class A1, class A2, class A3, class A4>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1, A2, A3, A4)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3)));
    return 0;
}

template<class Derived, class InstanceType>
template<class A1, class A2, class A3, class A4, class A5>
int32 MethodWrapper<Derived, InstanceType>::BasicLuaMethod(
    lua_State* L, void (InstanceType::*func)(A1, A2, A3, A4, A5)) {
    const int first = Derived::GetStartingArgIndex();
    auto* object = Derived::GetInstance(L, 1);
    (object->*func)(
        Args::convert<A1>(Args::read<A1>(L, first)), Args::convert<A2>(Args::read<A2>(L, first + 1)),
        Args::convert<A3>(Args::read<A3>(L, first + 2)), Args::convert<A4>(Args::read<A4>(L, first + 3)),
        Args::convert<A5>(Args::read<A5>(L, first + 4)));
    return 0;
}

} // namespace GameCore::Lua
