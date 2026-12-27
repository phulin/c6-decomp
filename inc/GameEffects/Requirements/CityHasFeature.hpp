#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class CityHasFeature final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::FeatureTypes m_FeatureType;
    GameCore::Message::Handle m_OnFeaturePlacedHandle;
    GameCore::Message::Handle m_OnFeatureRemovedHandle;
    GameCore::Message::Handle m_OnPlotAnnexedHandle;
    GameCore::Message::Handle m_OnCityBuiltHandle;
    GameCore::Message::Handle m_OnCityDestroyedHandle;
public:
    // XP2 declaration 0x2376190
    // XP2 declaration 0x2376280
    virtual ~CityHasFeature();
    // XP2 declaration 0x2375e20
    static const char * GetTypeName();
    // XP2 declaration 0x2375e30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2375e40
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23762a0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23763d0
    void OnFeatureChanged(GameCore::Map::Plot::Instance * pPlot, GameCore::FeatureTypes eFeature);
    // XP2 declaration 0x2376410
    void OnCityChanged(const GameEffects::CityReference & city);
    // XP2 declaration 0x2376470
    void OnPlotChanged(GameCore::Map::Plot::Instance * plot);
};

} // namespace GameEffects::Requirements
