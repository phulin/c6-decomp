#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class PlayerUnits final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnUnitCreatedEventHandle;
    GameCore::Message::Handle m_OnUnitDestroyedEventHandle;
public:
    // XP2 declaration 0x2341fc0
    // XP2 declaration 0x2342030
    virtual ~PlayerUnits();
    // XP2 declaration 0x2342050
    static const char * GetTypeName();
    // XP2 declaration 0x2342060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2342070
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x23421b0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    void OnUnitCreatedOrDestroyed(const GameCore::Unit::Instance *);
};

} // namespace GameEffects::Collections
