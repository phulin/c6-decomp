#include "GameEffects/Requirements/PlotAdjacentFriendlyUnitTagMatches.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "Types/Vector.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameEffects/Requirements/PlotAdjacentFriendlyUnitTagMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238a860
// Linux XP2 RVA 0x238a8d0
PlotAdjacentFriendlyUnitTagMatches::~PlotAdjacentFriendlyUnitTagMatches() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238a530
const char* PlotAdjacentFriendlyUnitTagMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TAG_MATCHES";
}

// Linux XP2 RVA 0x238a540
void PlotAdjacentFriendlyUnitTagMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Determine if a unit adjacent to the subject's plot matches the provided unit type or replacements.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("Tag")
        .Description("The tag to match against.")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .IsRequired();
    info.Argument("IncludeCenter")
        .Description("Whether or not to include the center hex.")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x238a5d0
bool PlotAdjacentFriendlyUnitTagMatches::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    auto tag = args.GetStringValue("Tag", "");
    m_bIncludeCenter = args.GetBooleanValue("IncludeCenter", true);

    if (!tag.empty()) {
        const auto* const tags = GameCore::Context::Globals::GetTags();
        auto* plotInterface = GetSubject()->QueryInterface<IPlotInterface>();
        if (tags && plotInterface) {
            uint32_t tagId = 0;
            if (tags->GetTagLookupId(tag.c_str(), tagId)) {
                const auto& units = GameCore::Definitions::GetUnitDefinitions();
                m_ValidUnitTypes.reserve(units.size());
                for (const auto& unit : units) {
                    bool hasTag = tags->HasTag(unit->GetTypeHash(), tagId);
                    m_ValidUnitTypes.push_back(hasTag);
                }

                if (!plotInterface->IsFixedLocation()) {
                    // Linux XP2 RVA 0x2405860
                    auto listener = [this](GameCore::Unit::Instance* unit, const GameCore::PlotCoord& from,
                                           const GameCore::PlotCoord& to) {
                        OnUnitMoved(unit, from, to);
                    };
                    auto& gameEvents = parameters.GameEffects.GetSignals();
                    m_OnUnitMovedEventHandle = gameEvents.OnUnitMoved.Subscribe(listener);
                }
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x238a8f0
RequirementState PlotAdjacentFriendlyUnitTagMatches::Test() {
    const auto& context = GetContext();
    const auto* plot = context->QueryInterface<IPlotInterface>();
    const auto* player = context->QueryInterface<IPlayerInterface>();
    if (plot && player) {
        const auto center = plot->GetPlotLocation();
        if (center.IsValid()) {
            const auto observer = player->GetPlayerId();
            const auto* map = GameCore::Context::Globals::GetMap();
            if (map) {
                const auto& units = map->GetUnits();
                const int layers = units.GetLayerCount();
                if (m_bIncludeCenter) {
                    for (int layer = 0; layer < layers; ++layer) {
                        const auto& ids = units.GetUnitsByIndex(center, layer);
                        for (auto id = ids.begin(); id != ids.end(); ++id) {
                            if (id->IsValid()) {
                                const auto* unit = GameCore::Unit::CManager::GetUnit(*id);
                                if (unit && unit->GetOwner() != GameCore::PlayerTypes::NO_PLAYER &&
                                    m_ValidUnitTypes[static_cast<int>(unit->GetType())] &&
                                    IsFriendlyUnit(observer, GameCore::Context::Globals::GetPlayer(unit->GetOwner())))
                                    return RequirementState::Met;
                            }
                        }
                    }
                }
                for (int direction = 0; direction < 6; ++direction) {
                    const auto* adjacent = map->GetAdjacentPlot(center, static_cast<GameCore::DirectionTypes>(direction));
                    if (adjacent) {
                        for (int layer = 0; layer < layers; ++layer) {
                            const auto& ids = units.GetUnitsByIndex(adjacent->GetLocation(), layer);
                            for (auto id = ids.begin(); id != ids.end(); ++id) {
                                if (id->IsValid()) {
                                    const auto* unit = GameCore::Unit::CManager::GetUnit(*id);
                                    if (unit && unit->GetOwner() != GameCore::PlayerTypes::NO_PLAYER &&
                                        m_ValidUnitTypes[static_cast<int>(unit->GetType())] &&
                                        IsFriendlyUnit(observer, GameCore::Context::Globals::GetPlayer(unit->GetOwner())))
                                        return RequirementState::Met;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x238abd0
bool PlotAdjacentFriendlyUnitTagMatches::IsFriendlyUnit(
        GameCore::PlayerTypes observer, const GameCore::Player::Instance& other) const {
    return other.GetID() == observer || other.GetInfluence().GetSuzerain() == observer ||
           other.GetDiplomacy().HasAllied(observer);
}

// Linux XP2 RVA 0x238ac20
void PlotAdjacentFriendlyUnitTagMatches::OnUnitMoved(
        GameCore::Unit::Instance* unit,
        const GameCore::PlotCoord& from,
        const GameCore::PlotCoord& to) {
    const auto* boundUnit = CascadeQueryInterface<GameEffects::IUnitInterface>();
    if (boundUnit && boundUnit->GetUnitComponentId() == unit->GetComponentID()) {
        Invalidate();
        return;
    }

    const auto* player = CascadeQueryInterface<GameEffects::IPlayerInterface>();
    const auto* plot = GetSubject()->QueryInterface<GameEffects::IPlotInterface>();
    if (!player || !plot) return;
    const auto observer = player->GetPlayerId();
    if (!m_ValidUnitTypes[static_cast<int>(unit->GetType())] ||
        !IsFriendlyUnit(observer, GameCore::Context::Globals::GetPlayer(unit->GetOwner()))) return;

    GameCore::PlotCoord unitLocation(to);
    const GameCore::PlotCoord subjectLocation = plot->GetPlotLocation();
    if (!subjectLocation.IsValid() || !unitLocation.IsValid()) return;
    if (unitLocation == subjectLocation) {
        if (m_bIncludeCenter) SetState(GameEffects::RequirementState::Met, true);
        else Invalidate();
        return;
    }

    bool leaving = false;
    const auto* map = GameCore::Context::Globals::GetMap();
    for (int direction = 0; direction < 6; ++direction) {
        const auto neighbor = map->GetAdjacentPlotLocation(
            subjectLocation, static_cast<GameCore::DirectionTypes>(direction));
        if (from == neighbor) leaving = true;
        if (neighbor == unitLocation) {
            SetState(GameEffects::RequirementState::Met, true);
            return;
        }
    }
    if (leaving || from == subjectLocation) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotAdjacentFriendlyUnitTagMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches>> autoregPlotAdjacentFriendlyUnitTagMatches;
}
