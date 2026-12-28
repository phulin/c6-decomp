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
#include "au/GameCore/Unit/Commands/HeroBaseHandler.cpp.h"

namespace GameCore::Unit::Commands {











} // namespace GameCore::Unit::Commands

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
