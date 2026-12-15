#include "GameCore/Lua/INotificationInstance.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccf790
void INotificationInstance::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "AutoExpires", lAutoExpires);
    GameCore::Lua::detail::setMethod(L, t, "CanUserDismiss", lCanUserDismiss);
    GameCore::Lua::detail::setMethod(L, t, "GetAddedTurn", lGetAddedTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetCount", lGetCount);
    GameCore::Lua::detail::setMethod(L, t, "GetEndTurnBlocking", lGetEndTurnBlocking);
    GameCore::Lua::detail::setMethod(L, t, "GetExpireTurn", lGetExpireTurn);
    GameCore::Lua::detail::setMethod(L, t, "GetGroup", lGetGroup);
    GameCore::Lua::detail::setMethod(L, t, "GetID", lGetID);
    GameCore::Lua::detail::setMethod(L, t, "GetLocation", lGetLocation);
    GameCore::Lua::detail::setMethod(L, t, "GetMessage", lGetMessage);
    GameCore::Lua::detail::setMethod(L, t, "GetPlayerID", lGetPlayerID);
    GameCore::Lua::detail::setMethod(L, t, "GetSeverity", lGetSeverity);
    GameCore::Lua::detail::setMethod(L, t, "GetSummary", lGetSummary);
    GameCore::Lua::detail::setMethod(L, t, "GetTarget", lGetTarget);
    GameCore::Lua::detail::setMethod(L, t, "GetType", lGetType);
    GameCore::Lua::detail::setMethod(L, t, "GetTypeName", lGetTypeName);
    GameCore::Lua::detail::setMethod(L, t, "IsAutoNotify", lIsAutoNotify);
    GameCore::Lua::detail::setMethod(L, t, "IsDismissed", lIsDismissed);
    GameCore::Lua::detail::setMethod(L, t, "IsExpired", lIsExpired);
    GameCore::Lua::detail::setMethod(L, t, "IsLocationValid", lIsLocationValid);
    GameCore::Lua::detail::setMethod(L, t, "IsNeeded", lIsNeeded);
    GameCore::Lua::detail::setMethod(L, t, "IsTargetValid", lIsTargetValid);
    GameCore::Lua::detail::setMethod(L, t, "IsValidForPhase", lIsValidForPhase);
    GameCore::Lua::detail::setMethod(L, t, "IsVisibleInUI", lIsVisibleInUI);
    GameCore::Lua::detail::setMethod(L, t, "IsIconDisplayable", lIsIconDisplayable);
    GameCore::Lua::detail::setMethod(L, t, "Activate", lActivate);
    GameCore::Lua::detail::setMethod(L, t, "GetValue", lGetValue);
    GameCore::Lua::detail::setMethod(L, t, "GetIconName", lGetIconName);
}

// XP2 pending 0x2ccfc70
int32_t INotificationInstance::lGetID(lua_State * L) {
    /* XP2 assembly
    0x2ccfc70: push   r14
    0x2ccfc72: push   rbx
    0x2ccfc73: push   rax
    0x2ccfc74: mov    rbx,rdi
    0x2ccfc77: mov    esi,0x1
    0x2ccfc7c: mov    edx,0x1
    0x2ccfc81: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfc86: mov    r14,rsp
    0x2ccfc89: mov    rdi,r14
    0x2ccfc8c: mov    rsi,rax
    0x2ccfc8f: call   1e413a0 <GameCore::Reporting::Notification::Instance::GetID() const@plt>
    0x2ccfc94: mov    rdi,r14
    0x2ccfc97: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ccfc9c: mov    rdi,rbx
    0x2ccfc9f: mov    esi,eax
    0x2ccfca1: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccfca6: mov    eax,0x1
    0x2ccfcab: add    rsp,0x8
    0x2ccfcaf: pop    rbx
    0x2ccfcb0: pop    r14
    0x2ccfcb2: ret
    */
    xp2::unimplemented(0x2ccfc70);
}

// XP2 pending 0x2ccfcc0
int32_t INotificationInstance::lGetLocation(lua_State * L) {
    /* XP2 assembly
    0x2ccfcc0: push   r14
    0x2ccfcc2: push   rbx
    0x2ccfcc3: push   rax
    0x2ccfcc4: mov    r14,rdi
    0x2ccfcc7: mov    esi,0x1
    0x2ccfccc: mov    edx,0x1
    0x2ccfcd1: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfcd6: mov    rdi,rax
    0x2ccfcd9: call   1edb600 <GameCore::Reporting::Notification::Instance::GetLocation() const@plt>
    0x2ccfcde: mov    rbx,rax
    0x2ccfce1: mov    esi,DWORD PTR [rbx]
    0x2ccfce3: mov    rdi,r14
    0x2ccfce6: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccfceb: mov    esi,DWORD PTR [rbx+0x4]
    0x2ccfcee: mov    rdi,r14
    0x2ccfcf1: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccfcf6: mov    eax,0x2
    0x2ccfcfb: add    rsp,0x8
    0x2ccfcff: pop    rbx
    0x2ccfd00: pop    r14
    0x2ccfd02: ret
    */
    xp2::unimplemented(0x2ccfcc0);
}

// XP2 pending 0x2ccfd10
int32_t INotificationInstance::lGetMessage(lua_State * L) {
    /* XP2 assembly
    0x2ccfd10: push   rbx
    0x2ccfd11: mov    rbx,rdi
    0x2ccfd14: mov    esi,0x1
    0x2ccfd19: mov    edx,0x1
    0x2ccfd1e: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfd23: mov    rdi,rax
    0x2ccfd26: call   1f0a870 <GameCore::Reporting::Notification::Instance::GetMessageA() const@plt>
    0x2ccfd2b: mov    rdi,rax
    0x2ccfd2e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2ccfd33: mov    rdi,rbx
    0x2ccfd36: mov    rsi,rax
    0x2ccfd39: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccfd3e: mov    eax,0x1
    0x2ccfd43: pop    rbx
    0x2ccfd44: ret
    */
    xp2::unimplemented(0x2ccfd10);
}

// XP2 pending 0x2ccfd50
int32_t INotificationInstance::lGetSummary(lua_State * L) {
    /* XP2 assembly
    0x2ccfd50: push   rbx
    0x2ccfd51: mov    rbx,rdi
    0x2ccfd54: mov    esi,0x1
    0x2ccfd59: mov    edx,0x1
    0x2ccfd5e: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfd63: mov    rdi,rax
    0x2ccfd66: call   1f46520 <GameCore::Reporting::Notification::Instance::GetSummary() const@plt>
    0x2ccfd6b: mov    rdi,rax
    0x2ccfd6e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2ccfd73: mov    rdi,rbx
    0x2ccfd76: mov    rsi,rax
    0x2ccfd79: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccfd7e: mov    eax,0x1
    0x2ccfd83: pop    rbx
    0x2ccfd84: ret
    */
    xp2::unimplemented(0x2ccfd50);
}

// XP2 pending 0x2ccfd90
int32_t INotificationInstance::lGetTarget(lua_State * L) {
    /* XP2 assembly
    0x2ccfd90: push   r14
    0x2ccfd92: push   rbx
    0x2ccfd93: push   rax
    0x2ccfd94: mov    r14,rdi
    0x2ccfd97: mov    esi,0x1
    0x2ccfd9c: mov    edx,0x1
    0x2ccfda1: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfda6: mov    rdi,rax
    0x2ccfda9: call   1e3f0a0 <GameCore::Reporting::Notification::Instance::GetTarget() const@plt>
    0x2ccfdae: mov    rbx,rax
    0x2ccfdb1: mov    rdi,rbx
    0x2ccfdb4: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2ccfdb9: mov    ecx,eax
    0x2ccfdbb: xor    eax,eax
    0x2ccfdbd: test   cl,cl
    0x2ccfdbf: je     2ccfdfc
    0x2ccfdc1: mov    rdi,rbx
    0x2ccfdc4: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2ccfdc9: mov    rdi,r14
    0x2ccfdcc: mov    esi,eax
    0x2ccfdce: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccfdd3: mov    rdi,rbx
    0x2ccfdd6: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2ccfddb: mov    rdi,r14
    0x2ccfdde: mov    esi,eax
    0x2ccfde0: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccfde5: mov    rdi,rbx
    0x2ccfde8: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2ccfded: mov    rdi,r14
    0x2ccfdf0: mov    esi,eax
    0x2ccfdf2: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ccfdf7: mov    eax,0x3
    0x2ccfdfc: add    rsp,0x8
    0x2ccfe00: pop    rbx
    0x2ccfe01: pop    r14
    0x2ccfe03: ret
    */
    xp2::unimplemented(0x2ccfd90);
}

// XP2 pending 0x2ccfe10
int32_t INotificationInstance::lGetTypeName(lua_State * L) {
    /* XP2 assembly
    0x2ccfe10: push   rbp
    0x2ccfe11: push   r14
    0x2ccfe13: push   rbx
    0x2ccfe14: mov    rbx,rdi
    0x2ccfe17: call   1e24190 <GameCore::Definitions::GetNotificationDefinitions()@plt>
    0x2ccfe1c: mov    rbp,rax
    0x2ccfe1f: mov    r14d,0x1
    0x2ccfe25: mov    esi,0x1
    0x2ccfe2a: mov    edx,0x1
    0x2ccfe2f: mov    rdi,rbx
    0x2ccfe32: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfe37: mov    rdi,rax
    0x2ccfe3a: call   1fb8a40 <GameCore::Reporting::Notification::Instance::GetType() const@plt>
    0x2ccfe3f: mov    rdi,rbp
    0x2ccfe42: mov    esi,eax
    0x2ccfe44: call   1ebd630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::Find(unsigned int) const@plt>
    0x2ccfe49: test   rax,rax
    0x2ccfe4c: je     2ccfe63
    0x2ccfe4e: mov    rdi,rax
    0x2ccfe51: call   1f65e50 <GameCore::Definition::Notification::GetTypeName() const@plt>
    0x2ccfe56: mov    rdi,rbx
    0x2ccfe59: mov    rsi,rax
    0x2ccfe5c: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2ccfe61: jmp    2ccfe66
    0x2ccfe63: xor    r14d,r14d
    0x2ccfe66: mov    eax,r14d
    0x2ccfe69: pop    rbx
    0x2ccfe6a: pop    r14
    0x2ccfe6c: pop    rbp
    0x2ccfe6d: ret
    */
    xp2::unimplemented(0x2ccfe10);
}

// XP2 pending 0x2ccfe70
int32_t INotificationInstance::lActivate(lua_State * L) {
    /* XP2 assembly
    0x2ccfe70: push   r14
    0x2ccfe72: push   rbx
    0x2ccfe73: push   rax
    0x2ccfe74: mov    rbx,rdi
    0x2ccfe77: mov    esi,0x1
    0x2ccfe7c: mov    edx,0x1
    0x2ccfe81: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfe86: mov    r14,rax
    0x2ccfe89: test   r14,r14
    0x2ccfe8c: je     2ccfebb
    0x2ccfe8e: mov    rdi,rbx
    0x2ccfe91: call   1f12de0 <lua_gettop(lua_State*)@plt>
    0x2ccfe96: cmp    eax,0x2
    0x2ccfe99: jl     2ccfeaa
    0x2ccfe9b: mov    esi,0x2
    0x2ccfea0: mov    rdi,rbx
    0x2ccfea3: call   1e16f30 <lua_toboolean(lua_State*, int)@plt>
    0x2ccfea8: jmp    2ccfeac
    0x2ccfeaa: xor    eax,eax
    0x2ccfeac: mov    rcx,QWORD PTR [r14]
    0x2ccfeaf: movzx  esi,al
    0x2ccfeb2: mov    rdi,r14
    0x2ccfeb5: call   QWORD PTR [rcx+0x88]
    0x2ccfebb: xor    eax,eax
    0x2ccfebd: add    rsp,0x8
    0x2ccfec1: pop    rbx
    0x2ccfec2: pop    r14
    0x2ccfec4: ret
    */
    xp2::unimplemented(0x2ccfe70);
}

// XP2 pending 0x2ccfed0
int32_t INotificationInstance::lGetValue(lua_State * L) {
    /* XP2 assembly
    0x2ccfed0: push   rbp
    0x2ccfed1: push   r15
    0x2ccfed3: push   r14
    0x2ccfed5: push   rbx
    0x2ccfed6: push   rax
    0x2ccfed7: mov    rbx,rdi
    0x2ccfeda: mov    esi,0x1
    0x2ccfedf: mov    edx,0x1
    0x2ccfee4: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccfee9: mov    rbp,rax
    0x2ccfeec: xor    r14d,r14d
    0x2ccfeef: test   rbp,rbp
    0x2ccfef2: je     2ccff73
    0x2ccfef4: mov    esi,0x2
    0x2ccfef9: mov    rdi,rbx
    0x2ccfefc: call   1eb9780 <lua_isnumber(lua_State*, int)@plt>
    0x2ccff01: mov    esi,0x2
    0x2ccff06: mov    rdi,rbx
    0x2ccff09: test   eax,eax
    0x2ccff0b: je     2ccff14
    0x2ccff0d: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2ccff12: jmp    2ccff37
    0x2ccff14: call   1f90940 <lua_isstring(lua_State*, int)@plt>
    0x2ccff19: test   eax,eax
    0x2ccff1b: je     2ccff73
    0x2ccff1d: mov    esi,0x2
    0x2ccff22: mov    rdi,rbx
    0x2ccff25: call   1ebce50 <lua_tostring(lua_State*, int)@plt>
    0x2ccff2a: cmp    BYTE PTR [rax],0x0
    0x2ccff2d: je     2ccff73
    0x2ccff2f: mov    rdi,rax
    0x2ccff32: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2ccff37: mov    r15d,eax
    0x2ccff3a: mov    rdi,rbp
    0x2ccff3d: call   1f666e0 <GameCore::Reporting::Notification::Instance::GetParameters() const@plt>
    0x2ccff42: mov    rcx,QWORD PTR [rax]
    0x2ccff45: mov    rdi,rax
    0x2ccff48: mov    esi,r15d
    0x2ccff4b: call   QWORD PTR [rcx+0x60]
    0x2ccff4e: mov    rbp,rax
    0x2ccff51: test   rbp,rbp
    0x2ccff54: je     2ccff73
    0x2ccff56: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2ccff5b: mov    rcx,QWORD PTR [rax]
    0x2ccff5e: mov    rdi,rax
    0x2ccff61: mov    rsi,rbx
    0x2ccff64: mov    rdx,rbp
    0x2ccff67: call   QWORD PTR [rcx+0xa0]
    0x2ccff6d: mov    r14d,0x1
    0x2ccff73: mov    eax,r14d
    0x2ccff76: add    rsp,0x8
    0x2ccff7a: pop    rbx
    0x2ccff7b: pop    r14
    0x2ccff7d: pop    r15
    0x2ccff7f: pop    rbp
    0x2ccff80: ret
    */
    xp2::unimplemented(0x2ccfed0);
}

// XP2 pending 0x2ccff90
int32_t INotificationInstance::lGetIconName(lua_State * L) {
    /* XP2 assembly
    0x2ccff90: push   rbp
    0x2ccff91: push   r15
    0x2ccff93: push   r14
    0x2ccff95: push   rbx
    0x2ccff96: sub    rsp,0x218
    0x2ccff9d: mov    r14,rdi
    0x2ccffa0: mov    esi,0x1
    0x2ccffa5: mov    edx,0x1
    0x2ccffaa: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccffaf: mov    rbp,rax
    0x2ccffb2: xor    r15d,r15d
    0x2ccffb5: test   rbp,rbp
    0x2ccffb8: je     2cd0093
    0x2ccffbe: call   1e24190 <GameCore::Definitions::GetNotificationDefinitions()@plt>
    0x2ccffc3: mov    rbx,rax
    0x2ccffc6: mov    esi,0x1
    0x2ccffcb: mov    edx,0x1
    0x2ccffd0: mov    rdi,r14
    0x2ccffd3: call   1f5d160 <GameCore::Lua::ScopedInstance<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2ccffd8: mov    rdi,rax
    0x2ccffdb: call   1fb8a40 <GameCore::Reporting::Notification::Instance::GetType() const@plt>
    0x2ccffe0: mov    rdi,rbx
    0x2ccffe3: mov    esi,eax
    0x2ccffe5: call   1ebd630 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Notification>::Find(unsigned int) const@plt>
    0x2ccffea: mov    rbx,rax
    0x2ccffed: test   rbx,rbx
    0x2ccfff0: je     2cd0009
    0x2ccfff2: mov    rdi,rbx
    0x2ccfff5: call   1e24c20 <GameCore::Definition::Notification::GetIcon() const@plt>
    0x2ccfffa: test   rax,rax
    0x2ccfffd: je     2cd0009
    0x2ccffff: mov    rdi,rbx
    0x2cd0002: call   1e24c20 <GameCore::Definition::Notification::GetIcon() const@plt>
    0x2cd0007: jmp    2cd0031
    0x2cd0009: mov    rdi,rbp
    0x2cd000c: call   1f666e0 <GameCore::Reporting::Notification::Instance::GetParameters() const@plt>
    0x2cd0011: mov    rcx,QWORD PTR [rax]
    0x2cd0014: mov    esi,0x3a59791a
    0x2cd0019: mov    rdi,rax
    0x2cd001c: call   QWORD PTR [rcx+0x60]
    0x2cd001f: test   rax,rax
    0x2cd0022: je     2cd003e
    0x2cd0024: mov    rdi,rax
    0x2cd0027: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x2cd002c: test   rax,rax
    0x2cd002f: je     2cd003e
    0x2cd0031: mov    rdi,r14
    0x2cd0034: mov    rsi,rax
    0x2cd0037: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd003c: jmp    2cd008d
    0x2cd003e: test   rbx,rbx
    0x2cd0041: je     2cd0093
    0x2cd0043: lea    rdi,[rsp+0x8]
    0x2cd0048: call   1f31aa0 <String::Buffer<512u, (String::Encoding)0>::Buffer()@plt>
    0x2cd004d: mov    rdi,rbx
    0x2cd0050: call   1f65e50 <GameCore::Definition::Notification::GetTypeName() const@plt>
    0x2cd0055: mov    rcx,rax
    0x2cd0058: lea    rsi,[rip+0x2b164f]        # 2f816ae <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xeee>
    0x2cd005f: lea    rdi,[rsp+0x8]
    0x2cd0064: xor    eax,eax
    0x2cd0066: mov    rdx,rcx
    0x2cd0069: call   1f80140 <String::Buffer<512u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2cd006e: lea    rdi,[rsp+0x8]
    0x2cd0073: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2cd0078: mov    rdi,r14
    0x2cd007b: mov    rsi,rax
    0x2cd007e: call   1f91d40 <lua_pushstring(lua_State*, char const*)@plt>
    0x2cd0083: lea    rdi,[rsp+0x8]
    0x2cd0088: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2cd008d: mov    r15d,0x1
    0x2cd0093: mov    eax,r15d
    0x2cd0096: add    rsp,0x218
    0x2cd009d: pop    rbx
    0x2cd009e: pop    r14
    0x2cd00a0: pop    r15
    0x2cd00a2: pop    rbp
    0x2cd00a3: ret
    0x2cd00a4: mov    rbx,rax
    0x2cd00a7: lea    rdi,[rsp+0x8]
    0x2cd00ac: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2cd00b1: mov    rdi,rbx
    0x2cd00b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ccff90);
}

// XP2 pending 0x2cd00d0
int32_t INotificationInstance::lAutoExpires(lua_State * L) {
    /* XP2 assembly
    0x2cd00d0: mov    esi,0x41
    0x2cd00d5: xor    edx,edx
    0x2cd00d7: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd00d0);
}

// XP2 pending 0x2cd00e0
int32_t INotificationInstance::lCanUserDismiss(lua_State * L) {
    /* XP2 assembly
    0x2cd00e0: mov    esi,0x49
    0x2cd00e5: xor    edx,edx
    0x2cd00e7: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd00e0);
}

// XP2 pending 0x2cd00f0
int32_t INotificationInstance::lGetAddedTurn(lua_State * L) {
    /* XP2 assembly
    0x2cd00f0: mov    rsi,QWORD PTR [rip+0xe4fd19]        # 3b1fe10 <GameCore::Reporting::Notification::Instance::GetAddedTurn() const+0xe4fa00>
    0x2cd00f7: xor    edx,edx
    0x2cd00f9: jmp    1f9e2e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd00f0);
}

// XP2 pending 0x2cd0100
int32_t INotificationInstance::lGetCount(lua_State * L) {
    /* XP2 assembly
    0x2cd0100: mov    rsi,QWORD PTR [rip+0xe4b399]        # 3b1b4a0 <GameCore::Reporting::Notification::Instance::GetCount() const+0xe4b080>
    0x2cd0107: xor    edx,edx
    0x2cd0109: jmp    1f9e2e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd0100);
}

// XP2 pending 0x2cd0110
int32_t INotificationInstance::lGetEndTurnBlocking(lua_State * L) {
    /* XP2 assembly
    0x2cd0110: mov    esi,0x51
    0x2cd0115: xor    edx,edx
    0x2cd0117: jmp    1e401f0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::EndTurnBlockingTypes>(lua_State*, GameCore::EndTurnBlockingTypes (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd0110);
}

// XP2 pending 0x2cd0120
int32_t INotificationInstance::lGetExpireTurn(lua_State * L) {
    /* XP2 assembly
    0x2cd0120: mov    rsi,QWORD PTR [rip+0xe364d1]        # 3b065f8 <GameCore::Reporting::Notification::Instance::GetExpireTurn() const+0xe36168>
    0x2cd0127: xor    edx,edx
    0x2cd0129: jmp    1f9e2e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<int>(lua_State*, int (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd0120);
}

// XP2 pending 0x2cd0130
int32_t INotificationInstance::lGetGroup(lua_State * L) {
    /* XP2 assembly
    0x2cd0130: mov    rsi,QWORD PTR [rip+0xe44d21]        # 3b14e58 <GameCore::Reporting::Notification::Instance::GetGroup() const+0xe44968>
    0x2cd0137: xor    edx,edx
    0x2cd0139: jmp    1f1c6e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::Notifications::Group::Types>(lua_State*, GameCore::Notifications::Group::Types (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd0130);
}

// XP2 pending 0x2cd0140
int32_t INotificationInstance::lGetPlayerID(lua_State * L) {
    /* XP2 assembly
    0x2cd0140: mov    rsi,QWORD PTR [rip+0xe44f49]        # 3b15090 <GameCore::Reporting::Notification::Instance::GetPlayerID() const+0xe44b30>
    0x2cd0147: xor    edx,edx
    0x2cd0149: jmp    1e44cd0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::PlayerTypes>(lua_State*, GameCore::PlayerTypes (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd0140);
}

// XP2 pending 0x2cd0150
int32_t INotificationInstance::lGetSeverity(lua_State * L) {
    /* XP2 assembly
    0x2cd0150: mov    rsi,QWORD PTR [rip+0xe41359]        # 3b114b0 <GameCore::Reporting::Notification::Instance::GetSeverity() const+0xe40ef0>
    0x2cd0157: xor    edx,edx
    0x2cd0159: jmp    1e42290 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::Notifications::Severity::Types>(lua_State*, GameCore::Notifications::Severity::Types (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd0150);
}

// XP2 pending 0x2cd0160
int32_t INotificationInstance::lGetType(lua_State * L) {
    /* XP2 assembly
    0x2cd0160: mov    rsi,QWORD PTR [rip+0xe3a0d1]        # 3b0a238 <GameCore::Reporting::Notification::Instance::GetType() const+0x13e7478>
    0x2cd0167: xor    edx,edx
    0x2cd0169: jmp    1eaff90 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<GameCore::Notifications::Types>(lua_State*, GameCore::Notifications::Types (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd0160);
}

// XP2 pending 0x2cd0170
int32_t INotificationInstance::lIsAutoNotify(lua_State * L) {
    /* XP2 assembly
    0x2cd0170: mov    rsi,QWORD PTR [rip+0xe4b0a9]        # 3b1b220 <GameCore::Reporting::Notification::Instance::IsAutoNotify() const+0xe4abe0>
    0x2cd0177: xor    edx,edx
    0x2cd0179: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd0170);
}

// XP2 pending 0x2cd0180
int32_t INotificationInstance::lIsDismissed(lua_State * L) {
    /* XP2 assembly
    0x2cd0180: mov    rsi,QWORD PTR [rip+0xe3f3f1]        # 3b0f578 <GameCore::Reporting::Notification::Instance::IsDismissed() const+0x13ec7a8>
    0x2cd0187: xor    edx,edx
    0x2cd0189: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd0180);
}

// XP2 pending 0x2cd0190
int32_t INotificationInstance::lIsExpired(lua_State * L) {
    /* XP2 assembly
    0x2cd0190: mov    esi,0x29
    0x2cd0195: xor    edx,edx
    0x2cd0197: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd0190);
}

// XP2 pending 0x2cd01a0
int32_t INotificationInstance::lIsLocationValid(lua_State * L) {
    /* XP2 assembly
    0x2cd01a0: mov    rsi,QWORD PTR [rip+0xe433b9]        # 3b13560 <GameCore::Reporting::Notification::Instance::IsLocationValid() const+0xe42f10>
    0x2cd01a7: xor    edx,edx
    0x2cd01a9: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd01a0);
}

// XP2 pending 0x2cd01b0
int32_t INotificationInstance::lIsNeeded(lua_State * L) {
    /* XP2 assembly
    0x2cd01b0: mov    esi,0x39
    0x2cd01b5: xor    edx,edx
    0x2cd01b7: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd01b0);
}

// XP2 pending 0x2cd01c0
int32_t INotificationInstance::lIsTargetValid(lua_State * L) {
    /* XP2 assembly
    0x2cd01c0: mov    rsi,QWORD PTR [rip+0xe50749]        # 3b20910 <GameCore::Reporting::Notification::Instance::IsTargetValid() const+0xe502b0>
    0x2cd01c7: xor    edx,edx
    0x2cd01c9: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd01c0);
}

// XP2 pending 0x2cd01d0
int32_t INotificationInstance::lIsValidForPhase(lua_State * L) {
    /* XP2 assembly
    0x2cd01d0: mov    esi,0x31
    0x2cd01d5: xor    edx,edx
    0x2cd01d7: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd01d0);
}

// XP2 pending 0x2cd01e0
int32_t INotificationInstance::lIsVisibleInUI(lua_State * L) {
    /* XP2 assembly
    0x2cd01e0: mov    rsi,QWORD PTR [rip+0xe42251]        # 3b12438 <GameCore::Reporting::Notification::Instance::IsVisibleInUI() const+0xde3f38>
    0x2cd01e7: xor    edx,edx
    0x2cd01e9: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd01e0);
}

// XP2 pending 0x2cd01f0
int32_t INotificationInstance::lIsIconDisplayable(lua_State * L) {
    /* XP2 assembly
    0x2cd01f0: mov    rsi,QWORD PTR [rip+0xe42301]        # 3b124f8 <GameCore::Reporting::Notification::Instance::IsIconDisplayable() const+0xde3fa8>
    0x2cd01f7: xor    edx,edx
    0x2cd01f9: jmp    1ed4660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::INotificationInstance, GameCore::Reporting::Notification::Instance>::BasicLuaMethod<bool>(lua_State*, bool (GameCore::Reporting::Notification::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd01f0);
}

// Linux XP2 RVA 0x2cd00c0
void INotificationInstance::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd0670
const char* INotificationInstance::GetTypeName() { return "NotificationInstance"; }

} // namespace GameCore::Lua
