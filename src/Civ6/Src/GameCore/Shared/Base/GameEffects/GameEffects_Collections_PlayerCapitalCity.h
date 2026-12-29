#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class PlayerCapitalCity final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_CityDestroyedEventHandle;
    GameCore::Message::Handle m_PlayerCapitalCityChangedEventHandle;
public:
    // XP2 declaration 0x2340f60
    // XP2 declaration 0x2340fd0
    virtual ~PlayerCapitalCity();
    // XP2 declaration 0x2340ff0
    static const char * GetTypeName();
    // XP2 declaration 0x2341000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2341010
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2341150
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2341290
    void OnPlayerCapitalCityChanged(const GameCore::City::Instance * newCapital);
    // XP2 declaration 0x23412e0
    void OnCityDestroyed(const GameCore::City::Instance * city);
};

} // namespace GameEffects::Collections
