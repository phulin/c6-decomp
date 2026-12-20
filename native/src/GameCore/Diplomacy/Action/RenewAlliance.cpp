#include "GameCore/Diplomacy/Action/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290e450
RenewAlliance::RenewAlliance(Types::Type eType)
    : Instance(eType), m_bState(false) {}

// Linux XP2 RVA 0x290e880
void RenewAlliance::Register() {
    Manager::RegisterName("RENEW_ALLIANCE");
    Manager::Register(Types::Type::RENEW_ALLIANCE, &RenewAlliance::Create);
}

} // namespace GameCore::Diplomacy::Action
