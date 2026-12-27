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

class PlayerReligionReceived final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityChangesReligionEventHandle;
public:
    // XP2 declaration 0x2388c20
    // XP2 declaration 0x2388c80
    virtual ~PlayerReligionReceived();
    // XP2 declaration 0x2388b50
    static const char * GetTypeName();
    // XP2 declaration 0x2388b60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2388b70
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2388ca0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2388db0
    void OnCityChangedReligion(const GameEffects::CityReference & city, const GameCore::ReligionTypes & eBefore, const GameCore::ReligionTypes & eAfter);
};

} // namespace GameEffects::Requirements
