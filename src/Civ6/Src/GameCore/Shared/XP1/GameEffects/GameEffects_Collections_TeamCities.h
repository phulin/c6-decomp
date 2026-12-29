#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class TeamCities final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnCityBuilt;
    GameCore::Message::Handle m_OnCityDestroyed;
public:
    // XP2 declaration 0x239fe30
    // XP2 declaration 0x239fea0
    virtual ~TeamCities();
    // XP2 declaration 0x239fec0
    static const char * GetTypeName();
    // XP2 declaration 0x239fed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239fee0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x23a00e0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x23a0220
    void OnCityBuiltOrDestroyed();
};

} // namespace GameEffects::Collections
