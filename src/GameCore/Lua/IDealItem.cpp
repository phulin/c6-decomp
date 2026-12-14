#include "GameCore/Lua/IDealItem.hpp"

#include "GameCore/Lua/IDeal.hpp"
#include "c6/deals/deals.hpp"
#include "GameCore/Lua/Utility/functions.hpp"

#include <cmath>

namespace GameCore::Lua {

namespace {
c6::deals::Parameter dealParameter(lua_State* L, int index) {
    const double number = lua_tonumber(L, index);
    if (!lua_isnumber(L, index) || number < INT32_MIN || number > INT32_MAX || number != std::trunc(number))
        luaL_error(L, "Only integer deal parameters are supported.");
    return {static_cast<unsigned>(static_cast<int>(number))};
}
} // namespace

// Linux XP2 RVA 0x2ca9bd0
void IDealItem::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetType", lGetType);
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "GetParentID", lGetParentID);
    GameCore::Lua::detail::setMethod(L, t, "IsChild", lIsChild);
    GameCore::Lua::detail::setMethod(L, t, "GetSubType", lGetSubType);
    GameCore::Lua::detail::setMethod(L, t, "SetSubType", lSetSubType);
    GameCore::Lua::detail::setMethod(L, t, "GetSubTypeID", lGetSubTypeID);
    GameCore::Lua::detail::setMethod(L, t, "GetSubTypeNameID", lGetSubTypeNameID);
    GameCore::Lua::detail::setMethod(L, t, "GetValueType", lGetValueType);
    GameCore::Lua::detail::setMethod(L, t, "SetValueType", lSetValueType);
    GameCore::Lua::detail::setMethod(L, t, "GetValueTypeID", lGetValueTypeID);
    GameCore::Lua::detail::setMethod(L, t, "GetValueTypeNameID", lGetValueTypeNameID);
    GameCore::Lua::detail::setMethod(L, t, "GetValueCategory", lGetValueCategory);
    GameCore::Lua::detail::setMethod(L, t, "GetEnactedTurn", lGetEnactedTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetEndTurn", lGetEndTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetDuration", lGetDuration);
    GameCore::Lua::detail::setMethod(L, t, "SetDuration", lSetDuration);
    GameCore::Lua::detail::setMethod(L, t, "GetAmount", lGetAmount);
    GameCore::Lua::detail::setMethod(L, t, "SetAmount", lSetAmount);
    GameCore::Lua::detail::setMethod(L, t, "GetMaxAmount", lGetMaxAmount);
    GameCore::Lua::detail::setMethod(L, t, "GetMinAmount", lGetMinAmount);
    GameCore::Lua::detail::setMethod(L, t, "IsExpired", lIsExpired);
    GameCore::Lua::detail::setMethod(L, t, "IsLocked", lIsLocked);
    GameCore::Lua::detail::setMethod(L, t, "IsUnacceptable", lIsUnacceptable);
    GameCore::Lua::detail::setMethod(L, t, "SetLocked", lSetLocked);
    GameCore::Lua::detail::setMethod(L, t, "IsValid", lIsValid);
    GameCore::Lua::detail::setMethod(L, t, "HasPossibleValues", lHasPossibleValues);
    GameCore::Lua::detail::setMethod(L, t, "HasPossibleAmounts", lHasPossibleAmounts);
    GameCore::Lua::detail::setMethod(L, t, "HasPossibleDurations", lHasPossibleDurations);
    GameCore::Lua::detail::setMethod(L, t, "GetFromPlayerID", lGetFromPlayerID);
    GameCore::Lua::detail::setMethod(L, t, "SetFromPlayerID", lSetFromPlayerID);
    GameCore::Lua::detail::setMethod(L, t, "GetToPlayerID", lGetToPlayerID);
    GameCore::Lua::detail::setMethod(L, t, "SetToPlayerID", lSetToPlayerID);
    GameCore::Lua::detail::setMethod(L, t, "SetPlayerIDs", lSetPlayerIDs);
    GameCore::Lua::detail::setMethod(L, t, "GetPlayerIDs", lGetPlayerIDs);
    GameCore::Lua::detail::setMethod(L, t, "GetParameterValue", lGetParameterValue);
    GameCore::Lua::detail::setMethod(L, t, "SetParameterValue", lSetParameterValue);
}

// XP2 pending 0x2caa240
int32_t IDealItem::lGetSubTypeID(lua_State * L) {
    /* XP2 assembly
    0x2caa240: push   r15
    0x2caa242: push   r14
    0x2caa244: push   r13
    0x2caa246: push   r12
    0x2caa248: push   rbx
    0x2caa249: sub    rsp,0x120
    0x2caa250: mov    r14,rdi
    0x2caa253: mov    esi,0x1
    0x2caa258: mov    edx,0x1
    0x2caa25d: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caa262: mov    r12,rax
    0x2caa265: lea    r15,[rsp+0x10]
    0x2caa26a: mov    rdi,r15
    0x2caa26d: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2caa272: mov    rax,QWORD PTR [r12]
    0x2caa276: mov    r13,QWORD PTR [rax+0x28]
    0x2caa27a: lea    rdi,[rsp+0x8]
    0x2caa27f: mov    rsi,r15
    0x2caa282: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2caa287: lea    rdi,[rsp+0x8]
    0x2caa28c: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2caa291: mov    rbx,rax
    0x2caa294: lea    rdi,[rsp+0x10]
    0x2caa299: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2caa29e: mov    rdi,r12
    0x2caa2a1: mov    rsi,rbx
    0x2caa2a4: mov    rdx,rax
    0x2caa2a7: call   r13
    0x2caa2aa: lea    rdi,[rsp+0x8]
    0x2caa2af: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2caa2b4: lea    rdi,[rsp+0x10]
    0x2caa2b9: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x2caa2be: test   rax,rax
    0x2caa2c1: je     2caa2df
    0x2caa2c3: lea    rdi,[rsp+0x10]
    0x2caa2c8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2caa2cd: mov    ebx,0x1
    0x2caa2d2: mov    rdi,r14
    0x2caa2d5: mov    rsi,rax
    0x2caa2d8: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2caa2dd: jmp    2caa2e1
    0x2caa2df: xor    ebx,ebx
    0x2caa2e1: lea    rdi,[rsp+0x10]
    0x2caa2e6: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2caa2eb: mov    eax,ebx
    0x2caa2ed: add    rsp,0x120
    0x2caa2f4: pop    rbx
    0x2caa2f5: pop    r12
    0x2caa2f7: pop    r13
    0x2caa2f9: pop    r14
    0x2caa2fb: pop    r15
    0x2caa2fd: ret
    0x2caa2fe: mov    rbx,rax
    0x2caa301: lea    rdi,[rsp+0x8]
    0x2caa306: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2caa30b: jmp    2caa310
    0x2caa30d: mov    rbx,rax
    0x2caa310: lea    rdi,[rsp+0x10]
    0x2caa315: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2caa31a: mov    rdi,rbx
    0x2caa31d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2caa240);
}

// XP2 pending 0x2caa330
int32_t IDealItem::lGetSubTypeNameID(lua_State * L) {
    /* XP2 assembly
    0x2caa330: push   r15
    0x2caa332: push   r14
    0x2caa334: push   r13
    0x2caa336: push   r12
    0x2caa338: push   rbx
    0x2caa339: sub    rsp,0x120
    0x2caa340: mov    r14,rdi
    0x2caa343: mov    esi,0x1
    0x2caa348: mov    edx,0x1
    0x2caa34d: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caa352: mov    r12,rax
    0x2caa355: lea    r15,[rsp+0x10]
    0x2caa35a: mov    rdi,r15
    0x2caa35d: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2caa362: mov    rax,QWORD PTR [r12]
    0x2caa366: mov    r13,QWORD PTR [rax+0x30]
    0x2caa36a: lea    rdi,[rsp+0x8]
    0x2caa36f: mov    rsi,r15
    0x2caa372: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2caa377: lea    rdi,[rsp+0x8]
    0x2caa37c: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2caa381: mov    rbx,rax
    0x2caa384: lea    rdi,[rsp+0x10]
    0x2caa389: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2caa38e: mov    rdi,r12
    0x2caa391: mov    rsi,rbx
    0x2caa394: mov    rdx,rax
    0x2caa397: call   r13
    0x2caa39a: lea    rdi,[rsp+0x8]
    0x2caa39f: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2caa3a4: lea    rdi,[rsp+0x10]
    0x2caa3a9: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x2caa3ae: test   rax,rax
    0x2caa3b1: je     2caa3cf
    0x2caa3b3: lea    rdi,[rsp+0x10]
    0x2caa3b8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2caa3bd: mov    ebx,0x1
    0x2caa3c2: mov    rdi,r14
    0x2caa3c5: mov    rsi,rax
    0x2caa3c8: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2caa3cd: jmp    2caa3d1
    0x2caa3cf: xor    ebx,ebx
    0x2caa3d1: lea    rdi,[rsp+0x10]
    0x2caa3d6: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2caa3db: mov    eax,ebx
    0x2caa3dd: add    rsp,0x120
    0x2caa3e4: pop    rbx
    0x2caa3e5: pop    r12
    0x2caa3e7: pop    r13
    0x2caa3e9: pop    r14
    0x2caa3eb: pop    r15
    0x2caa3ed: ret
    0x2caa3ee: mov    rbx,rax
    0x2caa3f1: lea    rdi,[rsp+0x8]
    0x2caa3f6: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2caa3fb: jmp    2caa400
    0x2caa3fd: mov    rbx,rax
    0x2caa400: lea    rdi,[rsp+0x10]
    0x2caa405: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2caa40a: mov    rdi,rbx
    0x2caa40d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2caa330);
}

// Linux XP2 RVA 0x2caa420
int32_t IDealItem::lGetValueType(lua_State* L) {
    const auto value = GetInstance(L, 1)->GetValueType();
    lua_pushinteger(L, static_cast<int>(value.bits));
    return 1;
}

// Linux XP2 RVA 0x2caa480
int32_t IDealItem::lSetValueType(lua_State* L) {
    /* XP2 assembly
    0x2caa480: push   r15
    0x2caa482: push   r14
    0x2caa484: push   r12
    0x2caa486: push   rbx
    0x2caa487: sub    rsp,0x18
    0x2caa48b: mov    r14,rdi
    0x2caa48e: mov    esi,0x1
    0x2caa493: mov    edx,0x1
    0x2caa498: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caa49d: mov    rbx,rax
    0x2caa4a0: mov    rdi,rsp
    0x2caa4a3: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2caa4a8: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2caa4ad: mov    r15,rax
    0x2caa4b0: mov    rax,QWORD PTR [r15]
    0x2caa4b3: mov    r12,QWORD PTR [rax+0xb8]
    0x2caa4ba: mov    rax,QWORD PTR [rbx]
    0x2caa4bd: mov    rdi,rbx
    0x2caa4c0: call   QWORD PTR [rax+0x108]
    0x2caa4c6: mov    rcx,QWORD PTR [rax]
    0x2caa4c9: mov    rdi,rax
    0x2caa4cc: call   QWORD PTR [rcx+0x20]
    0x2caa4cf: mov    rdx,rsp
    0x2caa4d2: mov    r8d,0x2
    0x2caa4d8: mov    rdi,r15
    0x2caa4db: mov    rsi,r14
    0x2caa4de: mov    rcx,rax
    0x2caa4e1: call   r12
    0x2caa4e4: mov    rax,QWORD PTR [rbx]
    0x2caa4e7: mov    rsi,rsp
    0x2caa4ea: mov    rdi,rbx
    0x2caa4ed: call   QWORD PTR [rax+0x60]
    0x2caa4f0: mov    rax,QWORD PTR [rbx]
    0x2caa4f3: mov    rdi,rbx
    0x2caa4f6: call   QWORD PTR [rax+0x108]
    0x2caa4fc: mov    rcx,QWORD PTR [rax]
    0x2caa4ff: mov    rdi,rax
    0x2caa502: call   QWORD PTR [rcx+0x20]
    0x2caa505: mov    rsi,rsp
    0x2caa508: mov    rdi,rax
    0x2caa50b: call   1f165c0 <Data::TypedVariantManager::DestroyVariant(Data::TypedVariant&)@plt>
    0x2caa510: mov    rdi,rsp
    0x2caa513: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2caa518: mov    eax,0x1
    0x2caa51d: add    rsp,0x18
    0x2caa521: pop    rbx
    0x2caa522: pop    r12
    0x2caa524: pop    r14
    0x2caa526: pop    r15
    0x2caa528: ret
    0x2caa529: mov    rbx,rax
    0x2caa52c: mov    rdi,rsp
    0x2caa52f: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2caa534: mov    rdi,rbx
    0x2caa537: call   1f76d40 <_Unwind_Resume@plt>
    */
    auto* item = GetInstance(L, 1);
    item->SetValueType(dealParameter(L, 2));
    return 1; // XP2 returns the existing stack top.
}

// XP2 pending 0x2caa540
int32_t IDealItem::lGetValueTypeID(lua_State * L) {
    /* XP2 assembly
    0x2caa540: push   r15
    0x2caa542: push   r14
    0x2caa544: push   r13
    0x2caa546: push   r12
    0x2caa548: push   rbx
    0x2caa549: sub    rsp,0x120
    0x2caa550: mov    r14,rdi
    0x2caa553: mov    esi,0x1
    0x2caa558: mov    edx,0x1
    0x2caa55d: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caa562: mov    r12,rax
    0x2caa565: lea    r15,[rsp+0x10]
    0x2caa56a: mov    rdi,r15
    0x2caa56d: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2caa572: mov    rax,QWORD PTR [r12]
    0x2caa576: mov    r13,QWORD PTR [rax+0x68]
    0x2caa57a: lea    rdi,[rsp+0x8]
    0x2caa57f: mov    rsi,r15
    0x2caa582: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2caa587: lea    rdi,[rsp+0x8]
    0x2caa58c: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2caa591: mov    rbx,rax
    0x2caa594: lea    rdi,[rsp+0x10]
    0x2caa599: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2caa59e: mov    rdi,r12
    0x2caa5a1: mov    rsi,rbx
    0x2caa5a4: mov    rdx,rax
    0x2caa5a7: call   r13
    0x2caa5aa: lea    rdi,[rsp+0x8]
    0x2caa5af: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2caa5b4: lea    rdi,[rsp+0x10]
    0x2caa5b9: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x2caa5be: test   rax,rax
    0x2caa5c1: je     2caa5df
    0x2caa5c3: lea    rdi,[rsp+0x10]
    0x2caa5c8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2caa5cd: mov    ebx,0x1
    0x2caa5d2: mov    rdi,r14
    0x2caa5d5: mov    rsi,rax
    0x2caa5d8: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2caa5dd: jmp    2caa5e1
    0x2caa5df: xor    ebx,ebx
    0x2caa5e1: lea    rdi,[rsp+0x10]
    0x2caa5e6: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2caa5eb: mov    eax,ebx
    0x2caa5ed: add    rsp,0x120
    0x2caa5f4: pop    rbx
    0x2caa5f5: pop    r12
    0x2caa5f7: pop    r13
    0x2caa5f9: pop    r14
    0x2caa5fb: pop    r15
    0x2caa5fd: ret
    0x2caa5fe: mov    rbx,rax
    0x2caa601: lea    rdi,[rsp+0x8]
    0x2caa606: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2caa60b: jmp    2caa610
    0x2caa60d: mov    rbx,rax
    0x2caa610: lea    rdi,[rsp+0x10]
    0x2caa615: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2caa61a: mov    rdi,rbx
    0x2caa61d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2caa540);
}

// XP2 pending 0x2caa630
int32_t IDealItem::lGetValueTypeNameID(lua_State * L) {
    /* XP2 assembly
    0x2caa630: push   r15
    0x2caa632: push   r14
    0x2caa634: push   r13
    0x2caa636: push   r12
    0x2caa638: push   rbx
    0x2caa639: sub    rsp,0x120
    0x2caa640: mov    r14,rdi
    0x2caa643: mov    esi,0x1
    0x2caa648: mov    edx,0x1
    0x2caa64d: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caa652: mov    r12,rax
    0x2caa655: lea    r15,[rsp+0x10]
    0x2caa65a: mov    rdi,r15
    0x2caa65d: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2caa662: mov    rax,QWORD PTR [r12]
    0x2caa666: mov    r13,QWORD PTR [rax+0x70]
    0x2caa66a: lea    rdi,[rsp+0x8]
    0x2caa66f: mov    rsi,r15
    0x2caa672: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2caa677: lea    rdi,[rsp+0x8]
    0x2caa67c: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2caa681: mov    rbx,rax
    0x2caa684: lea    rdi,[rsp+0x10]
    0x2caa689: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x2caa68e: mov    rdi,r12
    0x2caa691: mov    rsi,rbx
    0x2caa694: mov    rdx,rax
    0x2caa697: call   r13
    0x2caa69a: lea    rdi,[rsp+0x8]
    0x2caa69f: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2caa6a4: lea    rdi,[rsp+0x10]
    0x2caa6a9: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x2caa6ae: test   rax,rax
    0x2caa6b1: je     2caa6cf
    0x2caa6b3: lea    rdi,[rsp+0x10]
    0x2caa6b8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2caa6bd: mov    ebx,0x1
    0x2caa6c2: mov    rdi,r14
    0x2caa6c5: mov    rsi,rax
    0x2caa6c8: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2caa6cd: jmp    2caa6d1
    0x2caa6cf: xor    ebx,ebx
    0x2caa6d1: lea    rdi,[rsp+0x10]
    0x2caa6d6: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2caa6db: mov    eax,ebx
    0x2caa6dd: add    rsp,0x120
    0x2caa6e4: pop    rbx
    0x2caa6e5: pop    r12
    0x2caa6e7: pop    r13
    0x2caa6e9: pop    r14
    0x2caa6eb: pop    r15
    0x2caa6ed: ret
    0x2caa6ee: mov    rbx,rax
    0x2caa6f1: lea    rdi,[rsp+0x8]
    0x2caa6f6: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2caa6fb: jmp    2caa700
    0x2caa6fd: mov    rbx,rax
    0x2caa700: lea    rdi,[rsp+0x10]
    0x2caa705: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2caa70a: mov    rdi,rbx
    0x2caa70d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2caa630);
}

// Linux XP2 RVA 0x2caa720
int32_t IDealItem::lIsValid(lua_State* L) {
    /* XP2 assembly
    0x2caa720: push   rbp
    0x2caa721: push   r15
    0x2caa723: push   r14
    0x2caa725: push   rbx
    0x2caa726: sub    rsp,0x58
    0x2caa72a: mov    rbx,rdi
    0x2caa72d: mov    esi,0x1
    0x2caa732: mov    edx,0x1
    0x2caa737: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caa73c: mov    r14,rax
    0x2caa73f: mov    rdi,rbx
    0x2caa742: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2caa747: cmp    eax,0x2
    0x2caa74a: jl     2caa786
    0x2caa74c: call   1e64190 <GameCore::Lua::IDeal::GetTypeName()@plt>
    0x2caa751: mov    ebp,0x2
    0x2caa756: mov    esi,0x2
    0x2caa75b: mov    rdi,rbx
    0x2caa75e: mov    rdx,rax
    0x2caa761: call   1eba530 <GameCore::Lua::CheckScopedInstanceType(lua_State*, int, char const*)@plt>
    0x2caa766: test   al,al
    0x2caa768: je     2caa78b
    0x2caa76a: mov    esi,0x2
    0x2caa76f: mov    edx,0x1
    0x2caa774: mov    rdi,rbx
    0x2caa777: call   1f2efa0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDeal, GameCore::Diplomacy::Deal::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caa77c: mov    r15,rax
    0x2caa77f: mov    ebp,0x3
    0x2caa784: jmp    2caa78e
    0x2caa786: mov    ebp,0x2
    0x2caa78b: xor    r15d,r15d
    0x2caa78e: mov    rdi,rbx
    0x2caa791: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2caa796: cmp    eax,ebp
    0x2caa798: jl     2caa80a
    0x2caa79a: mov    rdi,rbx
    0x2caa79d: mov    esi,ebp
    0x2caa79f: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2caa7a4: test   al,al
    0x2caa7a6: je     2caa80a
    0x2caa7a8: mov    rbp,rsp
    0x2caa7ab: mov    rdi,rbp
    0x2caa7ae: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2caa7b3: mov    rax,QWORD PTR [r14]
    0x2caa7b6: mov    rdi,r14
    0x2caa7b9: mov    rsi,r15
    0x2caa7bc: mov    rdx,rbp
    0x2caa7bf: call   QWORD PTR [rax+0x90]
    0x2caa7c5: mov    ebp,eax
    0x2caa7c7: xor    esi,esi
    0x2caa7c9: cmp    ebp,0x1
    0x2caa7cc: sete   sil
    0x2caa7d0: mov    rdi,rbx
    0x2caa7d3: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2caa7d8: mov    rdi,rbx
    0x2caa7db: mov    esi,ebp
    0x2caa7dd: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2caa7e2: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2caa7e7: mov    rbp,QWORD PTR [rax]
    0x2caa7ea: mov    rdx,rsp
    0x2caa7ed: xor    ecx,ecx
    0x2caa7ef: mov    rdi,rax
    0x2caa7f2: mov    rsi,rbx
    0x2caa7f5: call   QWORD PTR [rbp+0xb0]
    0x2caa7fb: mov    rdi,rsp
    0x2caa7fe: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2caa803: mov    eax,0x3
    0x2caa808: jmp    2caa83d
    0x2caa80a: mov    rax,QWORD PTR [r14]
    0x2caa80d: xor    edx,edx
    0x2caa80f: mov    rdi,r14
    0x2caa812: mov    rsi,r15
    0x2caa815: call   QWORD PTR [rax+0x90]
    0x2caa81b: mov    ebp,eax
    0x2caa81d: xor    esi,esi
    0x2caa81f: cmp    ebp,0x1
    0x2caa822: sete   sil
    0x2caa826: mov    rdi,rbx
    0x2caa829: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2caa82e: mov    rdi,rbx
    0x2caa831: mov    esi,ebp
    0x2caa833: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2caa838: mov    eax,0x2
    0x2caa83d: add    rsp,0x58
    0x2caa841: pop    rbx
    0x2caa842: pop    r14
    0x2caa844: pop    r15
    0x2caa846: pop    rbp
    0x2caa847: ret
    0x2caa848: mov    rbx,rax
    0x2caa84b: mov    rdi,rsp
    0x2caa84e: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2caa853: mov    rdi,rbx
    0x2caa856: call   1f76d40 <_Unwind_Resume@plt>
    */
    auto* item = GetInstance(L, 1);
    const bool hasDeal = lua_gettop(L) >= 2 && CheckScopedInstanceType(L, 2, IDeal::GetTypeName());
    auto* deal = hasDeal ? IDeal::GetInstance(L, 2) : nullptr;
    const int index = hasDeal ? 3 : 2;
    const bool details = lua_gettop(L) >= index && lua_toboolean(L, index);
    const int result = item->IsValid(deal);
    lua_pushboolean(L, result == 1);
    lua_pushinteger(L, result);
    if (!details) return 2;
    if (result != 1) return luaL_error(L, "Deal validation diagnostics are unavailable.");
    lua_createtable(L, 0, 0);
    return 3;
}

// Linux XP2 RVA 0x2caa860
int32_t IDealItem::lHasPossibleValues(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1)->HasPossibleValues());
    return 1;
}

// Linux XP2 RVA 0x2caa8a0
int32_t IDealItem::lHasPossibleAmounts(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1)->HasPossibleAmounts());
    return 1;
}

// Linux XP2 RVA 0x2caa8e0
int32_t IDealItem::lHasPossibleDurations(lua_State* L) {
    lua_pushboolean(L, GetInstance(L, 1)->HasPossibleDurations());
    return 1;
}

// Linux XP2 RVA 0x2caa920
int32_t IDealItem::lGetFromPlayerID(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetFromPlayer());
    return 1;
}

// Linux XP2 RVA 0x2caa950
int32_t IDealItem::lSetFromPlayerID(lua_State* L) {
    GetInstance(L, 1)->SetFromPlayer(lua_tointeger(L, 2));
    return 0;
}

// Linux XP2 RVA 0x2caa990
int32_t IDealItem::lGetToPlayerID(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1)->GetToPlayer());
    return 1;
}

// Linux XP2 RVA 0x2caa9c0
int32_t IDealItem::lSetToPlayerID(lua_State* L) {
    GetInstance(L, 1)->SetToPlayer(lua_tointeger(L, 2));
    return 0;
}

// Linux XP2 RVA 0x2caaa00
int32_t IDealItem::lSetPlayerIDs(lua_State* L) {
    auto* item = GetInstance(L, 1);
    item->SetFromPlayer(lua_tointeger(L, 2));
    item->SetToPlayer(lua_tointeger(L, 3));
    return 0;
}

// Linux XP2 RVA 0x2caaa60
int32_t IDealItem::lGetPlayerIDs(lua_State* L) {
    auto* item = GetInstance(L, 1);
    lua_pushinteger(L, item->GetFromPlayer());
    lua_pushinteger(L, item->GetToPlayer());
    return 2;
}

// Linux XP2 RVA 0x2caaab0
int32_t IDealItem::lGetParameterValue(lua_State* L) {
    const auto& parameters = GetInstance(L, 1)->GetParameters();
    if (lua_gettop(L) < 2) return 0;
    const auto it = parameters.find(Utility::GetNumberOrHash(L, 2));
    if (it == parameters.end()) return 0;
    lua_pushinteger(L, static_cast<int>(it->second.bits));
    return 1;
}

// Linux XP2 RVA 0x2caab30
int32_t IDealItem::lSetParameterValue(lua_State* L) {
    /* XP2 assembly
    0x2caab30: push   rbp
    0x2caab31: push   r15
    0x2caab33: push   r14
    0x2caab35: push   r12
    0x2caab37: push   rbx
    0x2caab38: mov    rbx,rdi
    0x2caab3b: mov    esi,0x1
    0x2caab40: mov    edx,0x1
    0x2caab45: call   1f746b0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IDealItem, GameCore::Diplomacy::Deal::Item::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2caab4a: test   rax,rax
    0x2caab4d: je     2caabe9
    0x2caab53: mov    rcx,QWORD PTR [rax]
    0x2caab56: mov    rdi,rax
    0x2caab59: call   QWORD PTR [rcx+0x108]
    0x2caab5f: mov    r14,rax
    0x2caab62: mov    rdi,rbx
    0x2caab65: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2caab6a: cmp    eax,0x3
    0x2caab6d: jl     2caabe9
    0x2caab6f: mov    esi,0x2
    0x2caab74: mov    rdi,rbx
    0x2caab77: call   1e8d970 <GameCore::Lua::Utility::GetNumberOrHash(lua_State*, int)@plt>
    0x2caab7c: mov    ebp,eax
    0x2caab7e: test   ebp,ebp
    0x2caab80: je     2caabe9
    0x2caab82: mov    esi,0x3
    0x2caab87: mov    rdi,rbx
    0x2caab8a: call   1f263c0 <lua_isnil(lua_State*, int)@plt>
    0x2caab8f: test   eax,eax
    0x2caab91: je     2caaba3
    0x2caab93: mov    rax,QWORD PTR [r14]
    0x2caab96: mov    rdi,r14
    0x2caab99: mov    esi,ebp
    0x2caab9b: call   QWORD PTR [rax+0x148]
    0x2caaba1: jmp    2caabe9
    0x2caaba3: mov    rax,QWORD PTR [r14]
    0x2caaba6: xor    edx,edx
    0x2caaba8: xor    ecx,ecx
    0x2caabaa: mov    rdi,r14
    0x2caabad: mov    esi,ebp
    0x2caabaf: call   QWORD PTR [rax+0x150]
    0x2caabb5: mov    r15,rax
    0x2caabb8: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2caabbd: mov    rbp,rax
    0x2caabc0: mov    rax,QWORD PTR [rbp+0x0]
    0x2caabc4: mov    r12,QWORD PTR [rax+0xb8]
    0x2caabcb: mov    rax,QWORD PTR [r14]
    0x2caabce: mov    rdi,r14
    0x2caabd1: call   QWORD PTR [rax+0x20]
    0x2caabd4: mov    r8d,0x3
    0x2caabda: mov    rdi,rbp
    0x2caabdd: mov    rsi,rbx
    0x2caabe0: mov    rdx,r15
    0x2caabe3: mov    rcx,rax
    0x2caabe6: call   r12
    0x2caabe9: xor    eax,eax
    0x2caabeb: pop    rbx
    0x2caabec: pop    r12
    0x2caabee: pop    r14
    0x2caabf0: pop    r15
    0x2caabf2: pop    rbp
    0x2caabf3: ret
    */
    auto& parameters = GetInstance(L, 1)->EditParameters();
    if (lua_gettop(L) < 3) return 0;
    const unsigned key = Utility::GetNumberOrHash(L, 2);
    if (key) {
        if (lua_type(L, 3) == detail::nil) parameters.erase(key);
        else parameters[key] = dealParameter(L, 3);
    }
    return 0;
}

// Linux XP2 RVA 0x2caac10
GameCore::Diplomacy::Deal::Item::Types IDealItem::GetItemType(lua_State* L, int indx) {
    return static_cast<Diplomacy::Deal::Item::Types>(Utility::GetNumberOrHash(L, indx));
}

// Linux XP2 RVA 0x2caac20
unsigned int IDealItem::GetItemValueType(lua_State* L, int indx, GameCore::Diplomacy::Deal::Item::Types eType, unsigned int uiSubType) {
    const unsigned value = Utility::GetNumberOrHash(L, indx);
    const auto& context = IDeal::GetInstance(L, 1)->context;
    return Diplomacy::Deal::Manager::GetItemValueType(context, static_cast<unsigned>(eType), uiSubType, value);
}

// Linux XP2 RVA 0x2caac50
int32_t IDealItem::lGetType(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetType);
}

// Linux XP2 RVA 0x2caac60
int32_t IDealItem::lGetID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetID);
}

// Linux XP2 RVA 0x2caac70
int32_t IDealItem::lGetParentID(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetParentID);
}

// Linux XP2 RVA 0x2caac80
int32_t IDealItem::lIsChild(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsChild);
}

// Linux XP2 RVA 0x2caac90
int32_t IDealItem::lGetSubType(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetSubType);
}

// Linux XP2 RVA 0x2caaca0
int32_t IDealItem::lSetSubType(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::SetSubType);
}

// Linux XP2 RVA 0x2caacb0
int32_t IDealItem::lGetValueCategory(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetValueCategory);
}

// Linux XP2 RVA 0x2caacc0
int32_t IDealItem::lGetEnactedTurn(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetEnactedTurn);
}

// Linux XP2 RVA 0x2caacd0
int32_t IDealItem::lGetEndTurn(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetEndTurn);
}

// Linux XP2 RVA 0x2caace0
int32_t IDealItem::lGetDuration(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetDuration);
}

// Linux XP2 RVA 0x2caacf0
int32_t IDealItem::lSetDuration(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::SetDuration);
}

// Linux XP2 RVA 0x2caad00
int32_t IDealItem::lGetAmount(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetAmount);
}

// Linux XP2 RVA 0x2caad10
int32_t IDealItem::lSetAmount(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::SetAmount);
}

// Linux XP2 RVA 0x2caad20
int32_t IDealItem::lGetMaxAmount(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetMaxAmount);
}

// Linux XP2 RVA 0x2caad30
int32_t IDealItem::lGetMinAmount(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::GetMinAmount);
}

// Linux XP2 RVA 0x2caad40
int32_t IDealItem::lIsExpired(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsExpired);
}

// Linux XP2 RVA 0x2caad50
int32_t IDealItem::lIsLocked(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsLocked);
}

// Linux XP2 RVA 0x2caad60
int32_t IDealItem::lIsUnacceptable(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::IsUnacceptable);
}

// Linux XP2 RVA 0x2caad70
int32_t IDealItem::lSetLocked(lua_State* L) {
    return BasicLuaMethod(L, &Diplomacy::Deal::Item::Instance::SetLocked);
}

} // namespace GameCore::Lua
