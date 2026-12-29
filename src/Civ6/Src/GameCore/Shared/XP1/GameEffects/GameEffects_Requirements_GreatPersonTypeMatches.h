#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class GreatPersonTypeMatches final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::GreatPersonClassTypes m_eGreatPersonType;
    GameCore::Message::Handle m_OnGreatPersonCreatedEventHandle;
public:
    // XP2 declaration 0x23b58e0
    // XP2 declaration 0x23b5940
    virtual ~GreatPersonTypeMatches();
    // XP2 declaration 0x23b5790
    static const char * GetTypeName();
    // XP2 declaration 0x23b57a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b57b0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b5960
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b5a40
    void OnGreatPersonCreated(GameCore::Unit::Instance * pUnit, GameCore::GreatPersonIndividualTypes eGreatPerson);
};

} // namespace GameEffects::Requirements
