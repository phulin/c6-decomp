#include "GameCore/Quests/Logic/BaseQuest.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c94c30
BaseQuest::BaseQuest() = default;

} // namespace GameCore::Quests::Logic
