#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class TeamCapitalCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x23425a0
    // XP2 declaration 0x2342610
    virtual ~TeamCapitalCities();
    // XP2 declaration 0x2342630
    static const char * GetTypeName();
    // XP2 declaration 0x2342640
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2342650
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2342830
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2342970
    void OnPlayerCapitalCityChanged();
    // XP2 declaration 0x2342980
    void OnPlayerRemovedFromGame();
public:
    // XP2 declaration 0x2465b10
    TeamCapitalCities();
private:
    xp2::Type<"GameCore::Message::Handle"> m_PlayerCapitalCityChangedEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_PlayerRemovedFromGameEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
