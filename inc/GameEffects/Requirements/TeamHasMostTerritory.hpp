#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class TeamHasMostTerritory final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
public:
    // XP2 declaration 0x2394e00
    // XP2 declaration 0x2394e60
    virtual ~TeamHasMostTerritory();
    // XP2 declaration 0x2394ba0
    static const char * GetTypeName();
    // XP2 declaration 0x2394bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2394bc0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x2394d50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2394e80
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2395240
    void OnGameTurnStarted();
    // XP2 declaration 0x2394d40
    static int GetTerritorySize(const GameCore::Player::Instance * p);
};

} // namespace GameEffects::Requirements
