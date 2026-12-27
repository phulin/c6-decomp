#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/BeliefTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerHasPantheon final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityChangesPantheonEventHandle;
public:
    // XP2 declaration 0x2384d70
    // XP2 declaration 0x2384dd0
    virtual ~PlayerHasPantheon();
    // XP2 declaration 0x2384c80
    static const char * GetTypeName();
    // XP2 declaration 0x2384c90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2384cc0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2384df0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2384e70
    void OnCityChangedPantheon(const GameEffects::CityReference & city, const GameCore::BeliefTypes & eBefore, const GameCore::BeliefTypes & eAfter);
};

} // namespace GameEffects::Requirements
