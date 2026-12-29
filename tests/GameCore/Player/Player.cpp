#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include <cassert>

int main() {
    using namespace GameCore;
    using namespace GameCore::Player;
    IInstance player;
    assert(player.GetComponentCount() == 0 && player.GetAIComponentCount() == 0);
    assert(!player.GetComponentByIndex(0) && !player.EditAIComponentByIndex(0));

    MissionHistoryRecord mission;
    assert(mission.m_eOperation == UnitOperationTypes::NO_OPERATION);
    assert(mission.m_eTargetPlayer == PlayerTypes::NO_PLAYER && mission.m_uiTargetCityID == 0);
    assert(mission.m_iCompletionTurn == -1 && mission.m_iLevelAfterMission == 1);
    assert(mission.m_eInitialResult == Rules::EspionageResultTypes::NO_ESPIONAGE_RESULT);
    assert(mission.m_eEscapeResult == Rules::EspionageResultTypes::NO_ESPIONAGE_RESULT);

    ComponentID id;
    assert(!id.IsValid());
    id.SetID(0);
    assert(!id.IsValid());
    id.SetOwner(PlayerTypes{0});
    assert(id.IsValid());
    id.SetType(ComponentID::PLAYER_CONGRESS);
    assert(id.GetType() == ComponentID::PLAYER_CONGRESS);
    id.SetID(ComponentID::INVALID_ID);
    assert(!id.IsValid());

    PromiseData promise;
    assert(promise.m_TurnMade == 0 && promise.m_TurnBroken == -1);
    assert(!promise.m_bPromiseSkipped && !promise.m_bPromiseBroken);
    assert(!promise.m_bPromiseBrokenNotificationSent && !promise.m_bPromiseReportRepeatOffense);
    assert(IncursionData().m_TurnMade == 0);

    HeroClaimData hero;
    assert(hero.m_eHeroClass == HeroClassTypes::NO_HERO_CLASS && hero.m_iClaimTurn == -1);
    assert(hero.m_eClaimEra == EraTypes::NO_ERA && hero.m_eLastAppearanceEra == EraTypes::NO_ERA);
    GreatWorkObjectTourismModifier tourism;
    assert(tourism.m_eGreatWorkObjectType == GreatWorkObjectTypes::NO_GREATWORKOBJECTTYPE);
    assert(tourism.m_iTourismMod == 0 && !tourism.m_bNoTourism);
}
