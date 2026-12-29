#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class UnitID; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class FoundCity : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d9e0d0
    static void Register();
    // XP2 declaration 0x2d9e100
    static GameCore::Unit::Operations::FoundCity * Create();
    // XP2 declaration 0x2d9e790
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d9e140
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9e170
    FoundCity();
    // XP2 declaration 0x2d9e1a0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d9e2b0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d9e6f0
    static bool MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest);
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9e790
inline Types::TypeHash FoundCity::GetOperationHash() {
    return Types::TypeHash::FOUND_CITY;
}

} // namespace GameCore::Unit::Operations
