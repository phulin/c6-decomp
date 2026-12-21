#include "Data/TypedVariantMap.hpp"
#include "GameCore/Diplomacy/Action/SetDenounced.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290eff0
SetDenounced::SetDenounced(Types::Type eType)
    : Instance(eType), m_bState(false) {}

// Linux XP2 RVA 0x290f350
void SetDenounced::Register() {
    Manager::RegisterName("DENOUNCE");
    Manager::Register(Types::Type::DENOUNCE, &SetDenounced::Create);
}

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290f010
void SetDenounced::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290f040
void SetDenounced::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

} // namespace GameCore::Diplomacy::Action
