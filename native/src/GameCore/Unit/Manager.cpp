#include "GameCore/Unit/Manager.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/MovementNodeArray.hpp"
#include "GameCore/Unit/MovementObstacles.hpp"
#include "Serialization/IStream.hpp"

// Linux XP2 RVA 0x26aee70
void GameCore::Unit::Manager::Uninitialize() {
}
