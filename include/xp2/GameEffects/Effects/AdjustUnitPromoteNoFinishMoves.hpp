#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitPromoteNoFinishMoves : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x235a840
    static const char * GetTypeName();
    // XP2 declaration 0x235a850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433570
    virtual ~AdjustUnitPromoteNoFinishMoves();
    // XP2 declaration 0x24c5f50
    AdjustUnitPromoteNoFinishMoves();
private:
    bool m_NoFinishMoves;  // 0x8
};

} // namespace xp2::GameEffects::Effects
