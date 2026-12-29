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

class PlayerHasResourceOwned final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::ResourceTypes m_ResourceType;
    GameCore::Message::Handle m_OnPlayerResourcesChanged;
public:
    // XP2 declaration 0x23be530
    // XP2 declaration 0x23be590
    virtual ~PlayerHasResourceOwned();
    // XP2 declaration 0x23be400
    static const char * GetTypeName();
    // XP2 declaration 0x23be410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23be420
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23be5b0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23be600
    void OnPlayerResourcesChanged(const GameEffects::PlayerReference & a, GameCore::ResourceTypes b);
};

} // namespace GameEffects::Requirements
