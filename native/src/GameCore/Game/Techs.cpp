#include "GameCore/Game/Techs.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2c8c0
void Techs::Uninitialize() { ClearTechs(); }

// Linux XP2 RVA 0x2a2d110
void Techs::Reset() {
    ClearTechs();
}

} // namespace GameCore::Game
