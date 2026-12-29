#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class GameEraAtLeast final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerChangeEraEventHandle;
    GameCore::EraTypes m_eraDefIndex;
    int m_minGameEraChronIndex;
public:
    // XP2 declaration 0x237a240
    // XP2 declaration 0x237a2a0
    virtual ~GameEraAtLeast();
    // XP2 declaration 0x2379ff0
    static const char * GetTypeName();
    // XP2 declaration 0x237a000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a010
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x237a100
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237a2c0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237a2d0
    void OnPlayerChangeEra(GameCore::PlayerTypes playerID, GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
    // XP2 declaration 0x237a050
    bool IsEraReached() const;
};

} // namespace GameEffects::Requirements
