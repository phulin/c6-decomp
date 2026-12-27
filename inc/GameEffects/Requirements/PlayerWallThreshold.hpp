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

class PlayerWallThreshold final : public GameEffects::Requirements::SimpleRequirement {
    float m_fAverageWallLevelThreshold;
    bool m_bAboveThreshold;
    GameCore::Message::Handle m_OnCityBuilt;
    GameCore::Message::Handle m_OnCityDestroyed;
    GameCore::Message::Handle m_OnBuildingConstructed;
    GameCore::Message::Handle m_OnBuildingDestroyed;
    GameCore::Message::Handle m_OnBuildingPillageChanged;
public:
    // XP2 declaration 0x23c4240
    // XP2 declaration 0x23c4330
    virtual ~PlayerWallThreshold();
    // XP2 declaration 0x23c3820
    static const char * GetTypeName();
    // XP2 declaration 0x23c3830
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c3840
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c4350
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c45d0
    void OnCityBuilt(GameCore::City::Instance * city);
    // XP2 declaration 0x23c4620
    void OnCityDestroyed(const GameCore::City::Instance * city);
    // XP2 declaration 0x23c4670
    void OnBuildingConstructed(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding, int iPlotIndex, bool bOriginal);
    // XP2 declaration 0x23c46c0
    void OnBuildingDestroyed(const GameCore::City::Instance * city, const GameCore::BuildingTypes eBuilding, int iPlotIndex, bool bOriginal);
    // XP2 declaration 0x23c4710
    void OnBuildingPillageChanged(const GameCore::City::Instance * city, GameCore::BuildingTypes eBuilding, bool pillage);
};

} // namespace GameEffects::Requirements
