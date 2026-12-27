#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class CityOwnerAllyIsAtWar final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
    GameCore::PlayerTypes m_Ally;
public:
    // XP2 declaration 0x23b41a0
    // XP2 declaration 0x23b4220
    virtual ~CityOwnerAllyIsAtWar();
    // XP2 declaration 0x23b3f70
    static const char * GetTypeName();
    // XP2 declaration 0x23b3f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b3f90
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b4240
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b4270
    void OnWar(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b);
};

} // namespace GameEffects::Requirements
