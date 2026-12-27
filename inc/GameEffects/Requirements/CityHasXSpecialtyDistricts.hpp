#pragma once

#include "Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class CityHasXSpecialtyDistricts final : public GameEffects::Requirements::SimpleRequirement {
    int m_Amount;
    bool m_bMustBeFunctioning;
    GameCore::Message::Handle m_OnDistrictConstructedHandle;
    GameCore::Message::Handle m_OnDistrictDestroyedHandle;
    GameCore::Message::Handle m_OnDistrictPillagedHandle;
    GameCore::Message::Handle m_OnDistrictRepairedHandle;
public:
    // XP2 declaration 0x23b2e60
    // XP2 declaration 0x23b2f30
    virtual ~CityHasXSpecialtyDistricts();
    // XP2 declaration 0x23b2ac0
    static const char * GetTypeName();
    // XP2 declaration 0x23b2ad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b2b60
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b2f50
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b2fe0
    void OnDistrictUpdated(const GameCore::District::Instance * district);
};

} // namespace GameEffects::Requirements
