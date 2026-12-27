#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/EraTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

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
