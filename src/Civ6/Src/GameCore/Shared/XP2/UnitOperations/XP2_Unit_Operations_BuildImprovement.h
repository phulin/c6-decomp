#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::Map::Plot { class Instance; }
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

class BuildImprovement : public GameCore::Unit::Operations::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        GameCore::ImprovementTypes eImprovementType;
        // XP2 declaration 0x2dc2100
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2dc20c0
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2dc2140
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x2dc2180
        virtual bool Write(::Data::TypedVariantMap & kParameters) const;
        // XP2 declaration 0x2dc21a0
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x2dc2020
    static void Register();
    // XP2 declaration 0x2dc2050
    static GameCore::Unit::Operations::XP2::BuildImprovement * Create();
    // XP2 declaration 0x2dc3950
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc2090
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc2200
    BuildImprovement();
    // XP2 declaration 0x2dc2230
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2dc32f0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2dc38b0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2dc3a30
    virtual GameCore::Unit::Operations::XP2::BuildImprovement::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2dc3a40
    virtual const GameCore::Unit::Operations::XP2::BuildImprovement::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2dc37f0
    static bool MakeRequest(GameCore::ImprovementTypes improvement, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2dc3740
    static GameCore::ImprovementTypes GetRequestImprovementType(const GameCore::Unit::Operations::Request & kOperationRequest);
    // XP2 declaration 0x2dc31b0
    static GameCore::ImprovementTypes GetBestValidImprovement(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x2dc3760
    virtual void SetAsRequestImprovementType(GameCore::Unit::Operations::Request * pkOperationRequest, GameCore::ImprovementTypes improvement) const;
};

// Linux XP2 RVA 0x2dc3950
inline Types::TypeHash BuildImprovement::GetOperationHash() {
    return Types::TypeHash::BUILD_IMPROVEMENT;
}

} // namespace GameCore::Unit::Operations::XP2

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

namespace GameCore::Unit::Operations::XP2 {
inline ImprovementTypes BuildImprovement::GetRequestImprovementType(const Request & kOperationRequest) {
    const auto *parameters = static_cast<const ClassParameters *>(kOperationRequest.pkParameters.get());
    return parameters ? parameters->eImprovementType : ImprovementTypes::NO_IMPROVEMENT;
}
}

namespace GameCore::Unit::Operations::XP2 {
inline BuildImprovement::ClassParameters * BuildImprovement::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations::XP2 {
inline const BuildImprovement::ClassParameters * BuildImprovement::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
