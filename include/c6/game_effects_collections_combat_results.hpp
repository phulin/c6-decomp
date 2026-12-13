#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::CombatResults
namespace GameEffects::Collections {
class CombatResults : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x245cd00
    CombatResults();
    // XP2 declaration 0x233fa50
    // XP2 declaration 0x233fab0
    virtual ~CombatResults();  // virtual slot 0
    // XP2 declaration 0x233fad0
    static const char * GetTypeName();
    // XP2 declaration 0x233fae0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x233fb10
    virtual bool IsStreamingCollection() const;  // virtual slot 1
protected:
    // XP2 declaration 0x233fb20
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x233fbd0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
    // XP2 declaration 0x233fbe0
    void OnCombatOccurred(const GameCore::Combat::Results & results);
private:
    GameCore::Message::Handle m_OnCombatOccurredEventHandle;  // offset 0x58
};
}
#endif // XP2 scaffold
