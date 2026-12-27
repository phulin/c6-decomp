#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"

namespace GameEffects::Collections {

class EmergencyCapitalCities final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_PlayerCapitalCityChangedEventHandle;
    GameCore::Message::Handle m_PlayerRemovedFromGameEventHandle;
public:
    // XP2 declaration 0x239b920
    static const char * GetTypeName();
    // XP2 declaration 0x239b930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x239b890
    // XP2 declaration 0x239b900
    virtual ~EmergencyCapitalCities();
protected:
    // XP2 declaration 0x239b940
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239bae0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239bc20
    void OnPlayerCapitalCityChanged();
    // XP2 declaration 0x239bc30
    void OnPlayerRemovedFromGame();
};

} // namespace GameEffects::Collections
