#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerIsAtPeaceWithAllMajors final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
    GameCore::Message::Handle m_OnPlayerMetHandle;
public:
    // XP2 declaration 0x23bee00
    // XP2 declaration 0x23beeb0
    virtual ~PlayerIsAtPeaceWithAllMajors();
    // XP2 declaration 0x23bec40
    static const char * GetTypeName();
    // XP2 declaration 0x23bec50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bec60
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23beed0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bef60
    void OnWarDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b, GameCore::WarTypes);
    // XP2 declaration 0x23befb0
    void OnPeaceDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b);
};

} // namespace GameEffects::Requirements
