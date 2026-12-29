#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class AllUnits final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnUnitCreatedEventHandle;
    GameCore::Message::Handle m_OnUnitDestroyedEventHandle;
public:
    // XP2 declaration 0x233f340
    // XP2 declaration 0x233f3b0
    virtual ~AllUnits();
    // XP2 declaration 0x233f3d0
    static const char * GetTypeName();
    // XP2 declaration 0x233f3e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x233f3f0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x233f670
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
};

} // namespace GameEffects::Collections
