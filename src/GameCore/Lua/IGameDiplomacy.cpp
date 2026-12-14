#include "GameCore/Lua/IGameDiplomacy.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb78d0
void IGameDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) ms_pkInitializer = std::make_shared<IGameDiplomacy>();
}

// Linux XP2 RVA 0x2cb7950
void IGameDiplomacy::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "SetAlliesShareVisFlag", lSetAlliesShareVisFlag);
}

// Linux XP2 RVA 0x2cb7990
IGameDiplomacy::IGameDiplomacy() = default;

// XP2 pending 0x2cb79b0
int32_t IGameDiplomacy::lSetAlliesShareVisFlag(lua_State * L) {
    /* XP2 assembly
    0x2cb79b0: mov    rsi,QWORD PTR [rip+0xe54749]        # 3b0c100 <GameCore::Game::DiplomaticRelations::SetAlliesShareVisFlag(bool)+0xe546e0>
    0x2cb79b7: xor    edx,edx
    0x2cb79b9: jmp    1f2b1e0 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IGameDiplomacy, GameCore::Game::DiplomaticRelations>::BasicLuaMethod<bool>(lua_State*, void (GameCore::Game::DiplomaticRelations::*)(bool))@plt>
    */
    xp2::unimplemented(0x2cb79b0);
}

} // namespace GameCore::Lua
