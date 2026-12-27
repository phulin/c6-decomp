#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class TouristsExceedStaycationers final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerTurnStartedEventHandle;
public:
    // XP2 declaration 0x2395c60
    // XP2 declaration 0x2395cc0
    virtual ~TouristsExceedStaycationers();
    // XP2 declaration 0x2395b90
    static const char * GetTypeName();
    // XP2 declaration 0x2395ba0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2395db0
    virtual bool GetProgress(int & current, int & total) const;
private:
    // XP2 declaration 0x2395bb0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2395ce0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2395ea0
    void OnPlayerTurnStarted(const GameEffects::PlayerReference & player);
};

} // namespace GameEffects::Requirements
