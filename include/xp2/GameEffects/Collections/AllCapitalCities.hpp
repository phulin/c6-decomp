#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AllCapitalCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x233e120
    // XP2 declaration 0x233e190
    virtual ~AllCapitalCities();
    // XP2 declaration 0x233e1b0
    static const char * GetTypeName();
    // XP2 declaration 0x233e1c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x233e1d0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x233e400
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x233e540
    void OnPlayerCapitalCityChanged();
    // XP2 declaration 0x233e550
    void OnPlayerRemovedFromGame();
public:
    // XP2 declaration 0x2457d30
    AllCapitalCities();
private:
    xp2::Type<"GameCore::Message::Handle"> m_PlayerCapitalCityChangedEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_PlayerRemovedFromGameEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
