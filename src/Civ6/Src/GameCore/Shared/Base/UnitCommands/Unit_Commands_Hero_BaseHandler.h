#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit::Commands { struct Command; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"

namespace GameCore::Unit::Commands {

class HeroBaseHandler : public GameCore::Unit::Commands::BaseHandler {
public:
    enum TargetResult { NO_TARGET = 768815874, VALID_CITY = -633884362, VALID_IMPROVEMENT = 1314642329, VALID_RESOURCE = 750783848, INVALID_CITY_COMMAND_USED = 900386588, INVALID_CITY_AT_WAR = 693176028, INVALID_IMPROVEMENT_COMMAND_USED = 1893894511, INVALID_RESOURCE_IMPROVED = -1969047201, };
protected:
    bool m_bRequiresFullMovement;
    bool m_bRequiresAnyMovement;
    bool m_bEndsTurn;
    bool m_bOneUsePerTurn;
    int m_iChargesRequired;
    int m_iMovesCost;
    int m_iGrievances;
    GameCore::CostProgressionModels m_eProgressionModel;
public:
    // XP2 declaration 0x2d84150
    HeroBaseHandler();
    // XP2 declaration 0x2d84630
    virtual ~HeroBaseHandler() = default;
    // XP2 declaration 0x2d84180
    void Initialize();
    // XP2 declaration 0x2d841f0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d84430
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d844e0
    virtual int GetCurrentScaledValue(GameCore::PlayerTypes ePlayer, int iBaseValue, bool bScaleBySpeed) const;
};

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

} // namespace GameCore::Unit::Commands

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
