#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_Pillage.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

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

// Linux XP2 RVA 0x2dc6d00
Pillage * Pillage::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP2_UNIT_OPERATIONS("XP2_Unit_Operations_Pillage.cpp"),
        47, 51, 0) Pillage();
}

// Linux XP2 RVA 0x2dc6d70
UnitOperationTypes Pillage::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc6da0
Pillage::Pillage() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP2
