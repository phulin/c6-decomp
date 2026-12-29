#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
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

namespace GameCore::Unit::Operations::XP1 {

class SpyFomentUnrest : public GameCore::Unit::Operations::SpyBaseHandler {
public:
    // XP2 declaration 0x2dbcea0
    static void Register();
    // XP2 declaration 0x2dbced0
    static GameCore::Unit::Operations::XP1::SpyFomentUnrest * Create();
    // XP2 declaration 0x20b3e30
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dbcf40
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dbcf70
    SpyFomentUnrest();
    // XP2 declaration 0x2dbcfa0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2dbd0f0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dbd1e0
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dbd200
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dbd210
    virtual bool TurnStartCheck(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2dbd290
    virtual int GetTimeToComplete(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dbd2c0
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dbd380
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2dbddb0
    virtual bool Deactivate(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode);
private:
    // XP2 declaration 0x2dbd410
    virtual void ResolveOperation(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2dbdca0
    virtual void ResolveFomentUnrest(GameCore::Unit::Instance * pkUnit, GameCore::City::Instance * pkCity);
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x20b3e30
inline Types::TypeHash SpyFomentUnrest::GetOperationHash() {
    return Types::TypeHash::SPY_FOMENT_UNREST;
}

} // namespace GameCore::Unit::Operations::XP1
