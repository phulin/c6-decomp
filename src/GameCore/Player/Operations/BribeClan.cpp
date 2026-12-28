#include "GameCore/Player/Operations/BribeClan.hpp"
#include "FixedPointT.inl"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Player/Operations/BribeClan.cpp.h"

namespace GameCore::Player::Operations {

















} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

BaseHandler * BribeClan::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Player_Operations_BribeClan.cpp",
        201, 51, 0) BribeClan();
}

} // namespace GameCore::Player::Operations
