#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/EraTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class EraIs final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGameEraChangedEventHandle;
    GameCore::Message::Handle m_OnPlayerChangedEraHandle;
    GameCore::EraTypes m_EraType;
    int m_EraChronologyIndex;
public:
    // XP2 declaration 0x2379850
    // XP2 declaration 0x23798c0
    virtual ~EraIs();
    // XP2 declaration 0x23796f0
    static const char * GetTypeName();
    // XP2 declaration 0x2379700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2379710
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23798e0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2379930
    void OnPlayerChangeEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
    // XP2 declaration 0x2379980
    void OnGameEraChanged(GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
};

} // namespace GameEffects::Requirements
