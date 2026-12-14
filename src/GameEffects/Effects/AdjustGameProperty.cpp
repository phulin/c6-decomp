#include "GameEffects/Effects/AdjustGameProperty.hpp"
#include "c6/components/archaeology.hpp"
#include "c6/found_city/found_city.hpp"
#include "c6/fixed_point.hpp"
#include "c6/initialization/make_hash.hpp"
#include "c6/modifiers/events/object_interfaces.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234cb70
const char* AdjustGameProperty::GetTypeName() { return "EFFECT_ADJUST_GAME_PROPERTY"; }

// Linux XP2 RVA 0x234cb80
void AdjustGameProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x248d000
AdjustGameProperty::AdjustGameProperty(c6::modifiers::WorldBindings& data)
    : GameEffect(data) {}

// Linux XP2 RVA 0x2431d80
AdjustGameProperty::~AdjustGameProperty() = default;

// Linux XP2 RVA 0x234cb90
bool AdjustGameProperty::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor args(definition, context);
    m_Amount = c6::FixedPointT<8>::AsInt(args.GetNumericValue("Amount", 0));
    m_Key = c6::initialization::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

bool AdjustGameProperty::Apply(const c6::modifiers::Object& object) {
    auto* view = dynamic_cast<c6::modifiers::events::GameInterface*>(object.get());
    auto* game = view ? view->EditGame() : nullptr;
    return game && Apply(*game);
}

bool AdjustGameProperty::Apply(Game& game) { return Apply(game.harvest.build.game.grants.game); }

// Linux XP2 RVA 0x234cc80
bool AdjustGameProperty::Apply(c6::initialization::Initializer& game) {
    auto& properties = game.EditDynamicProperties();
    const auto value = std::uint32_t(properties.GetVariant(m_Key).AsInt());
    properties.SetVariant(m_Key, std::int32_t(value + std::uint32_t(m_Amount)));
    return true;
}

bool AdjustGameProperty::Remove(const c6::modifiers::Object& object) {
    auto* view = dynamic_cast<c6::modifiers::events::GameInterface*>(object.get());
    auto* game = view ? view->EditGame() : nullptr;
    return game && Remove(*game);
}

bool AdjustGameProperty::Remove(Game& game) { return Remove(game.harvest.build.game.grants.game); }

// Linux XP2 RVA 0x234ccd0
bool AdjustGameProperty::Remove(c6::initialization::Initializer& game) {
    auto& properties = game.EditDynamicProperties();
    const auto value = std::uint32_t(properties.GetVariant(m_Key).AsInt());
    properties.SetVariant(m_Key, std::int32_t(value - std::uint32_t(m_Amount)));
    return true;
}

} // namespace GameEffects::Effects
