#include "GameCore/Unit/Commands/DistrictProduction.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d80130
void DistrictProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d801b0
DistrictProduction* DistrictProduction::Create() {
    return new DistrictProduction();
}

// Linux XP2 RVA 0x2d801f0
DistrictProduction::DistrictProduction() {
    m_uiCommandTypeHash = Types::DISTRICT_PRODUCTION;
}

// Linux XP2 RVA 0x2d805a0
Request DistrictProduction::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::DISTRICT_PRODUCTION);
    return request;
}

} // namespace GameCore::Unit::Commands
