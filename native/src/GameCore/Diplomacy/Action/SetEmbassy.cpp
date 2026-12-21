#include "Data/TypedVariantMap.hpp"
#include "GameCore/Diplomacy/Action/SetEmbassy.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290f6a0
bool SetEmbassy::IsValid() const { return true; }

// Linux XP2 RVA 0x290f3b0
SetEmbassy::SetEmbassy(Types::Type eType)
    : Instance(eType), m_bState(false) {}

// Linux XP2 RVA 0x290f7c0
void SetEmbassy::Register() {
    Manager::RegisterName("SET_EMBASSY");
    Manager::Register(Types::Type::SET_EMBASSY, &SetEmbassy::Create);
}

} // namespace GameCore::Diplomacy::Action

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290f3d0
void SetEmbassy::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290f400
void SetEmbassy::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

} // namespace GameCore::Diplomacy::Action
