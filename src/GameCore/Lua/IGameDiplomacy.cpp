#include "GameCore/Game/DiplomaticRelations.hpp"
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

// Linux XP2 RVA 0x2cb79b0
int32_t IGameDiplomacy::lSetAlliesShareVisFlag(lua_State* L) {
    return BasicLuaMethod(L, &Game::DiplomaticRelations::SetAlliesShareVisFlag);
}

// Linux XP2 RVA 0x2cb55b0
const char* IGameDiplomacy::GetTypeName() { return "GameDiplomacy"; }

// Linux XP2 RVA 0x2cb7940
void IGameDiplomacy::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
