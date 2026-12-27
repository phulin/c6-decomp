#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class CityHasXPopulation final : public GameEffects::Requirements::SimpleRequirement {
    int m_Amount;
    GameCore::Message::Handle m_OnCityPopulationChangedHandle;
public:
    // XP2 declaration 0x23b2980
    // XP2 declaration 0x23b29e0
    virtual ~CityHasXPopulation();
    // XP2 declaration 0x23b2830
    static const char * GetTypeName();
    // XP2 declaration 0x23b2840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b2850
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b2a00
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b2a60
    void OnCityPopulationChanged(const GameCore::City::Instance * city, int change);
};

} // namespace GameEffects::Requirements
