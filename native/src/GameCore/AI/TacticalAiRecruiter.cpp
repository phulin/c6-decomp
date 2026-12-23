#include "Types/Vector.inl"

#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/TacticalAiRecruiter.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_EXPLORER;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21a3d10
bool TacticalAiRecruiter::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    auto it = availableUnits.begin();
    while (it != availableUnits.end()) {
        if ((*it)->GetGreatPerson().IsGreatPerson() && !(*it)->IsDelayedDeath()) {
            ++it;
            continue;
        }

        if ((*it)->GetAIType() < GameCore::UnitAITypes::UNITAI_EXPLORE ||
            (*it)->IsDelayedDeath() || !(*it)->GetLocation().IsValid() ||
            (*it)->GetActionCharges() > 0) {
            it = availableUnits.erase(it);
            continue;
        }

        if ((*it)->GetAIType() == GameCore::UnitAITypes::UNITAI_EXPLORE &&
            (*it)->GetDefinition()->GetPseudoYieldReference() != nullptr &&
            (*it)->GetDefinition()->GetPseudoYieldReference()->GetCollectionIndex() ==
                static_cast<uint32>(GameCore::PSEUDOYIELD_UNIT_EXPLORER)) {
            if ((*it)->GetBarbarianTribeIndex() >= 0 &&
                GameCore::Barbarian::Manager::Get().GetRampageTarget(
                    (*it)->GetBarbarianTribeIndex()) != GameCore::PlayerTypes::NO_PLAYER) {
                ++it;
                continue;
            }

            it = availableUnits.erase(it);
            continue;
        }

        if ((*it)->GetParkCharges() > 0) {
            const GameCore::Player::Instance & playerOwner =
                GameCore::Player::Manager::GetInstance().GetPlayer((*it)->GetOwner());
            if (playerOwner.GetCultureAI().GetBestParkSpot() >= 0) {
                it = availableUnits.erase(it);
                continue;
            }
        } else if ((*it)->GetDefinition()->IsSpy()) {
            it = availableUnits.erase(it);
            continue;
        }

        ++it;
    }

    return availableUnits.size() != 0;
}

} // namespace GameCore::AI
