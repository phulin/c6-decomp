#pragma once
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "FixedPointT.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/HeroAreaDamageHeal.hpp"
#include "GameCore/Unit/Commands/HeroCompleteDistrict.hpp"
#include "GameCore/Unit/Commands/HeroCreateRandomResource.hpp"
#include "GameCore/Unit/Commands/HeroDestroyDevelopment.hpp"
#include "GameCore/Unit/Commands/HeroForceLevyMilitary.hpp"
#include "GameCore/Unit/Commands/HeroGrantEnvoy.hpp"
#include "GameCore/Unit/Commands/HeroGrantRandomTechBoost.hpp"
#include "GameCore/Unit/Commands/HeroKillWeakerUnit.hpp"
#include "GameCore/Unit/Commands/HeroNavalGoldRaid.hpp"
#include "GameCore/Unit/Commands/HeroResourceInspire.hpp"
#include "GameCore/Unit/Commands/HeroRestoreUnitMoves.hpp"
#include "GameCore/Unit/Commands/HeroTransformUnit.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/String.hpp"
namespace GameCore::Unit::Commands {
inline HeroBaseHandler::HeroBaseHandler()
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
}
namespace GameCore::Unit::Commands {
inline void HeroBaseHandler::Start(GameCore::Unit::Instance* pkUnit,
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
}
namespace GameCore::Unit::Commands {
inline bool HeroBaseHandler::CanStart(const GameCore::Unit::Instance* pkUnit,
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
}
namespace GameCore::Unit::Commands {
inline int HeroBaseHandler::GetCurrentScaledValue(GameCore::PlayerTypes ePlayer, int iBaseValue,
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
}
