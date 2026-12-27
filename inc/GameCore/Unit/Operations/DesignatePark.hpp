#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::SharedParameters { struct Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "GameCore/SharedParameters/InstanceRef.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Operations/BaseHandler.hpp"
#include "GameCore/Unit/Operations/ResultsType.hpp"
#include "GameCore/Unit/Operations/Types/TypeHash.hpp"
#include "GameCore/UnitOperationTypes.hpp"

namespace GameCore::Unit::Operations {

class DesignatePark : public GameCore::Unit::Operations::BaseHandler {
    using ClassParameters = GameCore::SharedParameters::SingleLocation;
public:
    // XP2 declaration 0x2d9c480
    static void Register();
    // XP2 declaration 0x2d9c4b0
    static GameCore::Unit::Operations::DesignatePark * Create();
    // XP2 declaration 0x2d9c9b0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d9c4f0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9c520
    DesignatePark();
    // XP2 declaration 0x2d9c550
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d9c6c0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d9c920
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d9c9f0
    virtual GameCore::Unit::Operations::DesignatePark::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d9ca00
    virtual const GameCore::Unit::Operations::DesignatePark::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d9c830
    static GameCore::Unit::Operations::Request MakeRequest(int iX, int iY);
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9c9b0
inline Types::TypeHash DesignatePark::GetOperationHash() {
    return Types::TypeHash::DESIGNATE_PARK;
}

} // namespace GameCore::Unit::Operations
