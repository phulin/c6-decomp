#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "Data/TypedVariantManager.hpp"
#include "Data/VariantModifierType.hpp"
#include "Data/VariantValueType.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x29109f0
bool SetWarState::IsValid() const { return true; }

// Linux XP2 RVA 0x29105a0
SetWarState::SetWarState(Types::Type eType)
    : Instance(eType), m_eWarType(WarTypes::NO_WAR), m_bIsJointWar(false) {}

// Linux XP2 RVA 0x2910bc0
void SetWarState::Register() {
    Manager::RegisterName("SET_WAR_STATE");
    Manager::Register(Types::Type::SET_WAR_STATE, &SetWarState::Create);
    auto& manager = GetVariantManager();
    manager.RegisterKey("WarState", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
}

} // namespace GameCore::Diplomacy::Action
