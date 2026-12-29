#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerFoundedNoReligion final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnReligionFoundedHandle;
public:
    // XP2 declaration 0x23bafc0
    // XP2 declaration 0x23bb020
    virtual ~PlayerFoundedNoReligion();
    // XP2 declaration 0x23baef0
    static const char * GetTypeName();
    // XP2 declaration 0x23baf00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23baf10
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bb040
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bb090
    void OnReligionFounded(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion);
};

} // namespace GameEffects::Requirements
