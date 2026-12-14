#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class PlayerUnitCombatResults : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239fbd0
    // XP2 declaration 0x239fc30
    virtual ~PlayerUnitCombatResults();
    // XP2 declaration 0x239fc50
    static const char * GetTypeName();
    // XP2 declaration 0x239fc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x239fc90
    virtual bool IsStreamingCollection() const;
protected:
    // XP2 declaration 0x239fca0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239fd80
    void OnCombatOccurred(const GameCore::Combat::Results & results);
    // XP2 declaration 0x239fe20
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
public:
    // XP2 declaration 0x256fb30
    PlayerUnitCombatResults();
private:
    GameCore::PlayerTypes m_OwningPlayer;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnCombatOccurredEventHandle;  // 0x60
};

} // namespace xp2::GameEffects::Collections
