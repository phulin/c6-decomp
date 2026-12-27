#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerReligionNotReceived final : public GameEffects::Requirements::SimpleRequirement {
    int m_foundingDelay;
    GameCore::Message::Handle m_OnCityChangesReligionEventHandle;
public:
    // XP2 declaration 0x2388930
    // XP2 declaration 0x2388990
    virtual ~PlayerReligionNotReceived();
    // XP2 declaration 0x23887e0
    static const char * GetTypeName();
    // XP2 declaration 0x23887f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2388800
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23889b0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2388b00
    void OnCityChangedReligion(const GameEffects::CityReference & city, const GameCore::ReligionTypes & eBefore, const GameCore::ReligionTypes & eAfter);
};

} // namespace GameEffects::Requirements
