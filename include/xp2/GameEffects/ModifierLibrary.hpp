#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class ModifierLibrary {
public:
    // XP2 declaration 0x232ec40
    ModifierLibrary(GameEffects::Instance & gameEffects);
    // XP2 declaration 0x232ec60
    // XP2 declaration 0x232ec80
    virtual ~ModifierLibrary();
private:
    xp2::Type<"GameEffects::Instance &"> m_GameEffects;  // 0x8
    xp2::Type<"GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >"> m_ModifierFactories;  // 0x10
};

} // namespace xp2::GameEffects
