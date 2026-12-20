#include "GameEffects/Collections/Owner.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/IModifierEffect.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/String.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2326fa0
const char * Owner::GetTypeName() { return "COLLECTION_OWNER"; }

// Linux XP2 RVA 0x2326fb0
void Owner::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections
