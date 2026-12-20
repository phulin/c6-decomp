#include "GameEffects/Collections/SimpleCollection.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/IModifierEffect.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/String.hpp"

// Linux XP2 RVA 0x2327150
bool GameEffects::Collections::SimpleCollection::IsStreamingCollection() const {
    return false;
}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2327210
void SimpleCollection::PushTextArguments(GameEffects::LocalizedString & str) const {

}

} // namespace GameEffects::Collections
