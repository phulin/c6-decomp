#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/IPlayerConfiguration.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd69d0
void IPlayerConfiguration::Register(lua_State* L) {
    detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cd69e0
int IPlayerConfiguration::pRegister(lua_State* L) {
    auto& config = ScriptMapBindings::Get(L).map.world.game.config;
    detail::pushGlobalTable(L, "PlayerConfigurations");
    for (int id = 0; id < 64; ++id) {
        Push(L, const_cast<c6::initialization::Slot*>(&config.GetPlayerConfiguration(id)));
        lua_rawseti(L, -2, id);
    }
    return 0;
}

// Linux XP2 RVA 0x2cd6a90
void IPlayerConfiguration::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetCivilizationTypeID", lGetCivilizationTypeID);
    GameCore::Lua::detail::setMethod(L, t, "GetCivilizationTypeName", lGetCivilizationTypeName);
    GameCore::Lua::detail::setMethod(L, t, "GetCivilizationDescription", lGetCivilizationDescription);
    GameCore::Lua::detail::setMethod(L, t, "GetCivilizationShortDescription", lGetCivilizationShortDescription);
    GameCore::Lua::detail::setMethod(L, t, "GetCivilizationLevelTypeID", lGetCivilizationLevelTypeID);
    GameCore::Lua::detail::setMethod(L, t, "GetCivilizationLevelTypeName", lGetCivilizationLevelTypeName);
    GameCore::Lua::detail::setMethod(L, t, "GetLeaderTypeID", lGetLeaderTypeID);
    GameCore::Lua::detail::setMethod(L, t, "GetLeaderTypeName", lGetLeaderTypeName);
    GameCore::Lua::detail::setMethod(L, t, "GetLeaderName", lGetLeaderName);
    GameCore::Lua::detail::setMethod(L, t, "GetNickName", lGetNickName);
    GameCore::Lua::detail::setMethod(L, t, "GetSlotName", lGetSlotName);
    GameCore::Lua::detail::setMethod(L, t, "GetPlayerName", lGetPlayerName);
    GameCore::Lua::detail::setMethod(L, t, "GetHandicapTypeID", lGetHandicapTypeID);
    GameCore::Lua::detail::setMethod(L, t, "GetColor", lGetColor);
    GameCore::Lua::detail::setMethod(L, t, "GetSlotStatus", lGetSlotStatus);
    GameCore::Lua::detail::setMethod(L, t, "GetStartingPosition", lGetStartingPosition);
}

// XP2 pending 0x2cd6d60
int32_t IPlayerConfiguration::lGetStartingPosition(lua_State * L) {
    /* XP2 assembly
    0x2cd6d60: push   r14
    0x2cd6d62: push   rbx
    0x2cd6d63: sub    rsp,0x48
    0x2cd6d67: mov    rbx,rdi
    0x2cd6d6a: mov    esi,0x1
    0x2cd6d6f: mov    edx,0x1
    0x2cd6d74: call   1e5f3a0 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::GetInstance(lua_State*, int, bool)@plt>
    0x2cd6d79: mov    rdi,rsp
    0x2cd6d7c: mov    rsi,rax
    0x2cd6d7f: call   1f2fae0 <GameCore::Configuration::Player::Instance::GetStartingPosition() const@plt>
    0x2cd6d84: xor    esi,esi
    0x2cd6d86: mov    edx,0x2
    0x2cd6d8b: mov    rdi,rbx
    0x2cd6d8e: call   1e658d0 <lua_createtable(lua_State*, int, int)@plt>
    0x2cd6d93: lea    r14,[rsp+0x8]
    0x2cd6d98: mov    edx,0xffffffff
    0x2cd6d9d: mov    rdi,r14
    0x2cd6da0: mov    rsi,rbx
    0x2cd6da3: call   1f73660 <Lua::Table::Table(lua_State*, int)@plt>
    0x2cd6da8: mov    ebx,DWORD PTR [rsp]
    0x2cd6dab: lea    rdx,[rip+0x27fa18]        # 2f567ca <Serialization::CurrentVersion+0x6a>
    0x2cd6db2: lea    rdi,[rsp+0x30]
    0x2cd6db7: mov    rsi,r14
    0x2cd6dba: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cd6dbf: lea    rdi,[rsp+0x30]
    0x2cd6dc4: mov    esi,ebx
    0x2cd6dc6: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cd6dcb: lea    rdi,[rsp+0x30]
    0x2cd6dd0: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cd6dd5: mov    ebx,DWORD PTR [rsp+0x4]
    0x2cd6dd9: lea    rdx,[rip+0x283c2c]        # 2f5aa0c <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0xf7c>
    0x2cd6de0: lea    rdi,[rsp+0x18]
    0x2cd6de5: lea    rsi,[rsp+0x8]
    0x2cd6dea: call   1f395b0 <Lua::Table::Field Lua::Table::operator[]<char const*>(char const*)@plt>
    0x2cd6def: lea    rdi,[rsp+0x18]
    0x2cd6df4: mov    esi,ebx
    0x2cd6df6: call   1e64c80 <Lua::Table::Field const& Lua::Table::Field::operator=<int>(int)@plt>
    0x2cd6dfb: lea    rdi,[rsp+0x18]
    0x2cd6e00: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cd6e05: lea    rdi,[rsp+0x8]
    0x2cd6e0a: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cd6e0f: mov    eax,0x1
    0x2cd6e14: add    rsp,0x48
    0x2cd6e18: pop    rbx
    0x2cd6e19: pop    r14
    0x2cd6e1b: ret
    0x2cd6e1c: mov    rbx,rax
    0x2cd6e1f: lea    rdi,[rsp+0x18]
    0x2cd6e24: jmp    2cd6e2e
    0x2cd6e26: mov    rbx,rax
    0x2cd6e29: lea    rdi,[rsp+0x30]
    0x2cd6e2e: call   1f751b0 <Lua::Table::Field::~Field()@plt>
    0x2cd6e33: jmp    2cd6e38
    0x2cd6e35: mov    rbx,rax
    0x2cd6e38: lea    rdi,[rsp+0x8]
    0x2cd6e3d: call   1f5d6e0 <Lua::Table::~Table()@plt>
    0x2cd6e42: mov    rdi,rbx
    0x2cd6e45: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2cd6d60);
}

// XP2 pending 0x2cd6e80
int32_t IPlayerConfiguration::lGetCivilizationTypeID(lua_State * L) {
    /* XP2 assembly
    0x2cd6e80: mov    rsi,QWORD PTR [rip+0xe3b091]        # 3b11f18 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const+0x1226ed8>
    0x2cd6e87: xor    edx,edx
    0x2cd6e89: jmp    1ea08d0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<GameCore::CivilizationTypes>(lua_State*, GameCore::CivilizationTypes (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd6e80);
}

// XP2 pending 0x2cd6e90
int32_t IPlayerConfiguration::lGetCivilizationTypeName(lua_State * L) {
    /* XP2 assembly
    0x2cd6e90: mov    rsi,QWORD PTR [rip+0xe3c079]        # 3b12f10 <GameCore::Configuration::Player::Instance::GetCivilizationTypeName(bool) const+0x1227ea0>
    0x2cd6e97: xor    edx,edx
    0x2cd6e99: jmp    1f11660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*, bool>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)(bool) const)@plt>
    */
    xp2::unimplemented(0x2cd6e90);
}

// XP2 pending 0x2cd6ea0
int32_t IPlayerConfiguration::lGetCivilizationDescription(lua_State * L) {
    /* XP2 assembly
    0x2cd6ea0: mov    rsi,QWORD PTR [rip+0xe41bb9]        # 3b18a60 <GameCore::Configuration::Player::Instance::GetCivilizationDescription() const+0x122d890>
    0x2cd6ea7: xor    edx,edx
    0x2cd6ea9: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd6ea0);
}

// XP2 pending 0x2cd6eb0
int32_t IPlayerConfiguration::lGetCivilizationShortDescription(lua_State * L) {
    /* XP2 assembly
    0x2cd6eb0: mov    rsi,QWORD PTR [rip+0xe3d0e9]        # 3b13fa0 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const+0x1228d80>
    0x2cd6eb7: xor    edx,edx
    0x2cd6eb9: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd6eb0);
}

// XP2 pending 0x2cd6ec0
int32_t IPlayerConfiguration::lGetCivilizationLevelTypeID(lua_State * L) {
    /* XP2 assembly
    0x2cd6ec0: mov    rsi,QWORD PTR [rip+0xe3fcf9]        # 3b16bc0 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const+0x122b900>
    0x2cd6ec7: xor    edx,edx
    0x2cd6ec9: jmp    1f30890 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<GameCore::CivilizationLevelTypes>(lua_State*, GameCore::CivilizationLevelTypes (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd6ec0);
}

// XP2 pending 0x2cd6ed0
int32_t IPlayerConfiguration::lGetCivilizationLevelTypeName(lua_State * L) {
    /* XP2 assembly
    0x2cd6ed0: mov    rsi,QWORD PTR [rip+0xe323d9]        # 3b092b0 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeName() const+0x121dfc0>
    0x2cd6ed7: xor    edx,edx
    0x2cd6ed9: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd6ed0);
}

// XP2 pending 0x2cd6ee0
int32_t IPlayerConfiguration::lGetLeaderTypeID(lua_State * L) {
    /* XP2 assembly
    0x2cd6ee0: mov    rsi,QWORD PTR [rip+0xe33759]        # 3b0a640 <GameCore::Configuration::Player::Instance::GetLeaderTypeID() const+0x121ef30>
    0x2cd6ee7: xor    edx,edx
    0x2cd6ee9: jmp    1e82770 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<GameCore::LeaderTypes>(lua_State*, GameCore::LeaderTypes (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd6ee0);
}

// XP2 pending 0x2cd6ef0
int32_t IPlayerConfiguration::lGetLeaderTypeName(lua_State * L) {
    /* XP2 assembly
    0x2cd6ef0: mov    rsi,QWORD PTR [rip+0xe456b9]        # 3b1c5b0 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const+0x1230e70>
    0x2cd6ef7: xor    edx,edx
    0x2cd6ef9: jmp    1f11660 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*, bool>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)(bool) const)@plt>
    */
    xp2::unimplemented(0x2cd6ef0);
}

// XP2 pending 0x2cd6f00
int32_t IPlayerConfiguration::lGetLeaderName(lua_State * L) {
    /* XP2 assembly
    0x2cd6f00: mov    rsi,QWORD PTR [rip+0xe348e9]        # 3b0b7f0 <GameCore::Configuration::Player::Instance::GetLeaderName() const+0x121fb80>
    0x2cd6f07: xor    edx,edx
    0x2cd6f09: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd6f00);
}

// XP2 pending 0x2cd6f10
int32_t IPlayerConfiguration::lGetNickName(lua_State * L) {
    /* XP2 assembly
    0x2cd6f10: mov    rsi,QWORD PTR [rip+0xe2ef81]        # 3b05e98 <GameCore::Configuration::Player::Instance::GetNickName() const+0x121a148>
    0x2cd6f17: xor    edx,edx
    0x2cd6f19: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd6f10);
}

// XP2 pending 0x2cd6f20
int32_t IPlayerConfiguration::lGetSlotName(lua_State * L) {
    /* XP2 assembly
    0x2cd6f20: mov    rsi,QWORD PTR [rip+0xe46cf1]        # 3b1dc18 <GameCore::Configuration::Player::Instance::GetSlotName() const+0x1231e18>
    0x2cd6f27: xor    edx,edx
    0x2cd6f29: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd6f20);
}

// XP2 pending 0x2cd6f30
int32_t IPlayerConfiguration::lGetPlayerName(lua_State * L) {
    /* XP2 assembly
    0x2cd6f30: mov    rsi,QWORD PTR [rip+0xe45d49]        # 3b1cc80 <GameCore::Configuration::Player::Instance::GetPlayerName() const+0x1230dc0>
    0x2cd6f37: xor    edx,edx
    0x2cd6f39: jmp    1f30d70 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<char const*>(lua_State*, char const* (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd6f30);
}

// XP2 pending 0x2cd6f40
int32_t IPlayerConfiguration::lGetHandicapTypeID(lua_State * L) {
    /* XP2 assembly
    0x2cd6f40: mov    rsi,QWORD PTR [rip+0xe2f509]        # 3b06450 <GameCore::Configuration::Player::Instance::GetHandicapTypeID() const+0x121a460>
    0x2cd6f47: xor    edx,edx
    0x2cd6f49: jmp    1fb45a0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<GameCore::HandicapTypes>(lua_State*, GameCore::HandicapTypes (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd6f40);
}

// XP2 pending 0x2cd6f50
int32_t IPlayerConfiguration::lGetColor(lua_State * L) {
    /* XP2 assembly
    0x2cd6f50: mov    rsi,QWORD PTR [rip+0xe38a51]        # 3b0f9a8 <GameCore::Configuration::Player::Instance::GetColor() const+0x1223988>
    0x2cd6f57: xor    edx,edx
    0x2cd6f59: jmp    1e67380 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<GameCore::PlayerColorTypes>(lua_State*, GameCore::PlayerColorTypes (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd6f50);
}

// XP2 pending 0x2cd6f60
int32_t IPlayerConfiguration::lGetSlotStatus(lua_State * L) {
    /* XP2 assembly
    0x2cd6f60: mov    rsi,QWORD PTR [rip+0xe3f289]        # 3b161f0 <GameCore::Configuration::Player::Instance::GetSlotStatus() const+0x122a380>
    0x2cd6f67: xor    edx,edx
    0x2cd6f69: jmp    1e78f30 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerConfiguration, GameCore::Configuration::Player::Instance>::BasicLuaMethod<GameCore::SlotStatus>(lua_State*, GameCore::SlotStatus (GameCore::Configuration::Player::Instance::*)() const)@plt>
    */
    xp2::unimplemented(0x2cd6f60);
}

} // namespace GameCore::Lua
