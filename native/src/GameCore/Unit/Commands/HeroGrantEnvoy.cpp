#include "GameCore/Unit/Commands/HeroGrantEnvoy.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Definition/UnitCommandCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d86560
void HeroGrantEnvoy::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d865e0
HeroGrantEnvoy* HeroGrantEnvoy::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_GrantEnvoy.cpp",
        35, 51, 0) HeroGrantEnvoy();
}

// Linux XP2 RVA 0x2d86650
HeroGrantEnvoy::HeroGrantEnvoy() : m_iSuzerainFaith(1) {
    m_uiCommandTypeHash = Types::GRANT_ENVOY;
    const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash);
    if (command) {
        m_iSuzerainFaith = static_cast<int>(command->GetProperty(0xd96c32eu));
    }
    Initialize();
}

// Linux XP2 RVA 0x2d868c0
HeroBaseHandler::TargetResult HeroGrantEnvoy::AnalyzePlotTarget(const GameCore::Unit::Instance* unit,
                                                               const Map::Plot::Instance& plot) {
    if (plot.IsCity()) {
        const auto& owner = Context::Globals::GetPlayer(plot.GetOwner());
        if (!owner.IsMinor()) return NO_TARGET;
        const auto& diplomacy = owner.GetDiplomacy();
        if (diplomacy.IsAtWarWith(unit->GetOwner())) return INVALID_CITY_AT_WAR;
        const auto owningCity = plot.GetCityAttributes().GetOwningCity();
        if (City::CManager::GetCity(owningCity)) return VALID_CITY;
    }
    return NO_TARGET;
}

} // namespace GameCore::Unit::Commands
