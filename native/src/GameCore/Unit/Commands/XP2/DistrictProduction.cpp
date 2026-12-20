#include "GameCore/Unit/Commands/XP2/DistrictProduction.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::Unit::Commands::XP2 {

// Linux XP2 RVA 0x2d93100
void DistrictProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d93180
DistrictProduction* DistrictProduction::Create() {
    return new DistrictProduction();
}

// Linux XP2 RVA 0x2d931f0
DistrictProduction::DistrictProduction() {
    m_uiCommandTypeHash = Types::DISTRICT_PRODUCTION;
}

} // namespace GameCore::Unit::Commands::XP2
