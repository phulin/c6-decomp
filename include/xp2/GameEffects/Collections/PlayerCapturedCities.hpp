#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class PlayerCapturedCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239e6d0
    // XP2 declaration 0x239e770
    virtual ~PlayerCapturedCities();
    // XP2 declaration 0x239e790
    static const char * GetTypeName();
    // XP2 declaration 0x239e7a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x239e7b0
    virtual bool IsStreamingCollection() const;
protected:
    // XP2 declaration 0x239e7c0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239e7d0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239e9f0
    void OnCityConquered(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
    // XP2 declaration 0x239ea70
    void OnCityOccupied(GameCore::PlayerTypes ePlayer, const GameCore::City::Instance * pCity);
public:
    // XP2 declaration 0x256c2d0
    PlayerCapturedCities();
private:
    GameCore::PlayerTypes m_PlayerId;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConqueredEventHandle;  // 0x60
    xp2::Type<"GameCore::Message::Handle"> m_OnCityOccupiedEventHandle;  // 0x70
    xp2::Type<"GameCore::Message::Handle"> m_OnLastCityOccupiedEventHandle;  // 0x80
};

} // namespace xp2::GameEffects::Collections
