#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class UnitIsLevied final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnUnitLeviedEventHandle;
public:
    // XP2 declaration 0x23f4450
    // XP2 declaration 0x23f44b0
    virtual ~UnitIsLevied();
    // XP2 declaration 0x23f4370
    static const char * GetTypeName();
    // XP2 declaration 0x23f4380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23f4390
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23f44d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23f4510
    void OnUnitChanged(GameCore::Unit::Instance * pUnit);
};

} // namespace GameEffects::Requirements
