#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class NearCultureBorder final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;
    int m_AllowedDistance;
    int m_NumberUnits;
    int m_iNumberOfTurnsToIgnoreTroopsAfterLiberation;
public:
    // XP2 declaration 0x23b5ca0
    // XP2 declaration 0x23b5d00
    virtual ~NearCultureBorder();
    // XP2 declaration 0x23b5ab0
    static const char * GetTypeName();
    // XP2 declaration 0x23b5ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b5ad0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b5d20
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b61d0
    void OnPlayerTurnStart(const GameEffects::PlayerReference & player);
};

} // namespace GameEffects::Requirements
