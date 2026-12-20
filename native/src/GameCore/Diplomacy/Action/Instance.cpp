#include "GameCore/Diplomacy/Action/Instance.hpp"
#include "Data/TypedVariantManager.hpp"
#include "Data/VariantModifierType.hpp"
#include "Data/VariantValueType.hpp"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290e1b0
// Linux XP2 RVA 0x290e1c0
Instance::~Instance() = default;

// Linux XP2 RVA 0x206f8f0
Types::Type Instance::GetType() const { return m_eType; }

// Linux XP2 RVA 0x206f920
uint Instance::GetSubType() const { return m_eSubType; }

// Linux XP2 RVA 0x2910570
void Instance::SetSubType(uint eSubType) { m_eSubType = eSubType; }

// Linux XP2 RVA 0x206f930
PlayerTypes Instance::GetFromPlayer() const { return m_eFromPlayer; }

// Linux XP2 RVA 0x290e8c0
void Instance::SetFromPlayer(PlayerTypes ePlayer) { m_eFromPlayer = ePlayer; }

// Linux XP2 RVA 0x290e8a0
PlayerTypes Instance::GetToPlayer() const { return m_eToPlayer; }

// Linux XP2 RVA 0x290e8d0
void Instance::SetToPlayer(PlayerTypes ePlayer) { m_eToPlayer = ePlayer; }

// Linux XP2 RVA 0x29155a0
uint Instance::GetFlags() const { return m_uiOptionFlags; }

// Linux XP2 RVA 0x29155e0
void Instance::SetFlags(uint uiFlags) { m_uiOptionFlags = uiFlags; }

// Linux XP2 RVA 0x290f370
const AI::AiStateInformation& Instance::GetAiState() const { return m_xAiState; }

// Linux XP2 RVA 0x290f380
void Instance::SetAiState(const AI::AiStateInformation& info) { m_xAiState = info; }

// Linux XP2 RVA 0x290e1d0
void Instance::Process() {}

// Linux XP2 RVA 0x290e1e0
bool Instance::TestProcess(::Data::TypedVariantMap* pkResults) const { return true; }

// Linux XP2 RVA 0x290e120
Instance::Instance()
    : m_eType(Types::Type::NO_DIPLOMACY_ACTION_TYPE), m_eSubType(~0u),
      m_eFromPlayer(PlayerTypes::NO_PLAYER), m_eToPlayer(PlayerTypes::NO_PLAYER), m_uiOptionFlags(0) {}

// Linux XP2 RVA 0x290e150
Instance::Instance(Types::Type eType)
    : m_eType(eType), m_eSubType(~0u),
      m_eFromPlayer(PlayerTypes::NO_PLAYER), m_eToPlayer(PlayerTypes::NO_PLAYER), m_uiOptionFlags(0) {}

// Linux XP2 RVA 0x290e180
Instance::Instance(Types::Type eType, uint eSubType)
    : m_eType(eType), m_eSubType(eSubType),
      m_eFromPlayer(PlayerTypes::NO_PLAYER), m_eToPlayer(PlayerTypes::NO_PLAYER), m_uiOptionFlags(0) {}

// Linux XP2 RVA 0x290e8b0
bool Instance::ShowUI() const { return (m_uiOptionFlags & 1u) == 0; }

// Linux XP2 RVA 0x290e440
::Data::TypedVariantManager& Instance::GetVariantManager() { return *::Data::TypedVariantManager::GetDefault(); }

// Linux XP2 RVA 0x290e390
void Instance::Register() {
    auto& manager = GetVariantManager();
    manager.RegisterKey("ActionType", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("ActionSubType", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("FromPlayer", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("ToPlayer", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("OptionFlags", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("Consequences");
    manager.RegisterKey("Benefits");
    manager.RegisterKey("FailureReasons");
}

} // namespace GameCore::Diplomacy::Action
