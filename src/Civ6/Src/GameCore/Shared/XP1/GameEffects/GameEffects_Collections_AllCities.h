#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class AllCities final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnCityBuilt;
    GameCore::Message::Handle m_OnCityDestroyed;
public:
    // XP2 declaration 0x2398b60
    // XP2 declaration 0x2398bd0
    virtual ~AllCities();
    // XP2 declaration 0x2398bf0
    static const char * GetTypeName();
    // XP2 declaration 0x2398c00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2398c10
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2398d60
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
