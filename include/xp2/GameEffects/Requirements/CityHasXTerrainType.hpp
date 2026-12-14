#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasXTerrainType : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b3070
    static const char * GetTypeName();
    // XP2 declaration 0x23b3080
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b32c0
    // XP2 declaration 0x23b3340
    virtual ~CityHasXTerrainType();
private:
    int m_Amount;  // 0x88
    int m_bHills;  // 0x8c
    GameCore::TerrainTypes m_eTerrainType;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConqueredHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnPlotAnnexedHandle;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
