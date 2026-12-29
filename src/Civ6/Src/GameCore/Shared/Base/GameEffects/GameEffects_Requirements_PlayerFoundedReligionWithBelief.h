#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerFoundedReligionWithBelief final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::BeliefTypes m_BeliefType;
    GameCore::Message::Handle m_OnBeliefAddedToReligion;
public:
    // XP2 declaration 0x237f300
    // XP2 declaration 0x237f360
    virtual ~PlayerFoundedReligionWithBelief();
    // XP2 declaration 0x237f1d0
    static const char * GetTypeName();
    // XP2 declaration 0x237f1e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237f1f0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237f380
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237f440
    void OnBeliefAddedToReligion(GameCore::PlayerTypes ePlayer, GameCore::ReligionTypes eReligion, GameCore::BeliefTypes eBelief);
};

} // namespace GameEffects::Requirements
