#include "GameEffects/Effects/AdjustGameProperty.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/City/Founding.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ObjectInterfaces.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234cb70
const char* AdjustGameProperty::GetTypeName() { return "EFFECT_ADJUST_GAME_PROPERTY"; }

// Linux XP2 RVA 0x234cb80
void AdjustGameProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x248d000
AdjustGameProperty::AdjustGameProperty() = default;

// Linux XP2 RVA 0x2431d80
AdjustGameProperty::~AdjustGameProperty() = default;

// Linux XP2 RVA 0x234cb90
bool AdjustGameProperty::Initialize(const EffectParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = FixedPointT<8>::AsInt(args.GetNumericValue("Amount", 0));
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x234cc80
bool AdjustGameProperty::Apply(GameReference game) {
    auto* session = Simulation::Modifiers::GameSession(game);
    if (!session) return false;
    auto& properties = session->EditDynamicProperties();
    const auto value = std::uint32_t(properties.GetVariant(m_Key).AsInt());
    properties.SetVariant(m_Key, std::int32_t(value + std::uint32_t(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x234ccd0
bool AdjustGameProperty::Remove(GameReference game) {
    auto* session = Simulation::Modifiers::GameSession(game);
    if (!session) return false;
    auto& properties = session->EditDynamicProperties();
    const auto value = std::uint32_t(properties.GetVariant(m_Key).AsInt());
    properties.SetVariant(m_Key, std::int32_t(value - std::uint32_t(m_Amount)));
    return true;
}

} // namespace GameEffects::Effects
