#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class TeamCapitalCities final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_PlayerCapitalCityChangedEventHandle;
    GameCore::Message::Handle m_PlayerRemovedFromGameEventHandle;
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
};

} // namespace GameEffects::Collections
