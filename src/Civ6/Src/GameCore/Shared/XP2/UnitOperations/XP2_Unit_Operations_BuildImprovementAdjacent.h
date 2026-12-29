#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"

namespace GameCore::Unit::Operations::XP2 {

class BuildImprovementAdjacent : public GameCore::Unit::Operations::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
        GameCore::ImprovementTypes eImprovementType;
        // XP2 declaration 0x2dc3ba0
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2dc3b50
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2dc3bf0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x2dc3c50
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x2dc3ab0
    static void Register();
    // XP2 declaration 0x2dc3ae0
    static GameCore::Unit::Operations::XP2::BuildImprovementAdjacent * Create();
    // XP2 declaration 0x2dc5180
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc3b20
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc3cc0
    BuildImprovementAdjacent();
    // XP2 declaration 0x2dc3cf0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2dc4730
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dc4c60
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2dc5280
    virtual GameCore::Unit::Operations::XP2::BuildImprovementAdjacent::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2dc5290
    virtual const GameCore::Unit::Operations::XP2::BuildImprovementAdjacent::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2dc4b70
    static bool MakeRequest(GameCore::ImprovementTypes eImprovement, const GameCore::PlotCoord & kTargetLocation, GameCore::Unit::Operations::Request * pkRequest);
};

// Linux XP2 RVA 0x2dc5180
inline Types::TypeHash BuildImprovementAdjacent::GetOperationHash() {
    return Types::TypeHash::BUILD_IMPROVEMENT_ADJACENT;
}

inline BuildImprovementAdjacent::ClassParameters * BuildImprovementAdjacent::EditParameters(
    SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations::XP2 {
inline const BuildImprovementAdjacent::ClassParameters * BuildImprovementAdjacent::GetParameters(
    const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
