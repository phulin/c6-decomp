#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class OwnerUnit : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2340e40
    static const char * GetTypeName();
    // XP2 declaration 0x2340e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2340e70
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2340ed0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
public:
    // XP2 declaration 0x2430dc0
    // XP2 declaration 0x2430df0
    virtual ~OwnerUnit();
    // XP2 declaration 0x2461720
    OwnerUnit();
private:
    GameEffects::ModifierObjectReference m_Object;  // 0x58
};

} // namespace xp2::GameEffects::Collections
