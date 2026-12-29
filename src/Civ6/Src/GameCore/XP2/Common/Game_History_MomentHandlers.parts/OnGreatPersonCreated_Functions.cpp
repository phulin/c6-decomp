#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Reconstruction/inc/GameCore/Game/History/OnGreatPersonCreated/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
    if (!pkUnit->GetGreatPerson().GetIndividualDefinition()) return;
    const auto* era = pkUnit->GetGreatPerson().GetIndividualDefinition()->GetEraReference();
    const auto* personClass = pkUnit->GetGreatPerson().GetIndividualDefinition()->GetGreatPersonClassReference();
    if (!era || !personClass) return;
    if (personClass->IsAvailableInTimeline()) {
        MomentTypes type;
        if (iPatronagePercent > 49 && ePatronageYield == YIELD_FAITH) {
            type = MomentTypes::MOMENT_GREAT_PERSON_CREATED_PATRONAGE_FAITH_OVER_HALF;
        } else if (iPatronagePercent > 49 && ePatronageYield == YIELD_GOLD) {
            type = MomentTypes::MOMENT_GREAT_PERSON_CREATED_PATRONAGE_GOLD_OVER_HALF;
        } else {
            const auto personEra = static_cast<EraTypes>(era->GetCollectionIndex());
            if (personEra != EraTypes::NO_ERA) {
                const auto current = Eras::Get().GetCurrentEra();
                type = Rules::Era::Get().GetMaxEra(current, personEra) == personEra
                           ? MomentTypes::MOMENT_GREAT_PERSON_CREATED_GAME_ERA
                           : MomentTypes::MOMENT_GREAT_PERSON_CREATED_PAST_ERA;
            } else {
                type = MomentTypes::MOMENT_GREAT_PERSON_CREATED_PAST_ERA;
            }
        }
        Moment moment(type, pkUnit->GetOwner(), pkUnit->GetLocation());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL, pkUnit->GetGreatPerson().GetIndividualDefinition()->GetCollectionIndex());
        history.HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History::OnGreatPersonCreated
