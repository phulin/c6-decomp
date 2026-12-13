#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::TeamUnits
namespace GameEffects::Collections {
class TeamUnits : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2467680
    TeamUnits();
    // XP2 declaration 0x2342f40
    // XP2 declaration 0x2342fb0
    virtual ~TeamUnits();  // virtual slot 0
    // XP2 declaration 0x2342fd0
    static const char * GetTypeName();
    // XP2 declaration 0x2342fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2342ff0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x23431f0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    // XP2 declaration 0x2343330
    void OnUnitCreatedOrDestroyed();
    GameCore::Message::Handle m_OnUnitCreatedEventHandle;  // offset 0x58
    GameCore::Message::Handle m_OnUnitDestroyedEventHandle;  // offset 0x68
};
}
#endif // XP2 scaffold
