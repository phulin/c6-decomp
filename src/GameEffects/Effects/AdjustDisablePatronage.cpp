#include "GameEffects/Effects/AdjustDisablePatronage.hpp"

#include "c6/initialization/initialization.hpp"
#include "c6/great_people/great_people.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4810
const char* AdjustDisablePatronage::GetTypeName() { return "EFFECT_ADJUST_DISABLE_PATRONAGE"; }

// Linux XP2 RVA 0x23a4820
void AdjustDisablePatronage::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a4830
bool AdjustDisablePatronage::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_bDisable = args.GetBooleanValue("Disable", false);
    m_Yield = GameCore::YieldTypes(args.GetYieldIndex("YieldType", data_.yield_types, -1));
    return true;
}

// Linux XP2 RVA 0x23a48d0
bool AdjustDisablePatronage::Apply(const Player& subject) {
    auto* player = data_.EditSubject(subject);
    auto* points = player ? player->EditGreatPeoplePoints() : nullptr;
    if (!points) return false;
    points->SetNoPatronageWith(int(m_Yield), m_bDisable);
    return true;
}

// Linux XP2 RVA 0x23a48f0
bool AdjustDisablePatronage::Remove(const Player& subject) {
    auto* player = data_.EditSubject(subject);
    auto* points = player ? player->EditGreatPeoplePoints() : nullptr;
    if (!points) return false;
    points->SetNoPatronageWith(int(m_Yield), !m_bDisable);
    return true;
}

// Linux XP2 RVA 0x23a4920
bool AdjustDisablePatronage::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x2435da0
AdjustDisablePatronage::~AdjustDisablePatronage() = default;

// Linux XP2 RVA 0x25813d0
AdjustDisablePatronage::AdjustDisablePatronage(c6::modifiers::WorldBindings& bindings)
    : PlayerEffect(bindings) {}

} // namespace GameEffects::Effects
