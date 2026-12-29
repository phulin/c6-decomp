#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerDeclaredWar final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
    GameCore::PlayerTypes m_localPlayerWatch;
    GameCore::WarTypes m_neededWarType;
    bool m_mustHaveMet;
    bool m_excludeJointEmergencies;
public:
    // XP2 declaration 0x23b9730
    // XP2 declaration 0x23b97b0
    virtual ~PlayerDeclaredWar();
    // XP2 declaration 0x23b9420
    static const char * GetTypeName();
    // XP2 declaration 0x23b9430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b9440
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b97d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b9990
    void OnWarDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b, GameCore::WarTypes warType);
    // XP2 declaration 0x23b9a80
    void OnPeaceDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b);
};

} // namespace GameEffects::Requirements
