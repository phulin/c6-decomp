#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::OwnerPlayer
namespace GameEffects::Collections {
class OwnerPlayer : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2430d70
    // XP2 declaration 0x2430da0
    virtual ~OwnerPlayer();  // virtual slot 0
    // XP2 declaration 0x2460e90
    OwnerPlayer();
    // XP2 declaration 0x2340d20
    static const char * GetTypeName();
    // XP2 declaration 0x2340d30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2340d50
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x2340db0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    GameEffects::ModifierObjectReference m_Object;  // offset 0x58
};
}
#endif // XP2 scaffold
