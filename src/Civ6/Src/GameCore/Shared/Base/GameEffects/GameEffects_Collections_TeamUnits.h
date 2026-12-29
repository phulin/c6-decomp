#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class TeamUnits final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnUnitCreatedEventHandle;
    GameCore::Message::Handle m_OnUnitDestroyedEventHandle;
public:
    // XP2 declaration 0x2342f40
    // XP2 declaration 0x2342fb0
    virtual ~TeamUnits();
    // XP2 declaration 0x2342fd0
    static const char * GetTypeName();
    // XP2 declaration 0x2342fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2342ff0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x23431f0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2343330
    void OnUnitCreatedOrDestroyed();
};

} // namespace GameEffects::Collections
