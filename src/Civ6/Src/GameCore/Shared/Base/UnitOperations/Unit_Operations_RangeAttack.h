#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Player::Visibility { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::SharedParameters { struct Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct ProcessingData; }
namespace GameCore::Unit::Operations { struct Request; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"

namespace GameCore::Unit::Operations {

class RangeAttack : public GameCore::Unit::Operations::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2da6c20
    static void Register();
    // XP2 declaration 0x2da6c50
    static GameCore::Unit::Operations::RangeAttack * Create();
    // XP2 declaration 0x2da7770
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2da6c90
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da6cc0
    RangeAttack();
    // XP2 declaration 0x2da6cf0
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2da6de0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2da7530
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2da7800
    virtual GameCore::Unit::Operations::RangeAttack::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2da7810
    virtual const GameCore::Unit::Operations::RangeAttack::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2da7470
    static bool MakeRequest(const GameCore::PlotCoord & kLocation, GameCore::Unit::Operations::Request * pkRequest);
protected:
    // XP2 declaration 0x2da6d80
    virtual bool HasNecessaryVisionOfPlot(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Player::Visibility::Instance & kPlayerVis, GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation, GameCore::PlotCoord kTargetLocation, int iRange, bool bIndirectFire) const;
};

// Linux XP2 RVA 0x2da7770
inline Types::TypeHash RangeAttack::GetOperationHash() {
    return Types::TypeHash::RANGE_ATTACK;
}

inline RangeAttack::ClassParameters * RangeAttack::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const RangeAttack::ClassParameters * RangeAttack::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
