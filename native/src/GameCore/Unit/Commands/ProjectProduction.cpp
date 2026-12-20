#include "GameCore/Unit/Commands/ProjectProduction.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d8f420
void ProjectProduction::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d8f4a0
ProjectProduction* ProjectProduction::Create() {
    return new ProjectProduction();
}

// Linux XP2 RVA 0x2d8f4e0
ProjectProduction::ProjectProduction() {
    m_uiCommandTypeHash = Types::PROJECT_PRODUCTION;
}

// Linux XP2 RVA 0x2d8f880
Request ProjectProduction::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::PROJECT_PRODUCTION);
    return request;
}

} // namespace GameCore::Unit::Commands
