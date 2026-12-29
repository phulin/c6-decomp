#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RemoveFeature.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP2 {

class RemoveFeature : public GameCore::Unit::Operations::RemoveFeature {
public:
    // XP2 declaration 0x2dc72b0
    static void Register();
    // XP2 declaration 0x2dc72e0
    static GameCore::Unit::Operations::XP2::RemoveFeature * Create();
    // XP2 declaration 0x2dc78b0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2dc7350
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2dc7380
    RemoveFeature();
    // XP2 declaration 0x2dc73b0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
};

} // namespace GameCore::Unit::Operations::XP2

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc78b0
inline Types::TypeHash RemoveFeature::GetOperationHash() {
    return Types::TypeHash::REMOVE_FEATURE;
}

} // namespace GameCore::Unit::Operations::XP2
