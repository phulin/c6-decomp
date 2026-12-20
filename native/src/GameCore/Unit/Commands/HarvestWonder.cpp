#include "GameCore/Unit/Commands/HarvestWonder.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d83530
void HarvestWonder::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d835b0
HarvestWonder* HarvestWonder::Create() {
    return new HarvestWonder();
}

// Linux XP2 RVA 0x2d835f0
HarvestWonder::HarvestWonder() {
    m_uiCommandTypeHash = Types::HARVEST_WONDER;
}

// Linux XP2 RVA 0x2d83610
bool HarvestWonder::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    return false;
}

// Linux XP2 RVA 0x2d838d0
Request HarvestWonder::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::HARVEST_WONDER);
    return request;
}

} // namespace GameCore::Unit::Commands
