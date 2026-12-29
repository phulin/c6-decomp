#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Espionage_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyZombify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Reconstruction/src/Localization/Functions.hpp"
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

Instance::Instance() = default;

} // namespace GameCore::Rules::Espionage::Shared
