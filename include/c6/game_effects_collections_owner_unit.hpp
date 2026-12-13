#pragma once

#if 0 // XP2 scaffold
// GameEffects::Collections::OwnerUnit
namespace GameEffects::Collections {
class OwnerUnit : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2430dc0
    // XP2 declaration 0x2430df0
    virtual ~OwnerUnit();  // virtual slot 0
    // XP2 declaration 0x2461720
    OwnerUnit();
    // XP2 declaration 0x2340e40
    static const char * GetTypeName();
    // XP2 declaration 0x2340e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2340e70
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);  // virtual slot 12
private:
    // XP2 declaration 0x2340ed0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);  // virtual slot 15
    GameEffects::ModifierObjectReference m_Object;  // offset 0x58
};
}
#endif // XP2 scaffold
