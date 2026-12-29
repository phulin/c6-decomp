#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_BaseHandler.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_AreaDamageHeal.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CompleteDistrict.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_CreateRandomResource.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_DestroyDevelopment.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ForceLevyMilitary.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantEnvoy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantRandomTechBoost.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_KillWeakerUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_NavalGoldRaid.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_ResourceInspire.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_RestoreUnitMoves.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_TransformUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::Unit::Commands {

HeroBaseHandler::HeroBaseHandler()
    : m_bRequiresFullMovement(false), m_bRequiresAnyMovement(true), m_bEndsTurn(true),
      m_bOneUsePerTurn(false), m_iChargesRequired(1), m_iMovesCost(0), m_iGrievances(0),
      m_eProgressionModel(CostProgressionModels::NO_COST_PROGRESSION) {}
}
namespace GameCore::Unit::Commands {
inline void HeroBaseHandler::Initialize() {
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (!command) return;
    if (const auto* model = command->FindProperty(0x51d5b2dcu)) {
        const auto hash = Utilities::MakeHash(static_cast<const char*>(*model));
        m_eProgressionModel = Definition::Utility::NameToCostProgressionModel(static_cast<int>(hash));
    }
    m_iGrievances = static_cast<int>(command->GetProperty(0x6f2cb52cu));
}

void HeroBaseHandler::Start(GameCore::Unit::Instance* pkUnit,
                            const GameCore::Unit::Commands::Command& kCommand) {
    if (!pkUnit) return;

    if (m_iChargesRequired > 0) {
        pkUnit->ChangeActionCharges(-m_iChargesRequired);
    }
    if (m_bEndsTurn) {
        pkUnit->FinishMoves();
    } else if (m_iMovesCost > 0) {
        pkUnit->ChangeMovesRemaining(GameCore::FixedPoint(-m_iMovesCost));
    }
    if (m_bOneUsePerTurn) {
        const int currentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        pkUnit->EditDynamicProperties().SetVariant(m_uiCommandTypeHash, currentTurn);
    }
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d841f0
bool HeroBaseHandler::CanStart(const GameCore::Unit::Instance* pkUnit,
                               const GameCore::Unit::Commands::Command& kRequest,
                               bool bIsExclusionTest, ResultsType* pkResults) {
    if (!GameCore::Game::HeroesManager::CanStartCommand(
            m_uiCommandTypeHash, pkUnit, kRequest, bIsExclusionTest, pkResults)) {
        return false;
    }

    if (pkResults) {
        Localization::String helpText = GetCommandHelpText(pkUnit->GetOwner(), pkUnit);
        if (!helpText.IsEmpty()) {
            GameCore::Reporting::AddString(*pkResults, 0xa3540d8d, helpText);
        }
    }

    bool allowed = true;
    if (m_iChargesRequired > 0) {
        if (pkUnit->GetActionCharges() < m_iChargesRequired) {
            if (pkResults) {
                Localization::String error("LOC_UNITCOMMAND_HERO_FAILURE_NOT_ENOUGH_CHARGES");
                GameCore::Reporting::AddString(*pkResults, 0x87150719, error);
            }
            allowed = false;
        }
    }
    if (m_bRequiresFullMovement && pkUnit->HasMoved()) {
        if (pkResults) {
            Localization::String error("LOC_UNITCOMMAND_HERO_FAILURE_REQUIRES_FULL_MOVEMENT");
            GameCore::Reporting::AddString(*pkResults, 0x87150719, error);
        }
        allowed = false;
    } else if (m_bRequiresAnyMovement && !pkUnit->CanMove()) {
        if (pkResults) {
            Localization::String error("LOC_UNITCOMMAND_HERO_FAILURE_NO_MOVES");
            GameCore::Reporting::AddString(*pkResults, 0x87150719, error);
        }
        allowed = false;
    }

    if (m_bOneUsePerTurn) {
        const int currentTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        const auto* lastUse = pkUnit->GetDynamicProperties().FindVariant(m_uiCommandTypeHash);
        if (lastUse && static_cast<int>(*lastUse) >= currentTurn) {
            if (pkResults) {
                Localization::String error("LOC_UNITCOMMAND_FAILURE_ONCE_PER_TURN");
                GameCore::Reporting::AddString(*pkResults, 0x87150719, error);
            }
            allowed = false;
        }
    }

    return allowed || bIsExclusionTest;
}

// Linux XP2 RVA 0x2d844e0
int HeroBaseHandler::GetCurrentScaledValue(GameCore::PlayerTypes ePlayer, int iBaseValue,
                                            bool bScaleBySpeed) const {
    if (ePlayer == static_cast<GameCore::PlayerTypes>(-1) || iBaseValue == 0 ||
        m_eProgressionModel == static_cast<GameCore::CostProgressionModels>(-1)) {
        return iBaseValue;
    }

    auto& player = GameCore::Context::Globals::EditPlayer(ePlayer);
    const auto* command = GameCore::Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        const int parameter = static_cast<int>(command->GetProperty(0x48b74aed));
        switch (m_eProgressionModel) {
        case GameCore::CostProgressionModels::NO_COST_PROGRESSION:
            break;
        case GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS: {
            const int progress = player.GetTechs().GetPercentCompleteAllTechs() >
                                         player.GetCulture().GetPercentCompleteAllCivics()
                                     ? player.GetTechs().GetPercentCompleteAllTechs()
                                     : player.GetCulture().GetPercentCompleteAllCivics();
            iBaseValue = GameCore::Rules::Economic::Get().ComputeCostEscalation(
                m_eProgressionModel, iBaseValue, parameter, progress, &player);
            break;
        }
        case GameCore::CostProgressionModels::COST_PROGRESSION_ERA_FLAT:
            iBaseValue = GameCore::Rules::Economic::Get().ComputeCostEscalation(
                m_eProgressionModel, iBaseValue, parameter, 0, &player);
            break;
        default:
            return iBaseValue;
        }
    }

    if (bScaleBySpeed) {
        iBaseValue = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iBaseValue);
    }
    if (iBaseValue < 6) return iBaseValue;

    FixedPointT<8> rounded(static_cast<float>(iBaseValue) / 5.0f);
    return rounded.Round() * 5;
}

} // namespace GameCore::Unit::Commands
