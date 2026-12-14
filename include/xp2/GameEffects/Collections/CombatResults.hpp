#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class CombatResults : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x233fa50
    // XP2 declaration 0x233fab0
    virtual ~CombatResults();
    // XP2 declaration 0x233fad0
    static const char * GetTypeName();
    // XP2 declaration 0x233fae0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x233fb10
    virtual bool IsStreamingCollection() const;
protected:
    // XP2 declaration 0x233fb20
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x233fbd0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
    // XP2 declaration 0x233fbe0
    void OnCombatOccurred(const GameCore::Combat::Results & results);
public:
    // XP2 declaration 0x245cd00
    CombatResults();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCombatOccurredEventHandle;  // 0x58
};

} // namespace xp2::GameEffects::Collections
