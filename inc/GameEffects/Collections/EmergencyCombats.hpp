#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class CombatProposals; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"

namespace GameEffects::Collections {

class EmergencyCombats final : public GameEffects::Collections::SimpleCollection {
    GameEffects::CombatProposals * m_CombatProposals;
    GameCore::Message::Handle m_CombatProposalAdded;
    GameCore::Message::Handle m_CombatProposalRemoved;
public:
    // XP2 declaration 0x239c240
    // XP2 declaration 0x239c2b0
    virtual ~EmergencyCombats();
    // XP2 declaration 0x239c2d0
    static const char * GetTypeName();
    // XP2 declaration 0x239c2e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239c3d0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239c2f0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239c460
    bool ObjectRelevant(const GameEffects::ModifierObjectReference & object) const;
    // XP2 declaration 0x239c540
    void OnCombatProposed(const GameEffects::ModifierObjectReference & object);
};

} // namespace GameEffects::Collections
