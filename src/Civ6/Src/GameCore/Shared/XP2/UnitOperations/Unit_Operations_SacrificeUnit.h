#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class UnitID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::SharedParameters { struct Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP3 {

class SacrificeUnit : public GameCore::Unit::Operations::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2dab700
    static void Register();
    // XP2 declaration 0x2dab730
    static GameCore::Unit::Operations::XP3::SacrificeUnit * Create();
    // XP2 declaration 0x2dac1d0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dab770
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dab7a0
    SacrificeUnit();
    // XP2 declaration 0x2dab7d0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2dabc80
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dac010
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2dac3a0
    virtual GameCore::Unit::Operations::XP3::SacrificeUnit::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2dac3b0
    virtual const GameCore::Unit::Operations::XP3::SacrificeUnit::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2dabe90
    static GameCore::Unit::Operations::Request MakeRequest();
    // XP2 declaration 0x2dabeb0
    static bool MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2dabf50
    static bool MakeRequest(const GameCore::PlotCoord & kWhere, GameCore::Unit::Operations::Request * pkRequest);
protected:
    // XP2 declaration 0x2dabb40
    bool IsValidTile(GameCore::PlotCoord kTile, const GameCore::Unit::Instance * pkUnit) const;
};

// Linux XP2 RVA 0x2dac1d0
inline GameCore::Unit::Operations::Types::TypeHash SacrificeUnit::GetOperationHash() {
    return Types::TypeHash::SOOTHSAYER_SACRIFICE;
}

} // namespace GameCore::Unit::Operations::XP3

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

namespace GameCore::Unit::Operations::XP3 {
inline XP3::SacrificeUnit::ClassParameters * SacrificeUnit::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations::XP3 {
inline const XP3::SacrificeUnit::ClassParameters * SacrificeUnit::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations::XP3 {
inline bool SacrificeUnit::MakeRequest(GameCore::Player::UnitID kUnitID, GameCore::Unit::Operations::Request * pkRequest) {
    const auto * pkHandler = static_cast<const SacrificeUnit *>(
        Manager::Get().GetHandlerFromHash(Types::TypeHash::SOOTHSAYER_SACRIFICE));
    if (!pkHandler) return false;
    pkRequest->eOperation = pkHandler->GetType();
    pkRequest->pkParameters = pkHandler->MakeParameters();
    return true;
}
}
