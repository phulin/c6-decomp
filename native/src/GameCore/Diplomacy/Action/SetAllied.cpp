#include "Data/TypedVariantMap.hpp"
#include "GameCore/Diplomacy/Action/SetAllied.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290e9a0
bool SetAllied::IsValid() const { return true; }

// Linux XP2 RVA 0x290e990
void SetAllied::Process() {}

// Linux XP2 RVA 0x290e900
SetAllied::SetAllied(Types::Type eType)
    : Instance(eType), m_bState(false) {}

// Linux XP2 RVA 0x290eac0
void SetAllied::Register() {
    Manager::RegisterName("ALLY");
    Manager::Register(Types::Type::ALLY, &SetAllied::Create);
}

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290e920
void SetAllied::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290e950
void SetAllied::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

} // namespace GameCore::Diplomacy::Action
