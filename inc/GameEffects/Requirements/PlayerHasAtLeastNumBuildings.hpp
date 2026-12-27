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

class PlayerHasAtLeastNumBuildings final : public GameEffects::Requirements::SimpleRequirement {
    int m_Amount;
    GameCore::BuildingTypes m_eBuilding;
    GameCore::Message::Handle m_OnBuildingConstructed;
    GameCore::Message::Handle m_OnBuildingDestroyed;
    GameCore::Message::Handle m_OnBuildingPillageChanged;
public:
    // XP2 declaration 0x237f7e0
    // XP2 declaration 0x237f890
    virtual ~PlayerHasAtLeastNumBuildings();
    // XP2 declaration 0x237f530
    static const char * GetTypeName();
    // XP2 declaration 0x237f540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237f550
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237f8b0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237f900
    void OnBuildingChanged(const GameCore::City::Instance * city, GameCore::BuildingTypes eBuilding);
};

} // namespace GameEffects::Requirements
