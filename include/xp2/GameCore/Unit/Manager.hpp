#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/CManager.hpp"

namespace xp2::GameCore::Unit {

class Manager : public GameCore::Unit::CManager {
public:
    // XP2 declaration 0x26aee30
    // XP2 declaration 0x26aee40
    virtual ~Manager();
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
};

} // namespace xp2::GameCore::Unit
