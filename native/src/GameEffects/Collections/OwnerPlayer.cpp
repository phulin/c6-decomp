#include "GameEffects/Collections/OwnerPlayer.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2340d20
const char * OwnerPlayer::GetTypeName() { return "COLLECTION_OWNER_PLAYER"; }

// Linux XP2 RVA 0x2340d30
void OwnerPlayer::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Description("A player object that is inferred from the owner rather than the owner itself.  Useful when stacking limitations are necessary.");
    info.ContextInterface<GameEffects::IPlayerInterface>();
}

} // namespace GameEffects::Collections
