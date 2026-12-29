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

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyBaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP1 {

class SpyFabricateScandal : public GameCore::Unit::Operations::SpyBaseHandler {
    using AffectedPlayerList = eastl::vector<GameCore::PlayerTypes, eastl::allocator>;
public:
    // XP2 declaration 0x2dbae70
    static void Register();
    // XP2 declaration 0x2dbaea0
    static GameCore::Unit::Operations::XP1::SpyFabricateScandal * Create();
    // XP2 declaration 0x20b3d90
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dbaf10
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dbaf40
    SpyFabricateScandal();
    // XP2 declaration 0x2dbaf70
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2dbb0e0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dbb1d0
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dbb1f0
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2dbb200
    virtual bool TurnStartCheck(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2dbb2b0
    virtual int GetTimeToComplete(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dbb2e0
    virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2dbb3a0
    virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2dbc800
    virtual bool Deactivate(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode);
private:
    // XP2 declaration 0x2dbb420
    virtual void ResolveOperation(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2dbbec0
    virtual GameCore::Unit::Operations::XP1::SpyFabricateScandal::AffectedPlayerList RemoveGovernors(GameCore::Unit::Instance * pkUnit, GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2dbbe70
    virtual bool HasEnvoysToRemove(const GameCore::Unit::Instance * pkUnit, const GameCore::City::Instance * pkCity) const;
    // XP2 declaration 0x2dbbfc0
    virtual GameCore::Unit::Operations::XP1::SpyFabricateScandal::AffectedPlayerList RemoveEnvoys(GameCore::Unit::Instance * pkUnit, GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2dbc1b0
    virtual GameCore::Unit::Operations::XP1::SpyFabricateScandal::AffectedPlayerList DistributeEnvoyRemoval(GameCore::PlayerTypes eCSPlayer, GameCore::PlayerTypes eSpyPlayer, int iNumToRemove);
};

} // namespace GameCore::Unit::Operations::XP1

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x20b3d90
inline Types::TypeHash SpyFabricateScandal::GetOperationHash() {
    return Types::TypeHash::SPY_FABRICATE_SCANDAL;
}

} // namespace GameCore::Unit::Operations::XP1
