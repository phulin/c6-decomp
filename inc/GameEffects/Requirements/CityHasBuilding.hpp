#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class CityHasBuilding final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::BuildingTypes m_BuildingType;
    GameCore::Message::Handle m_OnBuildingConstructedHandle;
    GameCore::Message::Handle m_OnBuildingDestroyedHandle;
    GameCore::Message::Handle m_OnBuildingPillagedHandle;
public:
    // XP2 declaration 0x2375620
    // XP2 declaration 0x23756d0
    virtual ~CityHasBuilding();
    // XP2 declaration 0x23753d0
    static const char * GetTypeName();
    // XP2 declaration 0x23753e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23753f0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23756f0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2375790
    void OnBuildingChanged(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding);
};

} // namespace GameEffects::Requirements
