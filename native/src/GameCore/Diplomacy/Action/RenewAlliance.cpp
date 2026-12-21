#include "Data/TypedVariantMap.hpp"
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

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290e470
void RenewAlliance::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290e4a0
void RenewAlliance::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

} // namespace GameCore::Diplomacy::Action
