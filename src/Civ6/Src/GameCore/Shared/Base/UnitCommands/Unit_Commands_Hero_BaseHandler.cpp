#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_BaseHandler.h"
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
#include "au/GameCore/Unit/Commands/HeroBaseHandler.cpp.h"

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

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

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

} // namespace GameCore::Unit::Commands
