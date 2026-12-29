#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Combat { class Results; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class PlayerUnitCombatResults final : public GameEffects::Collections::SimpleCollection {
    GameCore::PlayerTypes m_OwningPlayer;
    GameCore::Message::Handle m_OnCombatOccurredEventHandle;
public:
    // XP2 declaration 0x239fbd0
    // XP2 declaration 0x239fc30
    virtual ~PlayerUnitCombatResults();
    // XP2 declaration 0x239fc50
    static const char * GetTypeName();
    // XP2 declaration 0x239fc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x239fc90
    virtual bool IsStreamingCollection() const;
protected:
    // XP2 declaration 0x239fca0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239fe20
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
    // XP2 declaration 0x239fd80
    void OnCombatOccurred(const GameCore::Combat::Results & results);
};

} // namespace GameEffects::Collections
