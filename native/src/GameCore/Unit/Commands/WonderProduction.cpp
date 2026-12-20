#include "GameCore/Unit/Commands/WonderProduction.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d92210
void WonderProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d92290
WonderProduction* WonderProduction::Create() {
    return new WonderProduction();
}

// Linux XP2 RVA 0x2d922d0
WonderProduction::WonderProduction() {
    m_uiCommandTypeHash = Types::WONDER_PRODUCTION;
}

// Linux XP2 RVA 0x2d926f0
Request WonderProduction::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::WONDER_PRODUCTION);
    return request;
}

} // namespace GameCore::Unit::Commands
