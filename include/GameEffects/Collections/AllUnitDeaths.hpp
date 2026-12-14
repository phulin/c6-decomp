#pragma once

#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "c6/modifiers/modifiers.hpp"

namespace GameEffects::Collections {

class AllUnitDeaths : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x233f110
    // XP2 declaration 0x233f170
    virtual ~AllUnitDeaths();
    // XP2 declaration 0x233f190
    static const char * GetTypeName();
    // XP2 declaration 0x233f1a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x233f1b0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x233f290
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
public:
    // XP2 declaration 0x245afe0
    AllUnitDeaths();
private:
    GameCore::Message::Handle m_OnCombat;  // 0x58
};

} // namespace GameEffects::Collections
