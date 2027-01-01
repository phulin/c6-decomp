#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotAdjacentFriendlyUnitTagMatches.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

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

// Linux XP2 RVA 0x238a860
// Linux XP2 RVA 0x238a8d0
PlotAdjacentFriendlyUnitTagMatches::~PlotAdjacentFriendlyUnitTagMatches() {
    m_OnUnitMovedEventHandle.Unsubscribe();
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

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches>> autoregPlotAdjacentFriendlyUnitTagMatches;

} // namespace

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238abd0
bool PlotAdjacentFriendlyUnitTagMatches::IsFriendlyUnit(
        GameCore::PlayerTypes observer, const GameCore::Player::Instance& other) const {
    return observer == other.GetID() || observer == other.GetInfluence().GetSuzerain() ||
           other.GetDiplomacy().HasAllied(observer) == true;
}

} // namespace GameEffects::Requirements
