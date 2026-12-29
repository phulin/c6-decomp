#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class CityHasResourceTypeImproved final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::ResourceTypes m_ResourceType;
    GameCore::Message::Handle m_OnPlayerResourcesChangedHandle;
    GameCore::Message::Handle m_OnPlotAnnexedHandle;
    GameCore::Message::Handle m_OnCityBuiltHandle;
    GameCore::Message::Handle m_OnCityDestroyedHandle;
    GameCore::Message::Handle m_ImprovementConstructedEventHandle;
    GameCore::Message::Handle m_ImprovementDestroyedEventHandle;
    GameCore::Message::Handle m_ImprovementPillagedEventHandle;
    GameCore::Message::Handle m_ImprovementRepairedEventHandle;
public:
    // XP2 declaration 0x2376cc0
    // XP2 declaration 0x2376e30
    virtual ~CityHasResourceTypeImproved();
    // XP2 declaration 0x23767d0
    static const char * GetTypeName();
    // XP2 declaration 0x23767e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23767f0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2376e50
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2376eb0
    void OnPlayerResourcesChanged(const GameEffects::PlayerReference & a, GameCore::ResourceTypes b);
    // XP2 declaration 0x2376f20
    void OnCityChanged(const GameEffects::CityReference & city);
    // XP2 declaration 0x2376f80
    void OnPlotChanged(GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23770a0
    void OnImprovementConstructedOrDestroyed(const GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
};

} // namespace GameEffects::Requirements
