#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerDefaultDefeat final : public GameEffects::Requirements::SimpleRequirement {
    bool m_bIgnoreUnits;
    bool m_bIgnoreCities;
    GameCore::UnitTypes m_SettlerType;
    GameCore::PlayerTypes m_PlayerId;
    GameCore::Message::Handle m_OnCityDestroyedEventHandle;
    GameCore::Message::Handle m_OnUnitDestroyedEventHandle;
public:
    // XP2 declaration 0x237d770
    // XP2 declaration 0x237d7f0
    virtual ~PlayerDefaultDefeat();
    // XP2 declaration 0x237d2d0
    static const char * GetTypeName();
    // XP2 declaration 0x237d2e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237d3e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237d810
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237da90
    void OnCityDestroyed(GameCore::City::Instance * city);
    // XP2 declaration 0x237dac0
    void OnUnitDestroyed(GameCore::Unit::Instance * unit);
};

} // namespace GameEffects::Requirements
