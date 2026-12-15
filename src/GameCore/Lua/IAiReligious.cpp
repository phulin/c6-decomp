#include "GameCore/AI/Religious.hpp"
#include "GameCore/Lua/IAiReligious.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca0310
void IAiReligious::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "SetFavoredReligion", lSetFavoredReligion);
}

// XP2 pending 0x2ca0360
int32_t IAiReligious::lSetFavoredReligion(lua_State * L) {
    /* XP2 assembly
    0x2ca0360: mov    rsi,QWORD PTR [rip+0xe7d1b9]        # 3b1d520 <GameCore::AI::Religious::SetFavoredReligion(GameCore::ReligionTypes)+0xe7d140>
    0x2ca0367: xor    edx,edx
    0x2ca0369: jmp    1f0bf80 <int GameCore::Lua::MethodWrapper<GameCore::Lua::IAiReligious, GameCore::AI::Religious>::BasicLuaMethod<GameCore::ReligionTypes>(lua_State*, void (GameCore::AI::Religious::*)(GameCore::ReligionTypes))@plt>
    */
    xp2::unimplemented(0x2ca0360);
}

// Linux XP2 RVA 0x2ca0350
void IAiReligious::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca04f0
const char* IAiReligious::GetTypeName() { return "AiReligious"; }

} // namespace GameCore::Lua
