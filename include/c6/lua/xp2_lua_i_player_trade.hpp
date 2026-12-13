#pragma once

#if 0 // XP2 scaffold
// GameCore::Lua::XP2::IPlayerTrade
namespace GameCore::Lua::XP2 {
class IPlayerTrade : public GameCore::Lua::IPlayerTrade {
public:
    // XP2 declaration 0x2cebd10
    IPlayerTrade();
    // XP2 declaration 0x2cebc60
    static void Register(lua_State * L);
    // XP2 declaration 0x2cebcd0
    virtual void PushMethods(lua_State * L, int t);  // virtual slot 0
protected:
    // XP2 declaration 0x2cebd30
    static int32 lCalcFavorPerTurnFromTradePartners(lua_State * L);
};
}
#endif // XP2 scaffold
