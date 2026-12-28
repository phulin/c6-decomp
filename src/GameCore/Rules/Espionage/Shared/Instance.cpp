#include "FixedPointT.inl"
#include "GameCore/Rules/Espionage/Shared/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "Localization/Functions.hpp"
#include "au/GameCore/Rules/Espionage/Shared/Instance.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_CULTURE, YIELD_FAITH, YIELD_GOLD, YIELD_SCIENCE;
}

namespace GameCore::Rules::Espionage::Shared {


// Linux XP2 RVA 0x26ae240
void Instance::AwardCounterYield(GameCore::Unit::Instance* pkUnit, GameCore::PlayerTypes ePlayer) {
    if (!pkUnit || ePlayer == GameCore::PlayerTypes::NO_PLAYER) return;

    auto& player = GameCore::Context::Globals::GetPlayer(ePlayer);
    const int level = pkUnit->GetExperience().GetLevel();
    const auto& yields = GameCore::Definitions::GetYieldDefinitions();
    for (const auto* definition : yields) {
        const auto yield = static_cast<GameCore::YieldTypes>(definition->GetCollectionIndex());
        GameCore::FixedPoint amount = player.GetEspionage().GetCounterSpyYieldAwardPerLevel(yield);
        amount = GameCore::Rules::Economic::Get().AdjustForGameSpeed(amount);
        if (amount > 0) {
            amount *= level;
            if (yield == GameCore::YIELD_CULTURE) {
                player.EditCulture().ChangeCurrentCulturalProgress(amount);
                if (GameCore::Context::Globals::ObserverCanSeePlayer(ePlayer)) {
                    auto message = Localization::Lookup("LOC_KILL_CULTURE");
                    message << amount.AsInt();
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x45b517d6, static_cast<uint>(yield)),
                        pkUnit->GetComponentID(), pkUnit->GetLocation(), message);
                }
            } else if (yield == GameCore::YIELD_FAITH) {
                player.EditReligion().ChangeFaithBalance(amount);
                if (GameCore::Context::Globals::ObserverCanSeePlayer(ePlayer)) {
                    auto message = Localization::Lookup("LOC_KILL_FAITH");
                    message << amount.AsInt();
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x45b517d6, static_cast<uint>(yield)),
                        pkUnit->GetComponentID(), pkUnit->GetLocation(), message);
                }
            } else if (yield == GameCore::YIELD_GOLD) {
                player.EditTreasury().ChangeGoldBalance(amount);
                if (GameCore::Context::Globals::ObserverCanSeePlayer(ePlayer)) {
                    auto message = Localization::Lookup("LOC_WORLD_GOLD_INCREASE_FLOATER");
                    message << amount.AsInt();
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x45b517d6, static_cast<uint>(yield)),
                        pkUnit->GetComponentID(), pkUnit->GetLocation(), message);
                }
            } else if (yield == GameCore::YIELD_SCIENCE) {
                player.EditTechs().ChangeCurrentResearchProgress(amount);
                if (GameCore::Context::Globals::ObserverCanSeePlayer(ePlayer)) {
                    auto message = Localization::Lookup("LOC_KILL_SCIENCE");
                    message << amount.AsInt();
                    GameCore::Reporting::Event::Send(
                        GameCore::Reporting::Event::Type(0x45b517d6, static_cast<uint>(yield)),
                        pkUnit->GetComponentID(), pkUnit->GetLocation(), message);
                }
            }
        }
    }
}

} // namespace GameCore::Rules::Espionage::Shared

namespace GameCore::Rules::Espionage::Shared {

}

namespace GameCore::Rules::Espionage::Shared {

Instance::Instance() = default;

} // namespace GameCore::Rules::Espionage::Shared
