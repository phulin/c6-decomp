#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Operation; }

#include "GameCore/Unit/Operations/ResultsType.hpp"
#include "GameCore/Unit/Operations/TeleportToCity.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit::Operations::XP1 {

class TeleportToCity : public GameCore::Unit::Operations::TeleportToCity {
public:
    // XP2 declaration 0x2dc1c10
    static void Register();
    // XP2 declaration 0x2dc1c40
    static GameCore::Unit::Operations::XP1::TeleportToCity * Create();
    // XP2 declaration 0x2dc1ff0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc1cb0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc1ce0
    TeleportToCity();
    // XP2 declaration 0x2dc1d10
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc1ff0
inline Types::TypeHash TeleportToCity::GetOperationHash() {
    return Types::TypeHash::TELEPORT_TO_CITY;
}

} // namespace GameCore::Unit::Operations::XP1
