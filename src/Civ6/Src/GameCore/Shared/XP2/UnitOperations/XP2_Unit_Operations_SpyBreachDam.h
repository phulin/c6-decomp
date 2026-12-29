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

namespace GameCore::Unit::Operations::XP2 {

class SpyBreachDam : public GameCore::Unit::Operations::SpyBaseHandler {
public:
    // XP2 declaration 0x2dc8cf0
    static void Register();
    // XP2 declaration 0x2dc8d20
    static GameCore::Unit::Operations::XP2::SpyBreachDam * Create();
    // XP2 declaration 0x2dc9ee0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc8d90
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc8dc0
    SpyBreachDam();
    // XP2 declaration 0x2dc8df0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2dc9020
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dc9180
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dc91a0
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dc91b0
    virtual bool TurnStartCheck(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2dc9260
    virtual int GetTimeToComplete(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dc9290
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dc9350
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2dc9d40
    virtual bool Deactivate(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode);
private:
    // XP2 declaration 0x2dc9370
    virtual void ResolveOperation(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2dc9c00
    virtual void ResolveBreachDam(GameCore::Unit::Instance * pkUnit, GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2dc9dc0
    virtual bool HasDamToBreach(const GameCore::Unit::Instance * pkUnit, const GameCore::City::Instance * pkCity) const;
};

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc9ee0
inline Types::TypeHash SpyBreachDam::GetOperationHash() {
    return Types::TypeHash::SPY_BREACH_DAM;
}

} // namespace GameCore::Unit::Operations::XP2
