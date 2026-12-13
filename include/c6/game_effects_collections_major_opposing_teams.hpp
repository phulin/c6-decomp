#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::MajorOpposingTeams
namespace GameEffects::Collections {
class MajorOpposingTeams : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x245dee0
    MajorOpposingTeams();
    // XP2 declaration 0x2340060
    // XP2 declaration 0x2340100
    virtual ~MajorOpposingTeams();  // virtual slot 0
    // XP2 declaration 0x2340120
    static const char * GetTypeName();
    // XP2 declaration 0x2340130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2340160
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x2340280
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x2340480
    void OnPlayerRemovedFromOrAddedToGame(const GameCore::Player::Instance * player);
    GameCore::TeamTypes m_eTeam;  // offset 0x58
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;  // offset 0x60
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;  // offset 0x70
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;  // offset 0x80
};
}
#endif // XP2 scaffold
