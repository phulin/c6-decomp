#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IPlayerVisibility.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cde770
void IPlayerVisibility::Register(lua_State* L) {
    detail::registerProtected(L, pRegister);
}

// Linux XP2 RVA 0x2cde780
int IPlayerVisibility::pRegister(lua_State* L) {
    detail::pushGlobalTable(L, "PlayersVisibility");
    for (int id = 0; id < 64; ++id) {
        Push(L, &IPlayer::GetPlayerReference(L, PlayerTypes(id)));
        lua_rawseti(L, -2, id);
    }
    return 0;
}

// Linux XP2 RVA 0x2cde820
void IPlayerVisibility::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "IsRevealed", lIsRevealed);
    GameCore::Lua::detail::setMethod(L, t, "IsVisible", lIsVisible);
    GameCore::Lua::detail::setMethod(L, t, "GetState", lGetState);
    GameCore::Lua::detail::setMethod(L, t, "ChangeVisibilityCount", lChangeVisibilityCount);
    GameCore::Lua::detail::setMethod(L, t, "GetVisibilityCount", lGetVisibilityCount);
    GameCore::Lua::detail::setMethod(L, t, "RevealAllPlots", lRevealAllPlots);
    GameCore::Lua::detail::setMethod(L, t, "AddOutgoingVisibility", lAddOutgoingVisibility);
    GameCore::Lua::detail::setMethod(L, t, "RemoveOutgoingVisibility", lRemoveOutgoingVisibility);
    GameCore::Lua::detail::setMethod(L, t, "GetNumRevealedHexes", lGetNumRevealedHexes);
}

// XP2 pending 0x2cde9c0
int32_t IPlayerVisibility::lIsRevealed(lua_State * L) {
    /* XP2 assembly
    0x2cde9c0: push   rbp
    0x2cde9c1: push   r14
    0x2cde9c3: push   rbx
    0x2cde9c4: sub    rsp,0x10
    0x2cde9c8: mov    r14,rdi
    0x2cde9cb: mov    esi,0x1
    0x2cde9d0: mov    edx,0x1
    0x2cde9d5: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cde9da: mov    edi,DWORD PTR [rax]
    0x2cde9dc: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cde9e1: mov    rbx,rax
    0x2cde9e4: test   rbx,rbx
    0x2cde9e7: je     2cdea38
    0x2cde9e9: lea    rsi,[rsp+0x8]
    0x2cde9ee: xor    ebp,ebp
    0x2cde9f0: lea    r8,[rsp+0xc]
    0x2cde9f5: mov    edx,0x2
    0x2cde9fa: xor    ecx,ecx
    0x2cde9fc: mov    rdi,r14
    0x2cde9ff: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cdea04: test   al,al
    0x2cdea06: je     2cdea3a
    0x2cdea08: mov    esi,DWORD PTR [rsp+0x8]
    0x2cdea0c: mov    rdi,rbx
    0x2cdea0f: call   1e70770 <GameCore::Map::Player::Visibility::Instance::IsValid(unsigned int) const@plt>
    0x2cdea14: xor    esi,esi
    0x2cdea16: test   al,al
    0x2cdea18: je     2cdea29
    0x2cdea1a: mov    esi,DWORD PTR [rsp+0x8]
    0x2cdea1e: mov    rdi,rbx
    0x2cdea21: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2cdea26: movzx  esi,al
    0x2cdea29: mov    rdi,r14
    0x2cdea2c: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdea31: mov    ebp,0x1
    0x2cdea36: jmp    2cdea3a
    0x2cdea38: xor    ebp,ebp
    0x2cdea3a: mov    eax,ebp
    0x2cdea3c: add    rsp,0x10
    0x2cdea40: pop    rbx
    0x2cdea41: pop    r14
    0x2cdea43: pop    rbp
    0x2cdea44: ret
    */
    xp2::unimplemented(0x2cde9c0);
}

// XP2 pending 0x2cdea50
int32_t IPlayerVisibility::lIsVisible(lua_State * L) {
    /* XP2 assembly
    0x2cdea50: push   rbp
    0x2cdea51: push   r14
    0x2cdea53: push   rbx
    0x2cdea54: sub    rsp,0x10
    0x2cdea58: mov    r14,rdi
    0x2cdea5b: mov    esi,0x1
    0x2cdea60: mov    edx,0x1
    0x2cdea65: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdea6a: mov    edi,DWORD PTR [rax]
    0x2cdea6c: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdea71: mov    rbx,rax
    0x2cdea74: test   rbx,rbx
    0x2cdea77: je     2cdeac8
    0x2cdea79: lea    rsi,[rsp+0x8]
    0x2cdea7e: xor    ebp,ebp
    0x2cdea80: lea    r8,[rsp+0xc]
    0x2cdea85: mov    edx,0x2
    0x2cdea8a: xor    ecx,ecx
    0x2cdea8c: mov    rdi,r14
    0x2cdea8f: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cdea94: test   al,al
    0x2cdea96: je     2cdeaca
    0x2cdea98: mov    esi,DWORD PTR [rsp+0x8]
    0x2cdea9c: mov    rdi,rbx
    0x2cdea9f: call   1e70770 <GameCore::Map::Player::Visibility::Instance::IsValid(unsigned int) const@plt>
    0x2cdeaa4: xor    esi,esi
    0x2cdeaa6: test   al,al
    0x2cdeaa8: je     2cdeab9
    0x2cdeaaa: mov    esi,DWORD PTR [rsp+0x8]
    0x2cdeaae: mov    rdi,rbx
    0x2cdeab1: call   1e6db60 <GameCore::Map::Player::Visibility::Instance::IsVisible(unsigned int) const@plt>
    0x2cdeab6: movzx  esi,al
    0x2cdeab9: mov    rdi,r14
    0x2cdeabc: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdeac1: mov    ebp,0x1
    0x2cdeac6: jmp    2cdeaca
    0x2cdeac8: xor    ebp,ebp
    0x2cdeaca: mov    eax,ebp
    0x2cdeacc: add    rsp,0x10
    0x2cdead0: pop    rbx
    0x2cdead1: pop    r14
    0x2cdead3: pop    rbp
    0x2cdead4: ret
    */
    xp2::unimplemented(0x2cdea50);
}

// XP2 pending 0x2cdeae0
int32_t IPlayerVisibility::lGetState(lua_State * L) {
    /* XP2 assembly
    0x2cdeae0: push   r15
    0x2cdeae2: push   r14
    0x2cdeae4: push   rbx
    0x2cdeae5: sub    rsp,0x10
    0x2cdeae9: mov    rbx,rdi
    0x2cdeaec: mov    esi,0x1
    0x2cdeaf1: mov    edx,0x1
    0x2cdeaf6: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdeafb: mov    edi,DWORD PTR [rax]
    0x2cdeafd: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdeb02: mov    r14,rax
    0x2cdeb05: test   r14,r14
    0x2cdeb08: je     2cdeb63
    0x2cdeb0a: lea    r15,[rsp+0x8]
    0x2cdeb0f: mov    rdi,r15
    0x2cdeb12: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2cdeb17: mov    edx,0x2
    0x2cdeb1c: xor    ecx,ecx
    0x2cdeb1e: xor    r8d,r8d
    0x2cdeb21: mov    rdi,rbx
    0x2cdeb24: mov    rsi,r15
    0x2cdeb27: call   1e51eb0 <GameCore::Lua::Utility::GetPlotLocation(lua_State*, GameCore::PlotCoord*, int, int, int*)@plt>
    0x2cdeb2c: test   al,al
    0x2cdeb2e: je     2cdeb63
    0x2cdeb30: lea    rdi,[rsp+0x8]
    0x2cdeb35: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2cdeb3a: test   al,al
    0x2cdeb3c: je     2cdeb63
    0x2cdeb3e: lea    rsi,[rsp+0x8]
    0x2cdeb43: mov    rdi,r14
    0x2cdeb46: call   1e75250 <GameCore::Map::Player::Visibility::Instance::IsValid(GameCore::PlotCoord const&) const@plt>
    0x2cdeb4b: test   al,al
    0x2cdeb4d: je     2cdeb63
    0x2cdeb4f: lea    rsi,[rsp+0x8]
    0x2cdeb54: mov    rdi,r14
    0x2cdeb57: call   1e1bc70 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::PlotCoord const&) const@plt>
    0x2cdeb5c: mov    rdi,rbx
    0x2cdeb5f: mov    esi,eax
    0x2cdeb61: jmp    2cdeb68
    0x2cdeb63: xor    esi,esi
    0x2cdeb65: mov    rdi,rbx
    0x2cdeb68: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdeb6d: mov    eax,0x1
    0x2cdeb72: add    rsp,0x10
    0x2cdeb76: pop    rbx
    0x2cdeb77: pop    r14
    0x2cdeb79: pop    r15
    0x2cdeb7b: ret
    */
    xp2::unimplemented(0x2cdeae0);
}

// XP2 pending 0x2cdeb80
int32_t IPlayerVisibility::lChangeVisibilityCount(lua_State * L) {
    /* XP2 assembly
    0x2cdeb80: push   rbp
    0x2cdeb81: push   r15
    0x2cdeb83: push   r14
    0x2cdeb85: push   r12
    0x2cdeb87: push   rbx
    0x2cdeb88: sub    rsp,0x10
    0x2cdeb8c: mov    rbx,rdi
    0x2cdeb8f: mov    esi,0x1
    0x2cdeb94: mov    edx,0x1
    0x2cdeb99: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdeb9e: mov    edi,DWORD PTR [rax]
    0x2cdeba0: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdeba5: mov    r14,rax
    0x2cdeba8: test   r14,r14
    0x2cdebab: je     2cdec23
    0x2cdebad: lea    rsi,[rsp+0x4]
    0x2cdebb2: mov    r8,rsp
    0x2cdebb5: mov    edx,0x2
    0x2cdebba: mov    ecx,0x1
    0x2cdebbf: mov    rdi,rbx
    0x2cdebc2: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cdebc7: test   al,al
    0x2cdebc9: je     2cdec23
    0x2cdebcb: mov    esi,DWORD PTR [rsp]
    0x2cdebce: mov    rdi,rbx
    0x2cdebd1: call   1edda40 <lua_tointeger(lua_State*, int)@plt>
    0x2cdebd6: mov    r15d,eax
    0x2cdebd9: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2cdebde: mov    r12,rax
    0x2cdebe1: mov    rdi,r14
    0x2cdebe4: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cdebe9: mov    ebp,eax
    0x2cdebeb: mov    ebx,DWORD PTR [rsp+0x4]
    0x2cdebef: lea    r14,[rsp+0x8]
    0x2cdebf4: mov    rdi,r14
    0x2cdebf7: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2cdebfc: mov    r8d,0xffffffff
    0x2cdec02: mov    r9d,0x0
    0x2cdec08: mov    rdi,r12
    0x2cdec0b: mov    esi,ebp
    0x2cdec0d: mov    edx,ebx
    0x2cdec0f: mov    ecx,r15d
    0x2cdec12: push   r14
    0x2cdec14: push   0x1
    0x2cdec16: push   0xffffffffffffffff
    0x2cdec18: push   0x0
    0x2cdec1a: call   1eb4310 <GameCore::Map::Player::Visibility::Manager::ChangeVisibilityCount(GameCore::PlayerTypes, int, int, GameCore::HiddenVisibilityTypes, bool, bool, int, int, GameCore::Player::ComponentID)@plt>
    0x2cdec1f: add    rsp,0x20
    0x2cdec23: xor    eax,eax
    0x2cdec25: add    rsp,0x10
    0x2cdec29: pop    rbx
    0x2cdec2a: pop    r12
    0x2cdec2c: pop    r14
    0x2cdec2e: pop    r15
    0x2cdec30: pop    rbp
    0x2cdec31: ret
    */
    xp2::unimplemented(0x2cdeb80);
}

// XP2 pending 0x2cdec40
int32_t IPlayerVisibility::lGetVisibilityCount(lua_State * L) {
    /* XP2 assembly
    0x2cdec40: push   rbp
    0x2cdec41: push   r14
    0x2cdec43: push   rbx
    0x2cdec44: sub    rsp,0x10
    0x2cdec48: mov    r14,rdi
    0x2cdec4b: mov    esi,0x1
    0x2cdec50: mov    edx,0x1
    0x2cdec55: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdec5a: mov    edi,DWORD PTR [rax]
    0x2cdec5c: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdec61: mov    rbx,rax
    0x2cdec64: test   rbx,rbx
    0x2cdec67: je     2cdecb8
    0x2cdec69: lea    rsi,[rsp+0x8]
    0x2cdec6e: xor    ebp,ebp
    0x2cdec70: lea    r8,[rsp+0xc]
    0x2cdec75: mov    edx,0x2
    0x2cdec7a: xor    ecx,ecx
    0x2cdec7c: mov    rdi,r14
    0x2cdec7f: call   1e48550 <GameCore::Lua::Utility::GetPlotIndex(lua_State*, int*, int, int, int*)@plt>
    0x2cdec84: test   al,al
    0x2cdec86: je     2cdecba
    0x2cdec88: mov    esi,DWORD PTR [rsp+0x8]
    0x2cdec8c: mov    rdi,rbx
    0x2cdec8f: call   1e70770 <GameCore::Map::Player::Visibility::Instance::IsValid(unsigned int) const@plt>
    0x2cdec94: xor    esi,esi
    0x2cdec96: test   al,al
    0x2cdec98: je     2cdeca9
    0x2cdec9a: mov    esi,DWORD PTR [rsp+0x8]
    0x2cdec9e: mov    rdi,rbx
    0x2cdeca1: call   1ec1d60 <GameCore::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int) const@plt>
    0x2cdeca6: movsx  esi,ax
    0x2cdeca9: mov    rdi,r14
    0x2cdecac: call   1f7e260 <lua_pushinteger(lua_State*, int)@plt>
    0x2cdecb1: mov    ebp,0x1
    0x2cdecb6: jmp    2cdecba
    0x2cdecb8: xor    ebp,ebp
    0x2cdecba: mov    eax,ebp
    0x2cdecbc: add    rsp,0x10
    0x2cdecc0: pop    rbx
    0x2cdecc1: pop    r14
    0x2cdecc3: pop    rbp
    0x2cdecc4: ret
    */
    xp2::unimplemented(0x2cdec40);
}

// XP2 pending 0x2cdecd0
int32_t IPlayerVisibility::lRevealAllPlots(lua_State * L) {
    /* XP2 assembly
    0x2cdecd0: push   r14
    0x2cdecd2: push   rbx
    0x2cdecd3: push   rax
    0x2cdecd4: mov    esi,0x1
    0x2cdecd9: mov    edx,0x1
    0x2cdecde: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdece3: mov    edi,DWORD PTR [rax]
    0x2cdece5: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdecea: mov    rbx,rax
    0x2cdeced: test   rbx,rbx
    0x2cdecf0: je     2cded19
    0x2cdecf2: mov    rdi,rbx
    0x2cdecf5: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cdecfa: cmp    eax,0xffffffff
    0x2cdecfd: je     2cded19
    0x2cdecff: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2cded04: mov    r14,rax
    0x2cded07: mov    rdi,rbx
    0x2cded0a: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cded0f: mov    rdi,r14
    0x2cded12: mov    esi,eax
    0x2cded14: call   1ef8dc0 <GameCore::Map::Player::Visibility::Manager::RevealAllPlots(GameCore::PlayerTypes)@plt>
    0x2cded19: xor    eax,eax
    0x2cded1b: add    rsp,0x8
    0x2cded1f: pop    rbx
    0x2cded20: pop    r14
    0x2cded22: ret
    */
    xp2::unimplemented(0x2cdecd0);
}

// XP2 pending 0x2cded30
int32_t IPlayerVisibility::lAddOutgoingVisibility(lua_State * L) {
    /* XP2 assembly
    0x2cded30: push   rbp
    0x2cded31: push   r15
    0x2cded33: push   r14
    0x2cded35: push   rbx
    0x2cded36: push   rax
    0x2cded37: mov    r14,rdi
    0x2cded3a: mov    esi,0x1
    0x2cded3f: mov    edx,0x1
    0x2cded44: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cded49: mov    edi,DWORD PTR [rax]
    0x2cded4b: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cded50: mov    rbx,rax
    0x2cded53: xor    ebp,ebp
    0x2cded55: test   rbx,rbx
    0x2cded58: je     2cded9d
    0x2cded5a: mov    rdi,rbx
    0x2cded5d: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cded62: cmp    eax,0xffffffff
    0x2cded65: je     2cded9d
    0x2cded67: mov    esi,0x2
    0x2cded6c: mov    rdi,r14
    0x2cded6f: call   1f2a750 <GameCore::Lua::Utility::GetPlayerID(lua_State*, int)@plt>
    0x2cded74: mov    r15d,eax
    0x2cded77: cmp    r15d,0xffffffff
    0x2cded7b: je     2cded9d
    0x2cded7d: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2cded82: mov    rbp,rax
    0x2cded85: mov    rdi,rbx
    0x2cded88: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cded8d: mov    rdi,rbp
    0x2cded90: mov    esi,eax
    0x2cded92: mov    edx,r15d
    0x2cded95: call   1f455a0 <GameCore::Map::Player::Visibility::Manager::AddOutgoingVisibility(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2cded9a: movzx  ebp,al
    0x2cded9d: mov    rdi,r14
    0x2cdeda0: mov    esi,ebp
    0x2cdeda2: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdeda7: mov    eax,0x1
    0x2cdedac: add    rsp,0x8
    0x2cdedb0: pop    rbx
    0x2cdedb1: pop    r14
    0x2cdedb3: pop    r15
    0x2cdedb5: pop    rbp
    0x2cdedb6: ret
    */
    xp2::unimplemented(0x2cded30);
}

// XP2 pending 0x2cdedc0
int32_t IPlayerVisibility::lRemoveOutgoingVisibility(lua_State * L) {
    /* XP2 assembly
    0x2cdedc0: push   rbp
    0x2cdedc1: push   r15
    0x2cdedc3: push   r14
    0x2cdedc5: push   rbx
    0x2cdedc6: push   rax
    0x2cdedc7: mov    r14,rdi
    0x2cdedca: mov    esi,0x1
    0x2cdedcf: mov    edx,0x1
    0x2cdedd4: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdedd9: mov    edi,DWORD PTR [rax]
    0x2cdeddb: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdede0: mov    rbx,rax
    0x2cdede3: xor    ebp,ebp
    0x2cdede5: test   rbx,rbx
    0x2cdede8: je     2cdee2d
    0x2cdedea: mov    rdi,rbx
    0x2cdeded: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cdedf2: cmp    eax,0xffffffff
    0x2cdedf5: je     2cdee2d
    0x2cdedf7: mov    esi,0x2
    0x2cdedfc: mov    rdi,r14
    0x2cdedff: call   1f2a750 <GameCore::Lua::Utility::GetPlayerID(lua_State*, int)@plt>
    0x2cdee04: mov    r15d,eax
    0x2cdee07: cmp    r15d,0xffffffff
    0x2cdee0b: je     2cdee2d
    0x2cdee0d: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2cdee12: mov    rbp,rax
    0x2cdee15: mov    rdi,rbx
    0x2cdee18: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cdee1d: mov    rdi,rbp
    0x2cdee20: mov    esi,eax
    0x2cdee22: mov    edx,r15d
    0x2cdee25: call   1e99c50 <GameCore::Map::Player::Visibility::Manager::RemoveOutgoingVisibility(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2cdee2a: movzx  ebp,al
    0x2cdee2d: mov    rdi,r14
    0x2cdee30: mov    esi,ebp
    0x2cdee32: call   1f79bd0 <lua_pushboolean(lua_State*, int)@plt>
    0x2cdee37: mov    eax,0x1
    0x2cdee3c: add    rsp,0x8
    0x2cdee40: pop    rbx
    0x2cdee41: pop    r14
    0x2cdee43: pop    r15
    0x2cdee45: pop    rbp
    0x2cdee46: ret
    */
    xp2::unimplemented(0x2cdedc0);
}

// XP2 pending 0x2cdee50
int32_t IPlayerVisibility::lGetNumRevealedHexes(lua_State * L) {
    /* XP2 assembly
    0x2cdee50: push   r15
    0x2cdee52: push   r14
    0x2cdee54: push   rbx
    0x2cdee55: mov    r14,rdi
    0x2cdee58: mov    esi,0x1
    0x2cdee5d: mov    edx,0x1
    0x2cdee62: call   1fb1950 <GameCore::Lua::ScopedInstance<GameCore::Lua::IPlayerVisibility, GameCore::Lua::PlayerReference>::GetInstance(lua_State*, int, bool)@plt>
    0x2cdee67: mov    edi,DWORD PTR [rax]
    0x2cdee69: call   2cdeee0 <GameCore::Lua::GetVisibilityInstance(GameCore::PlayerTypes)>
    0x2cdee6e: mov    rbx,rax
    0x2cdee71: xorps  xmm0,xmm0
    0x2cdee74: test   rbx,rbx
    0x2cdee77: je     2cdeeb5
    0x2cdee79: mov    rdi,rbx
    0x2cdee7c: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cdee81: xorps  xmm0,xmm0
    0x2cdee84: cmp    eax,0xffffffff
    0x2cdee87: je     2cdeeb5
    0x2cdee89: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2cdee8e: mov    r15,rax
    0x2cdee91: mov    rdi,rbx
    0x2cdee94: call   1e79e80 <GameCore::Map::Player::Visibility::Instance::GetPlayerID() const@plt>
    0x2cdee99: mov    rdi,r15
    0x2cdee9c: mov    esi,eax
    0x2cdee9e: call   1e2dad0 <GameCore::Map::Player::Visibility::Manager::EditVisibility(GameCore::PlayerTypes)@plt>
    0x2cdeea3: mov    rdi,rax
    0x2cdeea6: call   1eb94d0 <GameCore::Map::Player::Visibility::Instance::GetNumRevealedHexes()@plt>
    0x2cdeeab: mov    eax,eax
    0x2cdeead: xorps  xmm0,xmm0
    0x2cdeeb0: cvtsi2sd xmm0,rax
    0x2cdeeb5: mov    rdi,r14
    0x2cdeeb8: call   1e24050 <lua_pushnumber(lua_State*, double)@plt>
    0x2cdeebd: mov    eax,0x1
    0x2cdeec2: pop    rbx
    0x2cdeec3: pop    r14
    0x2cdeec5: pop    r15
    0x2cdeec7: ret
    */
    xp2::unimplemented(0x2cdee50);
}

} // namespace GameCore::Lua
