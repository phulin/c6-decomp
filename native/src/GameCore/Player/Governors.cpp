#include "GameCore/Player/Governors.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/IInstance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"

// Linux XP2 RVA 0x2b099e0
void GameCore::Player::Governors::Uninitialize() {
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b09560
GameCore::Player::Governors * Governors::Create() { return new Governors; }

// Linux XP2 RVA 0x2b0c910
bool Governors::IsGovernorEstablished(GameCore::Governor::Instance * governor) {
    return governor && governor->IsEstablished();
}

} // namespace GameCore::Player
