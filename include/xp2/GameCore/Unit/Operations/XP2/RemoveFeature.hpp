#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/RemoveFeature.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

class RemoveFeature : public GameCore::Unit::Operations::RemoveFeature {
public:
    // XP2 declaration 0x2dc7350
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc78c0
    virtual ~RemoveFeature();
};

} // namespace xp2::GameCore::Unit::Operations::XP2
