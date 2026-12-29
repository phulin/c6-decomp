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

class PlayerFoundedOurReligion final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityChangesReligionHandle;
public:
    // XP2 declaration 0x237efe0
    // XP2 declaration 0x237f040
    virtual ~PlayerFoundedOurReligion();
    // XP2 declaration 0x237ef10
    static const char * GetTypeName();
    // XP2 declaration 0x237ef20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237ef30
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237f060
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237f100
    void OnCityChangesReligion(GameCore::City::Instance * pkCity, GameCore::ReligionTypes eFromReligion, GameCore::ReligionTypes eToReligion);
};

} // namespace GameEffects::Requirements
