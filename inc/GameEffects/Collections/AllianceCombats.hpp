#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class CombatProposals; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"

namespace GameEffects::Collections {

class AllianceCombats final : public GameEffects::Collections::SimpleCollection {
    GameEffects::CombatProposals * m_CombatProposals;
    GameCore::PlayerTypes m_PlayerA;
    GameCore::PlayerTypes m_PlayerB;
    GameCore::Message::Handle m_CombatProposalAdded;
    GameCore::Message::Handle m_CombatProposalRemoved;
public:
    // XP2 declaration 0x2399710
    // XP2 declaration 0x2399780
    virtual ~AllianceCombats();
    // XP2 declaration 0x23997a0
    static const char * GetTypeName();
    // XP2 declaration 0x23997b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23998c0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x23997c0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2399950
    bool ObjectRelevant(const GameEffects::ModifierObjectReference & object) const;
    // XP2 declaration 0x23999b0
    void OnCombatProposed(const GameEffects::ModifierObjectReference & object);
};

} // namespace GameEffects::Collections
