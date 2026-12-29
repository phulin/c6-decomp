#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class AllianceDistricts final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnDistrictBuiltEventHandle;
    GameCore::Message::Handle m_OnDistrictDestroyedEventHandle;
public:
    // XP2 declaration 0x2399a20
    // XP2 declaration 0x2399a90
    virtual ~AllianceDistricts();
    // XP2 declaration 0x2399ab0
    static const char * GetTypeName();
    // XP2 declaration 0x2399ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2399ad0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x2399d10
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2399e50
    void OnDistrictBuiltOrDestroyed(GameCore::District::Instance * district);
};

} // namespace GameEffects::Collections
