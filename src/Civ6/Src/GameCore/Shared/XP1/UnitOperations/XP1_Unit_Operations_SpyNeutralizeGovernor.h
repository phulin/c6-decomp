#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Governor { class Instance; }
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

class SpyNeutralizeGovernor : public GameCore::Unit::Operations::SpyBaseHandler {
public:
    // XP2 declaration 0x2dbe8d0
    static void Register();
    // XP2 declaration 0x2dbe900
    static GameCore::Unit::Operations::XP1::SpyNeutralizeGovernor * Create();
    // XP2 declaration 0x20b3e90
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dbe970
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dbe9a0
    SpyNeutralizeGovernor();
    // XP2 declaration 0x2dbe9d0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2dbeb80
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dbec70
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dbec90
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dbeca0
    virtual bool TurnStartCheck(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2dbed50
    virtual int GetTimeToComplete(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dbed80
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dbee40
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2dbf940
    virtual bool Deactivate(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode);
private:
    // XP2 declaration 0x2dbee90
    virtual void ResolveOperation(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2dbf830
    virtual const GameCore::Governor::Instance * NeutralizeGovernor(const GameCore::City::Instance * pkCity, const GameCore::Unit::Instance * pkSpy, int iDuration);
    // XP2 declaration 0x2dbf8c0
    virtual const GameCore::Governor::Instance * GetEnemyGovernor(const GameCore::City::Instance * pkCity) const;
    // XP2 declaration 0x2dbf8f0
    virtual int GetNeutralizationDuration(const GameCore::Unit::Instance * pkUnit) const;
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x20b3e90
inline Types::TypeHash SpyNeutralizeGovernor::GetOperationHash() {
    return Types::TypeHash::SPY_NEUTRALIZE_GOVERNOR;
}

} // namespace GameCore::Unit::Operations::XP1
