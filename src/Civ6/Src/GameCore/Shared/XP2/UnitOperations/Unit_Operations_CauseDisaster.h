#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { struct PossibleEvent; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class UnitID; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit::Operations { struct Node; }
namespace GameCore::Unit::Operations { struct Operation; }
namespace GameCore::Unit::Operations { struct Request; }
namespace GameCore::Unit::Operations { struct StartData; }

#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Unit::Operations::XP3 {

class CauseDisaster : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d99400
    static void Register();
    // XP2 declaration 0x2d99430
    static GameCore::Unit::Operations::XP3::CauseDisaster * Create();
    // XP2 declaration 0x2d999b0
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d99470
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d994a0
    CauseDisaster();
    // XP2 declaration 0x2d994d0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d996b0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d99910
    static bool MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest);
protected:
    // XP2 declaration 0x2d998d0
    GameCore::Game::PossibleEvent & ChooseEvent(GameCore::Game::PossibleEventList & kPossibleEvents);
};

} // namespace GameCore::Unit::Operations::XP3

namespace GameCore::Unit::Operations::XP3 {

// Linux XP2 RVA 0x2d999b0
inline GameCore::Unit::Operations::Types::TypeHash CauseDisaster::GetOperationHash() {
    return Types::TypeHash::CAUSE_DISASTER;
}

} // namespace GameCore::Unit::Operations::XP3
