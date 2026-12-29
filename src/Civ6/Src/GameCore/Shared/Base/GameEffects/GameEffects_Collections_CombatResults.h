#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Combat { class Results; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class CombatResults final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnCombatOccurredEventHandle;
public:
    // XP2 declaration 0x233fa50
    // XP2 declaration 0x233fab0
    virtual ~CombatResults();
    // XP2 declaration 0x233fad0
    static const char * GetTypeName();
    // XP2 declaration 0x233fae0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x233fb10
    virtual bool IsStreamingCollection() const;
protected:
    // XP2 declaration 0x233fb20
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x233fbd0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
    // XP2 declaration 0x233fbe0
    void OnCombatOccurred(const GameCore::Combat::Results & results);
};

} // namespace GameEffects::Collections
