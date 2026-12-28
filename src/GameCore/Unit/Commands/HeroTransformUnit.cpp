#include "Localization/Functions.hpp"
#include "GameCore/Unit/Commands/HeroTransformUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/UnitCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Rules/Units/Shared/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "Localization/String.hpp"
#include "Types/Vector.inl"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/HeroTransformUnit.cpp.h"

namespace GameCore::Unit::Commands {






















} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void HeroTransformUnit::Register() {
    Manager{}.Edit().Register(Create());
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void HeroTransformUnit::Start(GameCore::Unit::Instance* pkUnit,
                              const GameCore::Unit::Commands::Command& kCommand) {
    if (!pkUnit) return;

    if (!Definitions::GetUnitDefinitions().Find(m_uiTargetUnitTypeHash)) return;

    const GameCore::PlotCoord location = GetParameters(kCommand.pkParameters)->AsLocation();
    if (!location.IsValid()) return;

    const auto* map = Context::Globals::GetMap();
    if (!map) return;

    auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    auto& playerUnits = player.EditUnits();
    auto& unitManager = GameCore::Unit::Manager::Edit();
    const auto& unitContainer = map->GetUnits();
    const auto& units = unitContainer.GetUnits(location, pkUnit->GetLocationLayer());
    auto unitID = units.begin();
    const auto end = units.end();
    for (; unitID != end; ++unitID) {
        auto* target = GameCore::Unit::CManager::EditUnit(*unitID);
        if (!target) continue;

        const GameCore::PlotCoord targetLocation(target->GetLocation());
        if (!targetLocation.IsValid()) continue;

        const int damage = target->GetDamage();
        unitManager.DestroyUnit(target, false);

        GameCore::Unit::InitializationParameters parameters;
        parameters.m_eUnitTypeHash = m_uiTargetUnitTypeHash;
        auto* transformed = playerUnits.Create(parameters, targetLocation.x, targetLocation.y, nullptr);
        transformed->SetDamage(damage);
        unitManager.RestoreAttacksRemaining(transformed);
        unitManager.RestoreMovement(transformed->EditFormation());
        break;
    }

    Reporting::Event::Send(0x81748a58u, pkUnit->GetComponentID(),
                           pkUnit->GetLocation(), pkUnit->GetX(), pkUnit->GetY());
    HeroBaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

Localization::String HeroTransformUnit::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    Localization::String text = BaseHandler::GetCommandHelpText(ePlayer, pkUnit);
    text << m_iTargetUnitLifespan;
    return text;
}

} // namespace GameCore::Unit::Commands
