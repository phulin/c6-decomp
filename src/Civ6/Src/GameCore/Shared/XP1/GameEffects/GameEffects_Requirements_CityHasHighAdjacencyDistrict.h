#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::District { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class CityHasHighAdjacencyDistrict final : public GameEffects::Requirements::SimpleRequirement {
    int m_Amount;
    GameCore::YieldTypes m_Yield;
    GameCore::DistrictTypes m_District;
    GameCore::Message::Handle m_OnDistrictConstructedHandle;
    GameCore::Message::Handle m_OnDistrictDestroyedHandle;
public:
    // XP2 declaration 0x23b1db0
    // XP2 declaration 0x23b1e30
    virtual ~CityHasHighAdjacencyDistrict();
    // XP2 declaration 0x23b1b60
    static const char * GetTypeName();
    // XP2 declaration 0x23b1b70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b1b80
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b1e50
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b1ee0
    void OnDistrictConstructed(const GameCore::District::Instance * district);
    // XP2 declaration 0x23b1f40
    void OnDistrictDestroyed(const GameCore::District::Instance * district);
};

} // namespace GameEffects::Requirements
