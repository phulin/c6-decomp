#pragma once
#include "GameCore/Unit/Commands/BaseHandler.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/SharedParameters/Instance.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Localization/String.hpp"
namespace GameCore::Unit::Commands {
inline BaseHandler::BaseHandler() noexcept = default;
}
namespace GameCore::Unit::Commands {
}
namespace GameCore::Unit::Commands {
inline Localization::String BaseHandler::GetCommandHelpText(
    GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const {
    Localization::String text;
    if (const auto * pkDefinition = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash))
        text = Localization::Lookup(pkDefinition->GetHelp());
    return text;
}
}
namespace GameCore::Unit::Commands {
inline uint BaseHandler::GetHash() const {
    return m_uiCommandTypeHash;
}
}
