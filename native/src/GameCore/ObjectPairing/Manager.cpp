#include "GameCore/ObjectPairing/Manager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"

// Linux XP2 RVA 0x2696790
void GameCore::ObjectPairing::Manager::DoTurn() {
}

namespace GameCore::ObjectPairing {

// Linux XP2 RVA 0x2696750
void Manager::Uninitialize() { Reset(); }

} // namespace GameCore::ObjectPairing
