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

class CityFollowsReligion final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityChangesReligionEventHandle;
public:
    // XP2 declaration 0x2374e40
    // XP2 declaration 0x2374ea0
    virtual ~CityFollowsReligion();
    // XP2 declaration 0x2374d70
    static const char * GetTypeName();
    // XP2 declaration 0x2374d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2374d90
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2374ec0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2374fd0
    void OnCityChangedReligion(const GameEffects::CityReference & city, const GameCore::ReligionTypes & eBefore, const GameCore::ReligionTypes & eAfter);
};

} // namespace GameEffects::Requirements
