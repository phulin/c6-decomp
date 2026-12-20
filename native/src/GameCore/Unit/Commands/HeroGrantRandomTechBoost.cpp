#include "GameCore/Unit/Commands/HeroGrantRandomTechBoost.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d86ce0
void HeroGrantRandomTechBoost::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d86d60
HeroGrantRandomTechBoost* HeroGrantRandomTechBoost::Create() {
    return new HeroGrantRandomTechBoost();
}

// Linux XP2 RVA 0x2d86dd0
HeroGrantRandomTechBoost::HeroGrantRandomTechBoost() {
    m_uiCommandTypeHash = Types::RANDOM_TECH_BOOST;
    Initialize();
}

// Linux XP2 RVA 0x2d873b0
Request HeroGrantRandomTechBoost::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::RANDOM_TECH_BOOST);
    return request;
}

} // namespace GameCore::Unit::Commands
