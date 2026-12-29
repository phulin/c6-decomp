#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerEraAtLeast final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerChangedEraHandle;
    GameCore::EraTypes m_EraType;
    int m_EraChronologyIndex;
public:
    // XP2 declaration 0x237e0f0
    // XP2 declaration 0x237e150
    virtual ~PlayerEraAtLeast();
    // XP2 declaration 0x237df90
    static const char * GetTypeName();
    // XP2 declaration 0x237dfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237dfb0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237e170
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237e1e0
    void OnPlayerChangeEra(GameCore::PlayerTypes playerID, GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
};

} // namespace GameEffects::Requirements
