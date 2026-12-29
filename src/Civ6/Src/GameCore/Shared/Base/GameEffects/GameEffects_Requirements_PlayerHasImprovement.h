#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct ImprovementReference; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasImprovement final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::ImprovementTypes m_eImprovementType;
    GameCore::Message::Handle m_ImprovementConstructedEventHandle;
    GameCore::Message::Handle m_ImprovementDestroyedEventHandle;
    GameCore::Message::Handle m_ImprovementPillagedEventHandle;
    GameCore::Message::Handle m_ImprovementRepairedEventHandle;
public:
    // XP2 declaration 0x2383420
    // XP2 declaration 0x23834f0
    virtual ~PlayerHasImprovement();
    // XP2 declaration 0x2383180
    static const char * GetTypeName();
    // XP2 declaration 0x2383190
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23831a0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2383510
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2383560
    void OnImprovementConstructedOrDestroyed(const GameEffects::ImprovementReference & improvement);
};

} // namespace GameEffects::Requirements
