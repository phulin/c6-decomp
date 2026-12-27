#include "GameCore/Definition/GreatPersonIndividual.inl"
#include "GameCore/Game/History/OnGreatPersonCreated/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Game/History/OnGreatPersonCreated/Functions.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_FAITH;
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::Game::History::OnGreatPersonCreated {

// Linux XP2 RVA 0x29e1950
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnGreatPersonCreated.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e19c0
void HandleSignal(const Unit::Instance* pkUnit,
                  GreatPersonIndividualTypes eIndividualType,
                  YieldTypes ePatronageYield,
                  int iPatronagePercent) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    if (!pkUnit) return;
    const auto* individual = pkUnit->GetGreatPerson().GetIndividualDefinition();
    if (!individual) return;
    const auto* era = individual->GetEraReference();
    const auto* personClass = individual->GetGreatPersonClassReference();
    if (!era || !personClass) return;
    if (personClass->IsAvailableInTimeline()) {
        MomentTypes type;
        if (iPatronagePercent >= 50 && ePatronageYield == YIELD_FAITH) {
            type = MomentTypes::MOMENT_GREAT_PERSON_CREATED_PATRONAGE_FAITH_OVER_HALF;
        } else if (iPatronagePercent >= 50 && ePatronageYield == YIELD_GOLD) {
            type = MomentTypes::MOMENT_GREAT_PERSON_CREATED_PATRONAGE_GOLD_OVER_HALF;
        } else {
            const auto personEra = static_cast<EraTypes>(era->GetCollectionIndex());
            if (personEra == EraTypes::NO_ERA) {
                type = MomentTypes::MOMENT_GREAT_PERSON_CREATED_PAST_ERA;
            } else {
                const auto current = Eras::Get().GetCurrentEra();
                type = Rules::Era::Get().GetMaxEra(current, personEra) == personEra
                           ? MomentTypes::MOMENT_GREAT_PERSON_CREATED_GAME_ERA
                           : MomentTypes::MOMENT_GREAT_PERSON_CREATED_PAST_ERA;
            }
        }
        Moment moment(type, pkUnit->GetOwner(), pkUnit->GetLocation());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL, individual->GetCollectionIndex());
        history.HandleMoment(moment);
    }
}

// Linux XP2 RVA 0x29e1b50
void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnGreatPersonCreated.Unsubscribe(handle);
    handle.clear();
}

} // namespace GameCore::Game::History::OnGreatPersonCreated
