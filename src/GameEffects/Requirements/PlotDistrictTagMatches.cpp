#include "GameEffects/Requirements/PlotDistrictTagMatches.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "au/GameEffects/Requirements/PlotDistrictTagMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c6480
// Linux XP2 RVA 0x23c6560
PlotDistrictTagMatches::~PlotDistrictTagMatches() {
    m_DistrictBuiltEventHandle.Unsubscribe();
    m_DistrictDestroyedEventHandle.Unsubscribe();
    m_DistrictPillagedEventHandle.Unsubscribe();
    m_DistrictRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c6090
const char* PlotDistrictTagMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_DISTRICT_TAG_MATCHES";
}

// Linux XP2 RVA 0x23c60a0
void PlotDistrictTagMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot contains a District with the provided tag.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("Tag")
        .Description("The tag to check that the district contains.")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .IsRequired();
    info.Argument("MustBeFunctioning")
        .Description("Require the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("false");
}

// Linux XP2 RVA 0x23c6620
void PlotDistrictTagMatches::OnDistrictUpdated(const GameEffects::DistrictReference & district) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotLocation() == district->GetLocation()) Invalidate();
}

// Linux XP2 RVA 0x23c6130
bool PlotDistrictTagMatches::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Tag = arguments.GetStringValue("Tag", "");
    if (m_Tag.empty()) return false;

    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_DistrictBuiltEventHandle = signals_.OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x2417d50
        [this](GameCore::District::Instance* const& district, bool) {
            OnDistrictUpdated(district);
        });
    }
    // Linux XP2 RVA 0x2417e30
    const auto changed = [this](GameCore::District::Instance* const& district) {
        OnDistrictUpdated(district);
    };
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_DistrictDestroyedEventHandle = signals_.OnDistrictDestroyed.Subscribe(changed);
    }
    if (m_bMustBeFunctioning) {
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_DistrictPillagedEventHandle = signals_.OnDistrictPillaged.Subscribe(changed);
        }
        {
        auto& signals_ = parameters.GameEffects.GetSignals();
        m_DistrictRepairedEventHandle = signals_.OnDistrictRepaired.Subscribe(changed);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23c6580
GameEffects::RequirementState PlotDistrictTagMatches::TestPlot(
    const GameCore::Map::Plot::Instance* plot) {
    const auto* district = GameCore::City::CManager::GetDistrictAt(plot->GetLocation());
    if (!district || !GameCore::Rules::Districts::Get().IsActive(district))
        return GameEffects::RequirementState::NotMet;
    if (m_bMustBeFunctioning &&
        !GameCore::Rules::Districts::Get().IsFunctioning(district))
        return GameEffects::RequirementState::NotMet;
    auto* tags = GameCore::Context::Globals::GetTags();
    return tags->HasTag(district->GetTypeHash(), m_Tag)
        ? GameEffects::RequirementState::Met
        : GameEffects::RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotDistrictTagMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotDistrictTagMatches>> autoregPlotDistrictTagMatches;
}
