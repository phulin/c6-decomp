#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpreadReligion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP2 {

class SpreadReligion : public GameCore::Unit::Operations::SpreadReligion {
public:
    // XP2 declaration 0x2dc8550
    static void Register();
    // XP2 declaration 0x2dc8580
    static GameCore::Unit::Operations::XP2::SpreadReligion * Create();
    // XP2 declaration 0x2dc8cc0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc85f0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc8620
    SpreadReligion();
    // XP2 declaration 0x2dc8650
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
};

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc8cc0
inline Types::TypeHash SpreadReligion::GetOperationHash() {
    return Types::TypeHash::SPREAD_RELIGION;
}

} // namespace GameCore::Unit::Operations::XP2
