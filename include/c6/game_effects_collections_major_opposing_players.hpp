#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::MajorOpposingPlayers
namespace GameEffects::Collections {
class MajorOpposingPlayers : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x245d5d0
    MajorOpposingPlayers();
    // XP2 declaration 0x233fc50
    // XP2 declaration 0x233fcf0
    virtual ~MajorOpposingPlayers();  // virtual slot 0
    // XP2 declaration 0x233fd10
    static const char * GetTypeName();
    // XP2 declaration 0x233fd20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x233fd50
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x233fe40
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    GameCore::TeamTypes m_eTeam;  // offset 0x58
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;  // offset 0x60
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;  // offset 0x70
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;  // offset 0x80
};
}
#endif // XP2 scaffold
