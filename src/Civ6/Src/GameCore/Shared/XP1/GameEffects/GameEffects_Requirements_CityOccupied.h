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

class CityOccupied final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityOccupiedHandle;
    GameCore::Message::Handle m_OnLastCityOccupiedHandle;
    GameCore::Message::Handle m_OnCityBuiltHandle;
    GameCore::Message::Handle m_OnCityDestroyedHandle;
    GameCore::Message::Handle m_OnCityLoyaltyChangedHandle;
    bool m_onlyOwnersCity;
public:
    // XP2 declaration 0x23b3b60
    // XP2 declaration 0x23b3c50
    virtual ~CityOccupied();
    // XP2 declaration 0x23b3840
    static const char * GetTypeName();
    // XP2 declaration 0x23b3850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b3860
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b3c70
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b3d80
    void OnCityOccupied(GameCore::PlayerTypes oldOwner, const GameCore::City::Instance * city);
    // XP2 declaration 0x23b3ea0
    void OnCityBuilt(GameCore::City::Instance * city);
    // XP2 declaration 0x23b3f00
    void OnCityDestroyed(GameCore::City::Instance * city);
    // XP2 declaration 0x23b3e20
    void OnCityLoyaltyChanged(GameCore::PlayerTypes turnPlayer, const GameCore::City::Instance * city);
};

} // namespace GameEffects::Requirements
