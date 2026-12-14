#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/Unit/Commands/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Commands {

class Promote : public GameCore::Unit::Commands::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2d8f910
    static void Register();
    // XP2 declaration 0x2d8f990
    static GameCore::Unit::Commands::Promote * Create();
    // XP2 declaration 0x2d90230
    virtual ~Promote();
};

class Promote::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2d90210
    virtual ~ClassParameters();
private:
    GameCore::UnitPromotionTypes ePromotion;  // 0xc
};

} // namespace xp2::GameCore::Unit::Commands
