#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_Pillage.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Operations/XP2/Pillage.cpp.h"

namespace GameCore { extern YieldTypes YIELD_CULTURE, YIELD_FAITH, YIELD_GOLD, YIELD_SCIENCE; }

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc6cd0
void Pillage::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc6dd0
bool Pillage::CanStart(const GameCore::Unit::Instance * pkUnit,
    const GameCore::Unit::Operations::Operation &, const GameCore::Map::Plot::Instance * pkPlot,
    bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    if (!pkUnit || !pkPlot) return false;
    if (!GameCore::Rules::Combat::Get().CanPillage(pkUnit)) return false;
    if (pkPlot->IsImpassable()) return false;

    if (pkPlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
        const auto & player = GameCore::Context::Globals::GetPlayer(pkUnit->GetOwner());
        if (!player.IsAtWarWith(pkPlot->GetOwner())) return false;

        if (pkUnit->IsBarbarian()) {
            const auto * tribe = GameCore::Barbarian::Manager::Edit().GetTribe(
                pkUnit->GetBarbarianTribeIndex());
            if (tribe && tribe->GetPlayerBribeTurnsRemaining(pkPlot->GetOwner()) > 0 &&
                !GameCore::Barbarian::Manager::Get().GetClansManager().IsClanExcludeUnitType(
                    pkUnit->GetType())) return false;
        }
    }

    if (!pkUnit->CanMove()) return false;

    const auto improvement = pkPlot->GetImprovementType();
    if (improvement == static_cast<GameCore::ImprovementTypes>(-1)) {
        const auto * district = GameCore::City::CManager::GetDistrictAt(pkPlot->GetLocation());
        if (!district) return false;

        const auto * definition = GameCore::Definitions::GetDistrictDefinitions().At(
            static_cast<unsigned>(district->GetType()));
        if (definition->IsInternalOnly() || !district->IsComplete()) return false;
        const bool eligible = !district->IsPillaged();
        if (!eligible) return false;
    } else {
        if (pkPlot->IsImprovementPillaged()) return false;

        if (GameCore::Barbarian::Manager::Get().GetClansManager().IsActive()) {
            const auto barbarianCamp = GameCore::Context::Globals::GetMap()
                ->GetImprovementBuilder().GetBarbarianCampImprovement();
            if (barbarianCamp == improvement) return false;
        }
    }

    if (bIsExclusionTest) return true;

    if (pkResults) {
        const auto plunderType = GameCore::Combat::Manager::GetPlunderType(
            pkUnit, pkPlot->GetLocation());
        for (int i = 0; i < static_cast<int>(PlunderTypes::NUM_PLUNDER_TYPES); ++i) {
            const auto type = static_cast<PlunderTypes>(i);
            int amount = 0;
            if (type == plunderType) {
                if (plunderType == PlunderTypes::PLUNDER_HEAL)
                    amount = GameCore::Combat::Manager::GetPlunderAmount(pkUnit, pkPlot->GetLocation(), false);
                else
                    amount = GameCore::Combat::Manager::GetPlunderAmount(pkUnit, pkPlot->GetLocation(), true);
            }
            if (type == PlunderTypes::PLUNDER_HEAL)
                amount += GameCore::Combat::Manager::GetAdditionalPlunderAmounts(pkUnit, pkPlot->GetLocation(), false, type);
            else
                amount += GameCore::Combat::Manager::GetAdditionalPlunderAmounts(pkUnit, pkPlot->GetLocation(), true, type);
            if (amount > 0) {
                auto text = Localization::Lookup("LOC_OPERATION_HARVEST_YIELDS_RESOURCE_AMOUNT");
                text << amount;
                auto yield = YieldTypes::NO_YIELD;
                switch (type) {
                case PlunderTypes::PLUNDER_CULTURE: yield = YIELD_CULTURE; break;
                case PlunderTypes::PLUNDER_SCIENCE: yield = YIELD_SCIENCE; break;
                case PlunderTypes::PLUNDER_GOLD: yield = YIELD_GOLD; break;
                case PlunderTypes::PLUNDER_FAITH: yield = YIELD_FAITH; break;
                case PlunderTypes::PLUNDER_HEAL:
                    text << "[ICON_Damaged]";
                    text << "LOC_TECH_FILTER_HEALTH";
                    break;
                default: break;
                }
                if (yield != GameCore::YieldTypes::NO_YIELD) {
                    text << GameCore::Definitions::GetYieldDefinitions().Find(static_cast<unsigned>(yield))->GetIconString();
                    text << GameCore::Definitions::GetYieldDefinitions().Find(static_cast<unsigned>(yield))->GetName();
                }
                GameCore::Reporting::AddString(*pkResults, 0xa3540d8du, text);
            }
        }
    }

    const bool advancedPillaging = pkUnit->GetCombatModifiers().GetAdvancedPillaging();
    const auto * parameters = GameCore::Context::Globals::GetParameters();
    const int movementCost = advancedPillaging ? parameters->PILLAGE_ADVANCED_MOVEMENT_COST()
                                               : parameters->PILLAGE_MOVEMENT_COST();
    if (pkUnit->GetMovesRemaining() < pkUnit->GetMaxMoves() &&
        pkUnit->GetMovesRemaining() < movementCost) {
        if (pkResults) {
            auto text = Localization::Lookup("LOC_HUD_UNIT_ACTION_PILLAGE_REQUIRES_MOVEMENT");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        }
        return false;
    }
    return true;
}

} // namespace GameCore::Unit::Operations::XP2
