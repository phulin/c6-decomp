#include "GameEffects/Requirements/PlotUnitEmbarked.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c8db0
void PlotUnitEmbarked::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c8e70
// Linux XP2 RVA 0x23c8ed0
PlotUnitEmbarked::~PlotUnitEmbarked() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c8da0
const char* PlotUnitEmbarked::GetTypeName() {
    return "REQUIREMENT_PLOT_UNIT_EMBARKED";
}

// Linux XP2 RVA 0x23c8dc0
bool PlotUnitEmbarked::PlotRequirement_OnInitialize(const RequirementParameters& parameters) {
    m_OnUnitMovedEventHandle = parameters.GameEffects.GetSignals().OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x2419010
        [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            OnUnitMoved(pUnit, from, to);
        });
    return true;
}

} // namespace GameEffects::Requirements
