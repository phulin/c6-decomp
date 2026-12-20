#include "GameCore/Player/Operations/RansomClan.hpp"
#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x26a6b50
RansomClan::~RansomClan() = default;

} // namespace GameCore::Player::Operations
