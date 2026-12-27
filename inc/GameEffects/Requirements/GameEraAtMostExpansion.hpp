#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/EraTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class GameEraAtMostExpansion final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGameEraChangedEventHandle;
    GameCore::EraTypes m_eraDefIndex;
    int m_maxGameEraChronIndex;
public:
    // XP2 declaration 0x23b51b0
    // XP2 declaration 0x23b5210
    virtual ~GameEraAtMostExpansion();
    // XP2 declaration 0x23b5050
    static const char * GetTypeName();
    // XP2 declaration 0x23b5060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b5070
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b5230
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b5280
    void OnGameEraChanged(GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
};

} // namespace GameEffects::Requirements
