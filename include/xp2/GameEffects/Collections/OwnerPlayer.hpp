#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class OwnerPlayer : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2340d20
    static const char * GetTypeName();
    // XP2 declaration 0x2340d30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2340d50
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2340db0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
public:
    // XP2 declaration 0x2430d70
    // XP2 declaration 0x2430da0
    virtual ~OwnerPlayer();
    // XP2 declaration 0x2460e90
    OwnerPlayer();
private:
    GameEffects::ModifierObjectReference m_Object;  // 0x58
};

} // namespace xp2::GameEffects::Collections
