#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::PlayerUnitCombatResults
namespace GameEffects::Collections {
class PlayerUnitCombatResults : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x256fb30
    PlayerUnitCombatResults();
    // XP2 declaration 0x239fbd0
    // XP2 declaration 0x239fc30
    virtual ~PlayerUnitCombatResults();  // virtual slot 0
    // XP2 declaration 0x239fc50
    static const char * GetTypeName();
    // XP2 declaration 0x239fc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x239fc90
    virtual bool IsStreamingCollection() const;  // virtual slot 1
protected:
    // XP2 declaration 0x239fca0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x239fe20
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
    // XP2 declaration 0x239fd80
    void OnCombatOccurred(const GameCore::Combat::Results & results);
private:
    GameCore::PlayerTypes m_OwningPlayer;  // offset 0x58
    GameCore::Message::Handle m_OnCombatOccurredEventHandle;  // offset 0x60
};
}
#endif // XP2 scaffold
