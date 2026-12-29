#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::SharedParameters { struct Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class SpreadReligion : public GameCore::Unit::Operations::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::Instance;
public:
    // XP2 declaration 0x2daccf0
    static void Register();
    // XP2 declaration 0x2dacd20
    static GameCore::Unit::Operations::SpreadReligion * Create();
    // XP2 declaration 0x2dadac0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dacd60
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dacd90
    SpreadReligion();
    // XP2 declaration 0x2dacdc0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2dad1f0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2da9d00
    virtual GameCore::Unit::Operations::SpreadReligion::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2da9d10
    virtual const GameCore::Unit::Operations::SpreadReligion::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2dadaa0
    static GameCore::Unit::Operations::Request MakeRequest();
protected:
    // XP2 declaration 0x2dad800
    virtual GameCore::City::Instance * GetEligibleTargetCity(const GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    // XP2 declaration 0x2dad960
    virtual GameCore::FixedPoint ComputePressure(const GameCore::Unit::Instance * pkUnit, bool bForeignCity) const;
};

// Linux XP2 RVA 0x2dadac0
inline Types::TypeHash SpreadReligion::GetOperationHash() {
    return Types::TypeHash::SPREAD_RELIGION;
}

inline SpreadReligion::ClassParameters * SpreadReligion::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const SpreadReligion::ClassParameters * SpreadReligion::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
