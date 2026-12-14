#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotIsAppealBetween : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238e400
    // XP2 declaration 0x238e460
    virtual ~PlotIsAppealBetween();
    // XP2 declaration 0x238e480
    static const char * GetTypeName();
    // XP2 declaration 0x238e490
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    int m_iMinAppeal;  // 0xa0
    int m_iMaxAppeal;  // 0xa4
    xp2::Type<"GameCore::Message::Handle"> m_plotAppealEventHandle;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
