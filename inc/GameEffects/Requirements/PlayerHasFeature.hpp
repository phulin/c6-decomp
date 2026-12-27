#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerHasFeature final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnFeaturePlacedHandle;
    GameCore::Message::Handle m_OnFeatureRemovedHandle;
    GameCore::Message::Handle m_OnPlotAnnexedHandle;
    GameCore::PlayerTypes m_PlayerId;
    GameCore::FeatureTypes m_Feature;
public:
    // XP2 declaration 0x2381cd0
    // XP2 declaration 0x2381d80
    virtual ~PlayerHasFeature();
    // XP2 declaration 0x2381a30
    static const char * GetTypeName();
    // XP2 declaration 0x2381a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2381a50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2381da0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2381f40
    void OnFeatureChanged(GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes Feature);
};

} // namespace GameEffects::Requirements
