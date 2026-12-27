#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class CityIsPowered final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityPowerChanged;
public:
    // XP2 declaration 0x23f21d0
    // XP2 declaration 0x23f2230
    virtual ~CityIsPowered();
    // XP2 declaration 0x23f2100
    static const char * GetTypeName();
    // XP2 declaration 0x23f2110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23f2120
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23f2250
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23f22a0
    void OnCityPowerChanged(const GameCore::City::Instance * city, bool bFirstTime);
};

} // namespace GameEffects::Requirements
