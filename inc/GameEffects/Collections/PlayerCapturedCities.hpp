#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"

namespace GameEffects::Collections {

class PlayerCapturedCities final : public GameEffects::Collections::SimpleCollection {
    GameCore::PlayerTypes m_PlayerId;
    GameCore::Message::Handle m_OnCityConqueredEventHandle;
    GameCore::Message::Handle m_OnCityOccupiedEventHandle;
    GameCore::Message::Handle m_OnLastCityOccupiedEventHandle;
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
};

} // namespace GameEffects::Collections
