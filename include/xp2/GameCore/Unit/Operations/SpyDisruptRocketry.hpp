#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/SpyBaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class SpyDisruptRocketry : public GameCore::Unit::Operations::SpyBaseHandler {
public:
    // XP2 declaration 0x2daec10
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    virtual xp2::Type<"Localization::String"> GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2daecd0
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    virtual xp2::Type<"Localization::String"> GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2daf6f0
    virtual ~SpyDisruptRocketry();
};

} // namespace xp2::GameCore::Unit::Operations
