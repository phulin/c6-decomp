#include "GameCore/Diplomacy/Action/SetFriend.hpp"
#include "Data/TypedVariantManager.hpp"
#include "Data/VariantModifierType.hpp"
#include "Data/VariantValueType.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290f800
SetFriend::SetFriend(Types::Type eType)
    : Instance(eType), m_bState(false), m_bStopAsking(false) {}

// Linux XP2 RVA 0x290fc50
void SetFriend::Register() {
    Manager::RegisterName("DECLARE_FRIEND");
    Manager::Register(Types::Type::DECLARE_FRIEND, &SetFriend::Create);
    auto& manager = GetVariantManager();
    manager.RegisterKey("StopAsking", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
}

} // namespace GameCore::Diplomacy::Action
