#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "Types/Vector.inl"

#include <algorithm>

namespace GameCore::AI {

template<class Choice>
bool TryToSubmitChoiceAndOption(Congress::Manager& congress, PlayerTypes player,
                                ResolutionTypes resolution, int option, Choice preferredChoice) {
    ::Types::Vector<Choice, ::Types::LinearAlloc::Default<1, 0>> possibleOptions;
    congress.GetPossibleResolutionTargets(player, resolution, possibleOptions);
    if (std::find(possibleOptions.begin(), possibleOptions.end(), preferredChoice) != possibleOptions.end()) {
        congress.SubmitResolutionDecision(player, resolution, preferredChoice, option);
        return true;
    }

    const unsigned short randomChoice = Game::GetInstance().GetRandNum(
        static_cast<unsigned short>(possibleOptions.size()), "Random congress resolution target");
    congress.SubmitResolutionDecisionFromUi(player, resolution, static_cast<Choice>(randomChoice), option);
    return false;
}

// Linux XP2 RVA 0x2037b10
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, DistrictTypes);
// Linux XP2 RVA 0x2037c20
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, FeatureTypes);
// Linux XP2 RVA 0x2037d30
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, GovernmentTypes);
// Linux XP2 RVA 0x2037e40
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, GreatPersonClassTypes);
// Linux XP2 RVA 0x2037f50
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, GreatWorkObjectTypes);
// Linux XP2 RVA 0x2038060
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, MinorCivBonusTypes);
// Linux XP2 RVA 0x2038170
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, PlayerTypes);
// Linux XP2 RVA 0x2038280
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, PolicyTypes);
// Linux XP2 RVA 0x2038390
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, ProjectTypes);
// Linux XP2 RVA 0x20384a0
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, ReligionTypes);
// Linux XP2 RVA 0x20385b0
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, ResourceTypes);
// Linux XP2 RVA 0x20386c0
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, YieldTypes);
// Linux XP2 RVA 0x20387d0
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, UnitPromotionClassTypes);
// Linux XP2 RVA 0x2038960
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, BuildingTypes);
// Linux XP2 RVA 0x2038a70
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, GovernorTypes);
// Linux XP2 RVA 0x2038b80
template bool TryToSubmitChoiceAndOption(Congress::Manager&, PlayerTypes, ResolutionTypes, int, UnitOperationTypes);

} // namespace GameCore::AI
