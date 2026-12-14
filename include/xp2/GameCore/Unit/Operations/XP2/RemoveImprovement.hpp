#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/RemoveImprovement.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

class RemoveImprovement : public GameCore::Unit::Operations::RemoveImprovement {
public:
    // XP2 declaration 0x2dc7b40
    virtual ~RemoveImprovement();
};

} // namespace xp2::GameCore::Unit::Operations::XP2
