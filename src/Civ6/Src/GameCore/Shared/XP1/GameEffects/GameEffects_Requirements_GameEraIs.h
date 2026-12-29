#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class GameEraIs final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGameEraChangedEventHandle;
    GameCore::EraTypes m_eraDefIndex;
    int m_iGameEraIs;
public:
    // XP2 declaration 0x23b5430
    // XP2 declaration 0x23b5490
    virtual ~GameEraIs();
    // XP2 declaration 0x23b52d0
    static const char * GetTypeName();
    // XP2 declaration 0x23b52e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b52f0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b54b0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b5500
    void OnGameEraChanged(GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
};

} // namespace GameEffects::Requirements
