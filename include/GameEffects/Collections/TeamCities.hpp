#pragma once

#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"
#include "c6/modifiers/modifiers.hpp"

namespace GameEffects::Collections {

class TeamCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239fe30
    // XP2 declaration 0x239fea0
    virtual ~TeamCities();
    // XP2 declaration 0x239fec0
    static const char * GetTypeName();
    // XP2 declaration 0x239fed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239fee0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x23a00e0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x23a0220
    void OnCityBuiltOrDestroyed();
public:
    // XP2 declaration 0x25704c0
    TeamCities();
private:
    GameCore::Message::Handle m_OnCityBuilt;  // 0x58
    GameCore::Message::Handle m_OnCityDestroyed;  // 0x68
};

} // namespace GameEffects::Collections
