#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerPopulationLead final : public GameEffects::Requirements::SimpleRequirement {
    int m_MinimumDelta;
    float m_PopulationRatio;
    GameCore::Message::Handle m_OnCityConstructedHandle;
    GameCore::Message::Handle m_OnCityPopulationChangedHandle;
public:
    // XP2 declaration 0x23c2d60
    // XP2 declaration 0x23c2de0
    virtual ~PlayerPopulationLead();
    // XP2 declaration 0x23c2b20
    static const char * GetTypeName();
    // XP2 declaration 0x23c2b30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c2b40
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c2e00
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c2ec0
    void OnPopulationChanged();
};

} // namespace GameEffects::Requirements
