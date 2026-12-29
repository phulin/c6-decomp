#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class GameEraAtLeastExpansion final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGameEraChangedEventHandle;
    GameCore::EraTypes m_eraDefIndex;
    int m_minGameEraChronIndex;
public:
    // XP2 declaration 0x23b4f30
    // XP2 declaration 0x23b4f90
    virtual ~GameEraAtLeastExpansion();
    // XP2 declaration 0x23b4dd0
    static const char * GetTypeName();
    // XP2 declaration 0x23b4de0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b4df0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b4fb0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b5000
    void OnGameEraChanged(GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
};

} // namespace GameEffects::Requirements
