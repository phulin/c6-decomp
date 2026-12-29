#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Governor { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class CityHasGovernor final : public GameEffects::Requirements::SimpleRequirement {
    bool m_Established;
    GameCore::Message::Handle m_OnGovernorEstablished;
    GameCore::Message::Handle m_OnGovernorAssigned;
    GameCore::Message::Handle m_OnGovernorRemoved;
public:
    // XP2 declaration 0x23b1360
    // XP2 declaration 0x23b1410
    virtual ~CityHasGovernor();
    // XP2 declaration 0x23b1130
    static const char * GetTypeName();
    // XP2 declaration 0x23b1140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b1150
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b1430
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b14c0
    void OnGovernorEstablished(const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city);
    // XP2 declaration 0x23b1540
    void OnGovernorAssigned(const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city);
    // XP2 declaration 0x23b15c0
    void OnGovernorRemoved(const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city);
};

} // namespace GameEffects::Requirements
