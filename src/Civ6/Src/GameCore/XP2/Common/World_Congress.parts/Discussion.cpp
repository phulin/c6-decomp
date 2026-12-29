#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ResolutionEffect.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "au/GameCore/Congress/Discussion.cpp.h"

#include <algorithm>

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c4e3c0
Discussion::Discussion() {
    eProposingPlayer = PlayerTypes::NO_PLAYER;
    vPossibleDiscussions.clear();
    eDiscussionPoint = DiscussionTypes::NO_DISCUSSION;
}

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c4e410
Discussion::Discussion(PlayerTypes target, PlayerTypes proposer) {
    iActivatedTurn = -1;
    eProposingPlayer = proposer;
    eTargetItem = static_cast<int>(target);
    vPossibleDiscussions.clear();
    eDiscussionPoint = DiscussionTypes::NO_DISCUSSION;
}

// Linux XP2 RVA 0x2c4e570
bool Discussion::IsVotingAllowed() const {
    return Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_1) ||
           Phase::Processor::IsCurrentTurnSegment(TurnSegmentTypes::TURNSEG_WORLDCONGRESS_2);
}

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c4e4d0
void Discussion::LogVotes(Interfaces::ILogFile1* log, PlayerTypes player, int numVotes) {
    if (log && log->IsEnabled())
        log->Message("%d, DISCUSSION VOTES, %s, %d, %d", Game::GetInstance().GetCurrentGameTurn(),
                     Definitions::GetDiscussionDefinitions().Find(uint(eDiscussionPoint))->GetDiscussionType(), player,
                     numVotes);
}

} // namespace GameCore::Congress

// Linux XP2 RVA 0x2c49c90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Congress::Discussion & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("Congress Discussion");
    return saveTo;
}
