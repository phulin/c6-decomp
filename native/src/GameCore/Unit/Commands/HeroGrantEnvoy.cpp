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

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d86560
void HeroGrantEnvoy::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d865e0
HeroGrantEnvoy* HeroGrantEnvoy::Create() {
    return new HeroGrantEnvoy();
}

// Linux XP2 RVA 0x2d86650
HeroGrantEnvoy::HeroGrantEnvoy() : m_iSuzerainFaith(1) {
    m_uiCommandTypeHash = Types::GRANT_ENVOY;
    if (const auto* command = Definitions::GetUnitCommandDefinitions().Find(m_uiCommandTypeHash)) {
        m_iSuzerainFaith = static_cast<int>(command->GetProperty(0xd96c32eu));
    }
    Initialize();
}

// Linux XP2 RVA 0x2d868c0
HeroBaseHandler::TargetResult HeroGrantEnvoy::AnalyzePlotTarget(const GameCore::Unit::Instance* unit,
                                                               const Map::Plot::Instance& plot) {
    if (!plot.IsCity()) return NO_TARGET;
    const auto& owner = Context::Globals::GetPlayer(plot.GetOwner());
    if (!owner.IsMinor()) return NO_TARGET;
    if (owner.GetDiplomacy().IsAtWarWith(unit->GetOwner())) return INVALID_CITY_AT_WAR;
    return City::CManager::GetCity(plot.GetCityAttributes().GetOwningCity()) ? VALID_CITY : NO_TARGET;
}

} // namespace GameCore::Unit::Commands
