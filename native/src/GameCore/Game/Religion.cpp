#include "GameCore/Game/Religion.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a170a0
bool Religion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    const auto& classes = GameCore::Definitions::GetBeliefClassDefinitions();
    const auto* belief = GameCore::Definitions::GetBeliefDefinitions().At(std::uint32_t(eBelief));
    if (!belief) return false;
    const auto count = GetNumBeliefsOfClass(belief->GetBeliefClassTypeHash(), eReligion);
    const auto index = belief->GetBeliefClassTypeReference()->GetCollectionIndex();
    return count >= classes.At(index)->GetMaxInReligion();
}

} // namespace GameCore::Game
