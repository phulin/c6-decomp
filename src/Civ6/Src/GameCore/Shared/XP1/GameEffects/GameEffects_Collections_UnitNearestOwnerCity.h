#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class UnitNearestOwnerCity final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnCityBuiltEventHandle;
    GameCore::Message::Handle m_OnCityDestroyedEventHandle;
public:
    // XP2 declaration 0x23a0660
    // XP2 declaration 0x23a06d0
    virtual ~UnitNearestOwnerCity();
    // XP2 declaration 0x23a0640
    static const char * GetTypeName();
    // XP2 declaration 0x23a0650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23a06f0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x23a0850
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x23a09a0
    void OnCityBuiltOrDestroyed(GameCore::City::Instance * city);
};

} // namespace GameEffects::Collections
