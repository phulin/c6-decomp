#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit::Operations {

class BaseHandler {
public:
    // XP2 declaration 0x2d95600
    BaseHandler();
    // XP2 declaration 0x2d95620
    // XP2 declaration 0x2d96880
    virtual ~BaseHandler();
    // XP2 declaration 0x2d96840
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    virtual xp2::Type<"Localization::String"> GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2d96860
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    virtual xp2::Type<"Localization::String"> GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
private:
    GameCore::UnitOperationTypes m_eOperationType;  // 0x8
    unsigned int m_uiOperationTypeHash;  // 0xc
};

} // namespace xp2::GameCore::Unit::Operations
