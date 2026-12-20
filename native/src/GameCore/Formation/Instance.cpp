#include "GameCore/Formation/Instance.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/Formation/PathNode.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/Validation.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::Formation {

// Linux XP2 RVA 0x26b0d30
FAutoArchive & Instance::GetAutoArchive() { return m_syncArchive; }

} // namespace GameCore::Formation
