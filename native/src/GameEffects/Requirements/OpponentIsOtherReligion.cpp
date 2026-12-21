#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Requirements/OpponentIsOtherReligion.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237b520
const char * OpponentIsOtherReligion::GetTypeName() {
    return "REQUIREMENT_OPPONENT_IS_OTHER_RELIGION";
}

// Linux XP2 RVA 0x237b530
void OpponentIsOtherReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237b6a0
bool OpponentIsOtherReligion::ArePlayersFollowingDifferentReligions(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2) {
    const auto& first = GameCore::Context::Globals::GetPlayer(ePlayer1);
    const auto& second = GameCore::Context::Globals::GetPlayer(ePlayer2);
    const auto following = [](const GameCore::Player::Instance& player) {
        const auto created = player.GetReligion().GetReligionTypeCreated();
        return created == GameCore::ReligionTypes::NO_RELIGION
            ? player.GetReligion().GetReligionInMajorityOfCities() : created;
    };
    const auto a = following(first);
    const auto b = following(second);
    return a != GameCore::ReligionTypes::NO_RELIGION && b != GameCore::ReligionTypes::NO_RELIGION && a != b;
}

} // namespace GameEffects::Requirements
