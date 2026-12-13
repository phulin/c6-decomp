#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::AllTeams
namespace GameEffects::Collections {
class AllTeams : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x245a630
    AllTeams();
    // XP2 declaration 0x233ed60
    // XP2 declaration 0x233ee00
    virtual ~AllTeams();  // virtual slot 0
    // XP2 declaration 0x233ee20
    static const char * GetTypeName();
    // XP2 declaration 0x233ee30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x233ee40
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x233ef60
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x233f100
    void OnPlayerRemovedFromOrAddedToGame();
    GameCore::Message::Handle m_OnPlayerAddedToGameEventHandle;  // offset 0x58
    GameCore::Message::Handle m_OnPlayerRemovedFromGameEventHandle;  // offset 0x68
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;  // offset 0x78
};
}
#endif // XP2 scaffold
