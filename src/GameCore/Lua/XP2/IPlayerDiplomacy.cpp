#include "GameCore/Lua/XP2/IPlayerDiplomacy.hpp"

namespace GameCore::Lua::XP2 {

// Linux XP2 RVA 0x2ceb6e0
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IPlayerDiplomacy>();
}

// Linux XP2 RVA 0x2ceb750
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayerDiplomacy::PushMethods(L, t);
    GameCore::Lua::detail::setMethod(L, t, "GetFavor", lGetFavor);
    GameCore::Lua::detail::setMethod(L, t, "ChangeFavor", lChangeFavor);
    GameCore::Lua::detail::setMethod(L, t, "GetFavorPerTurn", lGetFavorPerTurn);
    GameCore::Lua::detail::setMethod(L, t, "CalcFavorPerTurnFromAlliances", lCalcFavorPerTurnFromAlliances);
}

// XP2 pending 0x2ceb820
int32_t IPlayerDiplomacy::lGetFavor(lua_State * L) {
    /* XP2 assembly
    0x2ceb820: push   rbx
    0x2ceb821: mov    rbx,rdi
    0x2ceb824: mov    esi,0x1
    0x2ceb829: mov    edx,0x1
    0x2ceb82e: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2ceb833: test   rax,rax
    0x2ceb836: je     2ceb85b
    0x2ceb838: mov    rdi,rax
    0x2ceb83b: call   1e68520 <GameCore::Player::Diplomacy::GetPlayer() const@plt>
    0x2ceb840: mov    rdi,rax
    0x2ceb843: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2ceb848: mov    edi,eax
    0x2ceb84a: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x2ceb84f: mov    rdi,rax
    0x2ceb852: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x2ceb857: mov    esi,eax
    0x2ceb859: jmp    2ceb85d
    0x2ceb85b: xor    esi,esi
    0x2ceb85d: mov    rdi,rbx
    0x2ceb860: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ceb865: mov    eax,0x1
    0x2ceb86a: pop    rbx
    0x2ceb86b: ret
    */
    xp2::unimplemented(0x2ceb820);
}

// XP2 pending 0x2ceb870
int32_t IPlayerDiplomacy::lChangeFavor(lua_State * L) {
    /* XP2 assembly
    0x2ceb870: push   rbp
    0x2ceb871: push   r14
    0x2ceb873: push   rbx
    0x2ceb874: mov    r14,rdi
    0x2ceb877: mov    esi,0x1
    0x2ceb87c: mov    edx,0x1
    0x2ceb881: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2ceb886: mov    rbx,rax
    0x2ceb889: test   rbx,rbx
    0x2ceb88c: je     2ceb8c5
    0x2ceb88e: mov    esi,0x2
    0x2ceb893: xor    edx,edx
    0x2ceb895: mov    rdi,r14
    0x2ceb898: call   1e0f070 <luaL_optinteger(lua_State*, int, int)@plt>
    0x2ceb89d: mov    ebp,eax
    0x2ceb89f: mov    rdi,rbx
    0x2ceb8a2: call   1e68520 <GameCore::Player::Diplomacy::GetPlayer() const@plt>
    0x2ceb8a7: mov    rdi,rax
    0x2ceb8aa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2ceb8af: mov    edi,eax
    0x2ceb8b1: call   1e63c90 <GameCore::Player::Congress::Edit(GameCore::PlayerTypes)@plt>
    0x2ceb8b6: mov    edx,0xffffffff
    0x2ceb8bb: mov    rdi,rax
    0x2ceb8be: mov    esi,ebp
    0x2ceb8c0: call   1e597d0 <GameCore::Player::Congress::ChangeDiplomaticFavor(int, GameCore::FavorChangeReason)@plt>
    0x2ceb8c5: xor    eax,eax
    0x2ceb8c7: pop    rbx
    0x2ceb8c8: pop    r14
    0x2ceb8ca: pop    rbp
    0x2ceb8cb: ret
    */
    xp2::unimplemented(0x2ceb870);
}

// XP2 pending 0x2ceb8d0
int32_t IPlayerDiplomacy::lGetFavorPerTurn(lua_State * L) {
    /* XP2 assembly
    0x2ceb8d0: push   rbp
    0x2ceb8d1: push   rbx
    0x2ceb8d2: sub    rsp,0x68
    0x2ceb8d6: mov    rbx,rdi
    0x2ceb8d9: mov    esi,0x1
    0x2ceb8de: mov    edx,0x1
    0x2ceb8e3: call   1efbfc0 <GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::GetInstance(lua_State*, int, bool)@plt>
    0x2ceb8e8: test   rax,rax
    0x2ceb8eb: je     2ceb937
    0x2ceb8ed: mov    rdi,rax
    0x2ceb8f0: call   1e68520 <GameCore::Player::Diplomacy::GetPlayer() const@plt>
    0x2ceb8f5: mov    rdi,rax
    0x2ceb8f8: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2ceb8fd: mov    edi,eax
    0x2ceb8ff: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x2ceb904: lea    rbp,[rsp+0x8]
    0x2ceb909: xor    edx,edx
    0x2ceb90b: mov    rdi,rbp
    0x2ceb90e: mov    rsi,rax
    0x2ceb911: call   1e14ff0 <GameCore::Player::Congress::GetDiplomaticFavorPerTurn(bool) const@plt>
    0x2ceb916: mov    rdi,rsp
    0x2ceb919: mov    rsi,rbp
    0x2ceb91c: call   1f54110 <GameAttribute::Value() const@plt>
    0x2ceb921: mov    rdi,rsp
    0x2ceb924: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2ceb929: mov    ebp,eax
    0x2ceb92b: lea    rdi,[rsp+0x8]
    0x2ceb930: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2ceb935: jmp    2ceb939
    0x2ceb937: xor    ebp,ebp
    0x2ceb939: mov    rdi,rbx
    0x2ceb93c: mov    esi,ebp
    0x2ceb93e: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2ceb943: mov    eax,0x1
    0x2ceb948: add    rsp,0x68
    0x2ceb94c: pop    rbx
    0x2ceb94d: pop    rbp
    0x2ceb94e: ret
    0x2ceb94f: mov    rbx,rax
    0x2ceb952: lea    rdi,[rsp+0x8]
    0x2ceb957: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2ceb95c: mov    rdi,rbx
    0x2ceb95f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ceb8d0);
}

// Linux XP2 RVA 0x2ceb970
IPlayerDiplomacy::IPlayerDiplomacy() = default;

// XP2 pending 0x2ceb990
int32_t IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State * L) {
    /* XP2 assembly
    0x2ceb990: mov    rsi,QWORD PTR [rip+0xe31c21]        # 3b1d5b8 <GameCore::Player::Diplomacy::CalcFavorPerTurnFromAlliances() const+0x106dcd8>
    0x2ceb997: xor    edx,edx
    0x2ceb999: jmp    1e5d7e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerDiplomacy, GameCore::Player::Diplomacy>::BasicLuaMethod<int>(lua_State*, int (GameCore::Player::Diplomacy::*)() const)@plt>
    */
    xp2::unimplemented(0x2ceb990);
}

} // namespace GameCore::Lua::XP2
