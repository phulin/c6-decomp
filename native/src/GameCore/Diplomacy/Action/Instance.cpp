#include "GameCore/Diplomacy/Action/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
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

// Linux XP2 RVA 0x290e1f0
void Instance::ToVariants(::Data::TypedVariantMap& map) const {
    map.SetVariant(0xecdf8382u, static_cast<uint>(m_eType));
    map.SetVariant(0x4d66d1e2u, m_eSubType);
    map.SetVariant(0x9c594affu, static_cast<int>(m_eFromPlayer));
    map.SetVariant(0x18383f56u, static_cast<int>(m_eToPlayer));
    map.SetVariant(0x068cc46eu, m_uiOptionFlags);
    map.SetVariant(0xec12c74au, static_cast<uint>(m_xAiState.iStatementReasonHash));
    map.SetVariant(0xaa26a82au, m_xAiState.iModifierHash);
}

// Linux XP2 RVA 0x290e2a0
void Instance::FromVariants(const ::Data::TypedVariantMap& map) {
    if (auto* value = map.FindVariant(0xecdf8382u))
        m_eType = static_cast<Types::Type>(static_cast<uint>(*value));
    if (auto* value = map.FindVariant(0x4d66d1e2u)) m_eSubType = static_cast<uint>(*value);
    if (auto* value = map.FindVariant(0x9c594affu))
        m_eFromPlayer = static_cast<PlayerTypes>(static_cast<int>(*value));
    if (auto* value = map.FindVariant(0x18383f56u))
        m_eToPlayer = static_cast<PlayerTypes>(static_cast<int>(*value));
    if (auto* value = map.FindVariant(0x068cc46eu)) m_uiOptionFlags = static_cast<uint>(*value);
    if (auto* value = map.FindVariant(0xec12c74au))
        m_xAiState.iStatementReasonHash = static_cast<AI::AiReasonTypes::Type>(static_cast<int>(*value));
    if (auto* value = map.FindVariant(0xaa26a82au)) m_xAiState.iModifierHash = static_cast<uint>(*value);
}

} // namespace GameCore::Diplomacy::Action
