#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class CombatProposals; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class PlayerCombat final : public GameEffects::Collections::SimpleCollection {
    GameEffects::CombatProposals * m_CombatProposals;
    GameCore::PlayerTypes m_PlayerId;
    GameCore::Message::Handle m_CombatProposalAdded;
public:
    // XP2 declaration 0x2341330
    // XP2 declaration 0x2341390
    virtual ~PlayerCombat();
    // XP2 declaration 0x23413b0
    static const char * GetTypeName();
    // XP2 declaration 0x23413c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23413d0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x23414d0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x2341490
    bool ObjectRelevant(const GameEffects::ModifierObjectReference & object) const;
    // XP2 declaration 0x2341740
    void OnCombatProposed(const GameEffects::ModifierObjectReference & object);
};

} // namespace GameEffects::Collections
