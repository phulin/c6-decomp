#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::MajorTeams
namespace GameEffects::Collections {
class MajorTeams : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x245fd10
    MajorTeams();
    // XP2 declaration 0x2340850
    // XP2 declaration 0x23408f0
    virtual ~MajorTeams();  // virtual slot 0
    // XP2 declaration 0x2340910
    static const char * GetTypeName();
    // XP2 declaration 0x2340920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2340930
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x2340a40
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x2340be0
    void OnPlayerRemovedFromOrAddedToGame(const GameCore::Player::Instance * player);
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;  // offset 0x58
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;  // offset 0x68
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;  // offset 0x78
};
}
#endif // XP2 scaffold
