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

namespace GameCore::Unit::Operations {

class Repair : public GameCore::Unit::Operations::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        GameCore::ImprovementTypes eImprovementType;
        // XP2 declaration 0x2daa710
        ClassParameters();
        void SetImprovement(GameCore::ImprovementTypes);
        GameCore::ImprovementTypes GetImprovement() const;
        // XP2 declaration 0x2daa1a0
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2daa160
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2daa1e0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x2daa220
        virtual AutoVariableString toString() const;
    };
public:
    // XP2 declaration 0x2daa0c0
    static void Register();
    // XP2 declaration 0x2daa0f0
    static GameCore::Unit::Operations::Repair * Create();
    // XP2 declaration 0x2daa6e0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2daa130
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2daa280
    Repair();
    // XP2 declaration 0x2daa2b0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2daa430
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2daa660
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2daa7e0
    virtual GameCore::Unit::Operations::Repair::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2daa7f0
    virtual const GameCore::Unit::Operations::Repair::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2daa590
    static bool MakeRequest(GameCore::ImprovementTypes improvement, GameCore::Unit::Operations::Request * pkRequest);
};

// Linux XP2 RVA 0x2daa6e0
inline Types::TypeHash Repair::GetOperationHash() {
    return Types::TypeHash::REPAIR;
}

// Linux XP2 RVA 0x2daa710
inline Repair::ClassParameters::ClassParameters() : eImprovementType(ImprovementTypes::NO_IMPROVEMENT) {}

inline Repair::ClassParameters * Repair::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const Repair::ClassParameters * Repair::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
