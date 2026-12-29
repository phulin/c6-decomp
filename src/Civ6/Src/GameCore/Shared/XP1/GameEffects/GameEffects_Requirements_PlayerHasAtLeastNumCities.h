#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasAtLeastNumCities final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityOccupiedHandle;
    GameCore::Message::Handle m_OnLastCityOccupiedHandle;
    GameCore::Message::Handle m_OnCityBuiltHandle;
    GameCore::Message::Handle m_OnCityDestroyedHandle;
    int m_iNumCities;
public:
    // XP2 declaration 0x23bc2e0
    // XP2 declaration 0x23bc3b0
    virtual ~PlayerHasAtLeastNumCities();
    // XP2 declaration 0x23bc000
    static const char * GetTypeName();
    // XP2 declaration 0x23bc010
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bc020
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bc3d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bc420
    void OnCityOccupied(GameCore::PlayerTypes oldOwner, const GameCore::City::Instance * city);
    // XP2 declaration 0x23bc4c0
    void OnCityBuilt(GameCore::City::Instance * city);
    // XP2 declaration 0x23bc520
    void OnCityDestroyed(GameCore::City::Instance * city);
};

} // namespace GameEffects::Requirements
