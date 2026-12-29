#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class GameTurnMaxReached final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
public:
    // XP2 declaration 0x237a950
    // XP2 declaration 0x237a9b0
    virtual ~GameTurnMaxReached();
    // XP2 declaration 0x237a720
    static const char * GetTypeName();
    // XP2 declaration 0x237a730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a740
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x237a8a0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237a9d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237a9e0
    void OnGameTurnIncremented();
    // XP2 declaration 0x237a840
    GameEffects::RequirementState IsTurnLimitReached() const;
};

} // namespace GameEffects::Requirements
