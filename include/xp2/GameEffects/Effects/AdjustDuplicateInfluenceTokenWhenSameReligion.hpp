#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustDuplicateInfluenceTokenWhenSameReligion : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23a4f60
    static const char * GetTypeName();
    // XP2 declaration 0x23a4f70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435e50
    virtual ~AdjustDuplicateInfluenceTokenWhenSameReligion();
    // XP2 declaration 0x2582a10
    AdjustDuplicateInfluenceTokenWhenSameReligion();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
