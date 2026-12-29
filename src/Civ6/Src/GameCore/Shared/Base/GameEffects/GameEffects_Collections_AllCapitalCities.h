#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class AllCapitalCities final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_PlayerCapitalCityChangedEventHandle;
    GameCore::Message::Handle m_PlayerRemovedFromGameEventHandle;
public:
    // XP2 declaration 0x233e1b0
    static const char * GetTypeName();
    // XP2 declaration 0x233e1c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x233e120
    // XP2 declaration 0x233e190
    virtual ~AllCapitalCities();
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
};

} // namespace GameEffects::Collections
