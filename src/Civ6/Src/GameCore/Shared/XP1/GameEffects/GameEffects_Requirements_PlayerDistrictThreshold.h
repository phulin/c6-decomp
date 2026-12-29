#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerDistrictThreshold final : public GameEffects::Requirements::SimpleRequirement {
    int m_iDistrictPercentThreshold;
    int m_iMinNumberDistricts;
    bool m_bAboveThreshold;
    GameCore::Message::Handle m_OnCityBuilt;
    GameCore::Message::Handle m_OnCityDestroyed;
    GameCore::Message::Handle m_OnCityPopulationChanged;
    GameCore::Message::Handle m_OnDistrictConstructed;
public:
    // XP2 declaration 0x23ba390
    // XP2 declaration 0x23ba460
    virtual ~PlayerDistrictThreshold();
    // XP2 declaration 0x23b9b00
    static const char * GetTypeName();
    // XP2 declaration 0x23b9b10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b9b20
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23ba480
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23ba540
    void OnCityBuilt(GameCore::City::Instance * city);
    // XP2 declaration 0x23ba590
    void OnCityDestroyed(const GameCore::City::Instance * city);
    // XP2 declaration 0x23ba5e0
    void OnCityPopulationChanged(const GameCore::City::Instance * city, int change);
    // XP2 declaration 0x23ba630
    void OnDistrictConstructed(const GameEffects::DistrictReference & district);
};

} // namespace GameEffects::Requirements
