#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Collections {

class AllianceTrainedUnits final : public GameEffects::Collections::SimpleCollection {
    GameEffects::AllianceReference m_Alliance;
    GameCore::Message::Handle m_OnUnitCreatedEventHandle;
public:
    // XP2 declaration 0x239abd0
    // XP2 declaration 0x239ac30
    virtual ~AllianceTrainedUnits();
    // XP2 declaration 0x239ac50
    static const char * GetTypeName();
    // XP2 declaration 0x239ac60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x239ac70
    virtual bool IsStreamingCollection() const;
protected:
    // XP2 declaration 0x239ac80
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239add0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
    // XP2 declaration 0x239ad60
    void OnUnitCreated(const GameEffects::UnitReference & unit);
};

} // namespace GameEffects::Collections
