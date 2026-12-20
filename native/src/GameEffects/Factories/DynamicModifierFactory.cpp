#include "GameEffects/Factories/DynamicModifierFactory.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/IModifierEffect.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/String.hpp"

namespace GameEffects::Factories {

// Linux XP2 RVA 0x2430a70
DynamicModifierFactory::~DynamicModifierFactory() = default;

} // namespace GameEffects::Factories
