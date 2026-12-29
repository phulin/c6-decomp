#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct ProcessingData; }
namespace GameCore::Unit::Operations { struct StartData; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations {

class ExecuteScript : public GameCore::Unit::Operations::BaseHandler {
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        ::Data::TypedVariantMap kParameters;
        // XP2 declaration 0x2d9d1b0
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2d9d160
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x2d9d1f0
        virtual bool Read(const ::Data::TypedVariantMap & kInParameters);
    };
protected:
    int m_iTurnDuration;
    int m_iTurnsActive;
public:
    // XP2 declaration 0x2d9d0c0
    static void Register();
    // XP2 declaration 0x2d9d0f0
    static GameCore::Unit::Operations::ExecuteScript * Create();
    // XP2 declaration 0x2d9d630
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d9d130
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9d210
    ExecuteScript();
    // XP2 declaration 0x2d9d240
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d9d280
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d9d4f0
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2d9d530
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2d9d580
    virtual bool TurnStartCheck(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d9d590
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d9d760
    virtual GameCore::Unit::Operations::ExecuteScript::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d9d770
    virtual const GameCore::Unit::Operations::ExecuteScript::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
protected:
    // XP2 declaration 0x2d9d360
    bool TryScriptCallback(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, const char * sCallbackFunctionName);
};

// Linux XP2 RVA 0x2d9d630
inline Types::TypeHash ExecuteScript::GetOperationHash() {
    return Types::TypeHash::EXECUTE_SCRIPT;
}

inline ExecuteScript::ClassParameters * ExecuteScript::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const ExecuteScript::ClassParameters * ExecuteScript::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}
