#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class TeamCapturedCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2342990
    // XP2 declaration 0x23429f0
    virtual ~TeamCapturedCities();
    // XP2 declaration 0x2342a10
    static const char * GetTypeName();
    // XP2 declaration 0x2342a20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2342a30
    virtual bool IsStreamingCollection() const;
private:
    // XP2 declaration 0x2342a40
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2342b00
    void OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
protected:
    // XP2 declaration 0x2342b80
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
public:
    // XP2 declaration 0x24663e0
    TeamCapturedCities();
private:
    GameCore::TeamTypes m_TeamId;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConqueredEventHandle;  // 0x60
};

} // namespace xp2::GameEffects::Collections
