#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Rules::Diplomacy {

enum class DiplomacyConfigurationKeys : uint { GAME_ALLIES_SHARE_VISIBILITY = 1284476537, };

} // namespace GameCore::Rules::Diplomacy

#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Rules/Diplomacy/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Diplomacy_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

namespace GameCore::Rules::Diplomacy {

// Linux XP2 RVA 0x2be2680
bool Instance::IsKindOf(uint type) const {
    if (type == 0 || type == 0xfc731e25) return true;
    return false;
}

// Linux XP2 RVA 0x2be26a0
bool Instance::IsFinalKindOf(uint type) const { return type == 0xfc731e25; }

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2be25f0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Rules_Diplomacy.cpp"),
            33, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2be2670
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2be26e0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2be2700
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2be2720
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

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
        if (revealed_from_plot < 0) {
            GameCore::Player::Manager::GetInstance().Meet(
                owner, viewer, plot, GameCore::Player::ComponentID());
        } else {
            if (!Context::Globals::GetPlayerVisibility().GetVisibility(owner).IsRevealed(revealed_from_plot)) return;
            GameCore::Player::Manager::GetInstance().Meet(owner, viewer, Context::Globals::GetMap()->GetPlot(revealed_from_plot),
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
    const int turns = Context::Globals::GetParameters()->WORLD_CONGRESS_MAX_TIME_BETWEEN_MEETINGS();
    return Economic::Get().AdjustForGameSpeed(turns, GameSpeed_ScalingTypes::SCALING_HALF);
}

// Linux XP2 RVA 0x2be2b10
int Instance::GetWorldCongressTurnsBetweenSpecialSessions() {
    const int turns = Context::Globals::GetParameters()->WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS();
    return Economic::Get().AdjustForGameSpeed(turns, GameSpeed_ScalingTypes::SCALING_HALF);
}

// Linux XP2 RVA 0x2be26b0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Diplomacy

// Linux XP2 RVA 0x2be26f0
void GameCore::Rules::Diplomacy::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2be2710
void GameCore::Rules::Diplomacy::Instance::InitializePostLoad() {
}
