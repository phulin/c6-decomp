#include "GameEffects/PlotYields.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Collections/AllPlotYields.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x23f1810
PlotYields::~PlotYields() = default;

} // namespace GameEffects

// Linux XP2 RVA 0x233ec90
const GameEffects::ModifierObjectReferenceList & GameEffects::PlotYields::GetCollection() const { return m_Objects; }

// Linux XP2 RVA 0x233ed30
GameEffects::SignalWithObject & GameEffects::PlotYields::GetCollectionItemAddedEvent() { return m_CollectionItemAddedEvent; }
