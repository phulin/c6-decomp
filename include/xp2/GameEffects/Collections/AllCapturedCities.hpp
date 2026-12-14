#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AllCapturedCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x233e560
    // XP2 declaration 0x233e5c0
    virtual ~AllCapturedCities();
    // XP2 declaration 0x233e5e0
    static const char * GetTypeName();
    // XP2 declaration 0x233e5f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x233e600
    virtual bool IsStreamingCollection() const;
protected:
    // XP2 declaration 0x233e610
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x233e620
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x233e6e0
    void OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
public:
    // XP2 declaration 0x24588e0
    AllCapturedCities();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConqueredEventHandle;  // 0x58
};

} // namespace xp2::GameEffects::Collections
