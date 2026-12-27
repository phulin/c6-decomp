#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Diplomacy/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Data/TypedVariant.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Rules/Diplomacy/Instance.cpp.h"

// Linux XP2 RVA 0x2be2710
void GameCore::Rules::Diplomacy::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Diplomacy {

// Linux XP2 RVA 0x2be2680
bool Instance::IsKindOf(uint type) const {
    if (type == 0xfc731e25) return true;
    if (type) return false;
    return true;
}

// Linux XP2 RVA 0x2be26a0
bool Instance::IsFinalKindOf(uint type) const { return type == 0xfc731e25; }

// Linux XP2 RVA 0x2be2b80
uint Instance::GetID() const { return 0xfc731e25; }

} // namespace GameCore::Rules::Diplomacy

// Linux XP2 RVA 0x2be26f0
void GameCore::Rules::Diplomacy::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Diplomacy {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2be25f0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Diplomacy.cpp",
            33, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2be2670
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2be26b0
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2be26e0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2be2700
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2be2720
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Diplomacy

namespace GameCore::Rules::Diplomacy {

// Linux XP2 RVA 0x2be2750
bool Instance::AlliesShareVisibility() {
    return static_cast<bool>(Context::Globals::GetConfiguration()->GetGameValues().GetVariant(0x4c8f8e79u));
}

// Linux XP2 RVA 0x2be2780
void Instance::ViewPlot(GameCore::PlayerTypes viewer, const GameCore::Map::Plot::Instance* plot,
                        int revealed_from_plot, bool, GameCore::RevealedState state,
                        GameCore::Player::ComponentID viewing_object) {
    if (!plot || state == GameCore::RevealedState::NOT_REVEALED) return;

    const GameCore::PlayerTypes owner = plot->GetOwner();
    if (!GameCore::Player::Manager::GetInstance().IsValid(owner)) return;
    if (owner == viewer) return;

    if (GameCore::Player::Manager::GetInstance().GetPlayer(owner).IsHuman()) {
        const auto& visibility = Context::Globals::GetPlayerVisibility().GetVisibility(owner);
        if (revealed_from_plot >= 0 && !visibility.IsRevealed(revealed_from_plot)) return;
        GameCore::Player::Manager::GetInstance().Meet(owner, viewer, plot, viewing_object);
    } else {
        GameCore::Player::Manager::GetInstance().Meet(viewer, owner, plot, viewing_object);
    }
}

// Linux XP2 RVA 0x2be2880
void Instance::ViewUnit(GameCore::PlayerTypes viewer, const GameCore::Unit::Instance* unit,
                        const GameCore::Map::Plot::Instance* plot, int revealed_from_plot, bool,
                        GameCore::Player::ComponentID viewing_object) {
    if (!unit) return;

    const GameCore::PlayerTypes owner = unit->GetOwner();
    if (Context::Globals::GetPlayer(owner).IsHuman()) {
        const auto& visibility = Context::Globals::GetPlayerVisibility().GetVisibility(owner);
        if (revealed_from_plot < 0) {
            GameCore::Player::Manager::GetInstance().Meet(
                owner, viewer, plot, GameCore::Player::ComponentID());
        } else {
            if (!visibility.IsRevealed(revealed_from_plot)) return;
            auto& players = GameCore::Player::Manager::GetInstance();
            players.Meet(owner, viewer, Context::Globals::GetMap()->GetPlot(revealed_from_plot),
                         viewing_object);
        }
    } else {
        GameCore::Player::Manager::GetInstance().Meet(viewer, owner, plot, viewing_object);
    }
}

// Linux XP2 RVA 0x2be2980
void Instance::UnitMoved(const GameCore::Unit::Instance* unit, const GameCore::PlotCoord) {
    const GameCore::PlotCoord location = unit->GetLocation();
    if (!location.IsValid()) return;

    const GameCore::PlayerTypes owner = unit->GetOwner();
    const bool owner_is_human = unit->IsHuman();
    const auto& visibility = Context::Globals::GetPlayerVisibility();
    auto& players = GameCore::Player::Manager::GetInstance();
    for (const auto* player : players.GetAlive()) {
        if (player->GetID() == owner) continue;
        if (player->IsHuman() || !owner_is_human) {
            if (!visibility.GetVisibility(player->GetID()).IsVisible(location)) continue;
            if (player->GetDiplomacy().HasMet(owner)) continue;
            players.Meet(player->GetID(), owner, unit->GetPlot(), GameCore::Player::ComponentID());
        }
    }
}

// Linux XP2 RVA 0x2be2ae0
int Instance::GetWorldCongressTurnsBetweenSessions() {
    auto& economy = Economic::Get();
    const int turns = Context::Globals::GetParameters()->WORLD_CONGRESS_MAX_TIME_BETWEEN_MEETINGS();
    return economy.AdjustForGameSpeed(turns, GameSpeed_ScalingTypes::SCALING_HALF);
}

// Linux XP2 RVA 0x2be2b10
int Instance::GetWorldCongressTurnsBetweenSpecialSessions() {
    auto& economy = Economic::Get();
    const int turns = Context::Globals::GetParameters()->WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS();
    return economy.AdjustForGameSpeed(turns, GameSpeed_ScalingTypes::SCALING_HALF);
}

} // namespace GameCore::Rules::Diplomacy
