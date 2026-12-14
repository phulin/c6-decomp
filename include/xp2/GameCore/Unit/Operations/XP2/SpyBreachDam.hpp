#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/Operations/SpyBaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

class SpyBreachDam : public GameCore::Unit::Operations::SpyBaseHandler {
public:
    // XP2 declaration 0x2dc9290
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    virtual xp2::Type<"Localization::String"> GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dc9350
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    virtual xp2::Type<"Localization::String"> GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2dc9ef0
    virtual ~SpyBreachDam();
};

} // namespace xp2::GameCore::Unit::Operations::XP2
