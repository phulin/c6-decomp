#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class CityHasXFeatureType final : public GameEffects::Requirements::SimpleRequirement {
    int m_Amount;
    GameCore::FeatureTypes m_eFeatureType;
    GameCore::Message::Handle m_OnCityConqueredHandle;
    GameCore::Message::Handle m_OnPlotAnnexedHandle;
public:
    // XP2 declaration 0x23b2600
    // XP2 declaration 0x23b2680
    virtual ~CityHasXFeatureType();
    // XP2 declaration 0x23b23e0
    static const char * GetTypeName();
    // XP2 declaration 0x23b23f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b2400
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b26a0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b27d0
    void OnConstCityInstancePlayerTypes(const GameCore::City::Instance * city, GameCore::PlayerTypes ePlayer);
};

} // namespace GameEffects::Requirements
