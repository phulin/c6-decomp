#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::TeamPlayers
namespace GameEffects::Collections {
class TeamPlayers : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2466d90
    TeamPlayers();
    // XP2 declaration 0x2342b90
    // XP2 declaration 0x2342c30
    virtual ~TeamPlayers();  // virtual slot 0
    // XP2 declaration 0x2342c50
    static const char * GetTypeName();
    // XP2 declaration 0x2342c60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2342c70
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x2342d90
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x2342f30
    void OnPlayerRemovedFromOrAddedToGame();
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;  // offset 0x58
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;  // offset 0x68
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;  // offset 0x78
};
}
#endif // XP2 scaffold
