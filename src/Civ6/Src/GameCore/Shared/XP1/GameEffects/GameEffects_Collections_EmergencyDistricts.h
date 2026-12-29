#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class EmergencyDistricts final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnDistrictBuiltEventHandle;
    GameCore::Message::Handle m_OnDistrictDestroyedEventHandle;
public:
    // XP2 declaration 0x239c5b0
    // XP2 declaration 0x239c620
    virtual ~EmergencyDistricts();
    // XP2 declaration 0x239c640
    static const char * GetTypeName();
    // XP2 declaration 0x239c650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239c660
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239c920
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239cae0
    bool ObjectRelevant(GameCore::District::Instance * city);
    // XP2 declaration 0x239ca60
    void OnDistrictBuilt(GameCore::District::Instance * city);
    // XP2 declaration 0x239cb50
    void OnDistrictDestroyed(GameCore::District::Instance * city);
};

} // namespace GameEffects::Collections
