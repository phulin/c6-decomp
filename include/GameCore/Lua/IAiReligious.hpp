#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::AI { struct Religious; }

namespace GameCore::Lua {

class IAiReligious : public GameCore::Lua::ScopedInstance<GameCore::Lua::IAiReligious, GameCore::AI::Religious> {
public:
    static void PushMethods(lua_State * L, int t);
    static void HandleMissingInstance(lua_State* L);
protected:
    // XP2 declaration 0x2ca0360
    static int32_t lSetFavoredReligion(lua_State * L);
public:
    static const char* GetTypeName();
};

} // namespace GameCore::Lua
