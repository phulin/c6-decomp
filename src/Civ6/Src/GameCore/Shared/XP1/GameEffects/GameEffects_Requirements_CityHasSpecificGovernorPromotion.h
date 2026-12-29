#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Governor { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class CityHasSpecificGovernorPromotion final : public GameEffects::Requirements::SimpleRequirement {
    bool m_Established;
    GameCore::GovernorPromotionTypes m_eGovernorPromotionType;
    GameCore::Message::Handle m_OnGovernorEstablished;
    GameCore::Message::Handle m_OnGovernorRemoved;
public:
    // XP2 declaration 0x23b2190
    // XP2 declaration 0x23b2210
    virtual ~CityHasSpecificGovernorPromotion();
    // XP2 declaration 0x23b1fa0
    static const char * GetTypeName();
    // XP2 declaration 0x23b1fb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b1fc0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b2230
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b22e0
    void OnGovernorEstablished(const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city);
    // XP2 declaration 0x23b2360
    void OnGovernorRemoved(const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city);
};

} // namespace GameEffects::Requirements
