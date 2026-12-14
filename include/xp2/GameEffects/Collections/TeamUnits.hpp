#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class TeamUnits : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2342f40
    // XP2 declaration 0x2342fb0
    virtual ~TeamUnits();
    // XP2 declaration 0x2342fd0
    static const char * GetTypeName();
    // XP2 declaration 0x2342fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2342ff0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x23431f0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2343330
    void OnUnitCreatedOrDestroyed();
public:
    // XP2 declaration 0x2467680
    TeamUnits();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreatedEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDestroyedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
