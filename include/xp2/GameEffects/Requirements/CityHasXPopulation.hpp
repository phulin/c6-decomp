#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasXPopulation : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b2830
    static const char * GetTypeName();
    // XP2 declaration 0x23b2840
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b2980
    // XP2 declaration 0x23b29e0
    virtual ~CityHasXPopulation();
private:
    int m_Amount;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnCityPopulationChangedHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
