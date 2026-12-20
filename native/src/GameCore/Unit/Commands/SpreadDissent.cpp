#include "GameCore/Unit/Commands/SpreadDissent.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d90cb0
void SpreadDissent::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d90d30
SpreadDissent* SpreadDissent::Create() {
    return new SpreadDissent();
}

// Linux XP2 RVA 0x2d90d90
SpreadDissent::SpreadDissent() {
    m_uiCommandTypeHash = Types::SPREAD_DISSENT;
}

// Linux XP2 RVA 0x2d91300
SharedParameters::InstanceRef SpreadDissent::MakeParameters() const {
    return SharedParameters::InstanceRef(new ClassParameters());
}

// Linux XP2 RVA 0x2d90d70
GameCore::UnitCommandTypes SpreadDissent::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::SPREAD_DISSENT);
}

// Linux XP2 RVA 0x2d91270
bool SpreadDissent::MakeRequests(const GameCore::PlotCoord& kLocation, Request* request) {
    request->eCommand = Manager::Get().GetHandlerIDFromHash(Types::SPREAD_DISSENT);
    Manager::Get().MakeParameters(request);
    EditParameters(request->pkParameters)->SetAsLocation(kLocation);
    return true;
}

// Linux XP2 RVA 0x2d914d0
SpreadDissent::ClassParameters* SpreadDissent::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}

} // namespace GameCore::Unit::Commands
