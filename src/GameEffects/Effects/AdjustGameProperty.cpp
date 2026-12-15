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
AdjustGameProperty::AdjustGameProperty(Simulation::Modifiers::WorldBindings& data)
    : GameEffects::Effects::GameEffect(data) {}

// Linux XP2 RVA 0x2431d80
AdjustGameProperty::~AdjustGameProperty() = default;

// Linux XP2 RVA 0x234cb90
bool AdjustGameProperty::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    m_Amount = FixedPointT<8>::AsInt(args.GetNumericValue("Amount", 0));
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

bool AdjustGameProperty::Apply(const Simulation::Modifiers::Object& object) {
    auto* view = dynamic_cast<const Simulation::Modifiers::Events::GameContext*>(
        object ? object->QueryInterface<IGameInterface>() : nullptr);
    auto* game = view ? view->GetInitializer() : nullptr;
    return game && Apply(*game);
}

bool AdjustGameProperty::Apply(Game& game) { return Apply(game.harvest.build.game.grants.game); }

// Linux XP2 RVA 0x234cc80
bool AdjustGameProperty::Apply(Simulation::Initialization::Initializer& game) {
    auto& properties = game.EditDynamicProperties();
    const auto value = std::uint32_t(properties.GetVariant(m_Key).AsInt());
    properties.SetVariant(m_Key, std::int32_t(value + std::uint32_t(m_Amount)));
    return true;
}

bool AdjustGameProperty::Remove(const Simulation::Modifiers::Object& object) {
    auto* view = dynamic_cast<const Simulation::Modifiers::Events::GameContext*>(
        object ? object->QueryInterface<IGameInterface>() : nullptr);
    auto* game = view ? view->GetInitializer() : nullptr;
    return game && Remove(*game);
}

bool AdjustGameProperty::Remove(Game& game) { return Remove(game.harvest.build.game.grants.game); }

// Linux XP2 RVA 0x234ccd0
bool AdjustGameProperty::Remove(Simulation::Initialization::Initializer& game) {
    auto& properties = game.EditDynamicProperties();
    const auto value = std::uint32_t(properties.GetVariant(m_Key).AsInt());
    properties.SetVariant(m_Key, std::int32_t(value - std::uint32_t(m_Amount)));
    return true;
}

} // namespace GameEffects::Effects
