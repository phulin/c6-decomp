#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct ProcessingData; }
namespace GameCore::Unit::Operations { struct StartData; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyBaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class SpyZombify : public GameCore::Unit::Operations::SpyBaseHandler {
public:
    // XP2 declaration 0x2db63b0
    static void Register();
    // XP2 declaration 0x2db63e0
    static GameCore::Unit::Operations::SpyZombify * Create();
    // XP2 declaration 0x2db76a0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2db6450
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2db6480
    SpyZombify();
    // XP2 declaration 0x2db64b0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2db66c0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2db6800
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2db6820
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2db6830
    virtual bool TurnStartCheck(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2db6910
    virtual int GetTimeToComplete(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2db6940
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2db6a00
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2db7620
    virtual bool Deactivate(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode);
protected:
    // XP2 declaration 0x2db6aa0
    virtual void ResolveOperation(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2db7340
    virtual void SpawnSomeZombies(GameCore::Unit::Instance * pkUnit);
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db76a0
inline GameCore::Unit::Operations::Types::TypeHash SpyZombify::GetOperationHash() {
    return Types::TypeHash::SPY_ZOMBIFY;
}

} // namespace GameCore::Unit::Operations
