#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"

// Linux XP2 RVA 0x2721f50
GameCore::Cache::Game::Instance& GameCore::Cache::Context::EditGame() {
    return EditInstance().EditGame();
}

namespace GameCore::Cache::Context {

// Linux XP2 RVA 0x2721d20
const GameCore::Cache::Game::Instance & GetGame() { return GetInstance().GetGame(); }

// Linux XP2 RVA 0x2721d40
const GameCore::Cache::Map::Instance & GetMap() { return GetInstance().GetMap(); }

// Linux XP2 RVA 0x2721d60
const GameCore::Cache::Player::Instance & GetPlayer(GameCore::PlayerTypes ePlayer) { return GetInstance().GetPlayer(ePlayer); }

// Linux XP2 RVA 0x2721f70
GameCore::Cache::Map::Instance & EditMap() { return EditInstance().EditMap(); }

// Linux XP2 RVA 0x2721f90
GameCore::Cache::Player::Instance & EditPlayer(GameCore::PlayerTypes ePlayer) { return EditInstance().EditPlayer(ePlayer); }

// Linux XP2 RVA 0x2721fb0
GameCore::Cache::Map::Player::Visibility::Instance & EditPlayerVisibility(GameCore::PlayerTypes ePlayer) { return EditInstance().EditPlayerVisibility(ePlayer); }

// Linux XP2 RVA 0x2721e40
GameCore::PlayerTypes GetLocalObserver() { return GetInstance().GetLocalObserver(); }

// Linux XP2 RVA 0x2721e30
GameCore::PlayerTypes GetLocalPlayer() { return GetInstance().GetLocalPlayer(); }

// Linux XP2 RVA 0x2721df0
const GameCore::Cache::Map::Player::Visibility::Instance & GetPlayerVisibility(GameCore::PlayerTypes ePlayer) { return GetInstance().GetPlayerVisibility(ePlayer); }

// Linux XP2 RVA 0x2721d80
const GameCore::Cache::Player::Instance * GetValidPlayer(GameCore::PlayerTypes ePlayer) {
    if (IsInitialized()) return GetInstance().GetValidPlayer(ePlayer);
    return nullptr;
}

} // namespace GameCore::Cache::Context

namespace GameCore::Cache::Context {

// Linux XP2 RVA 0x2721e70
const Unit::Instance* GetUnit(const GameCore::Player::ComponentID& id) {
    if (!id.IsValid() || !IsInitialized()) return nullptr;
    const auto& player = GetInstance().GetPlayer(id.GetOwner());
    return player.GetUnits().Find(id.GetID());
}

} // namespace GameCore::Cache::Context

namespace GameCore::Cache::Context {

// Linux XP2 RVA 0x2721e10
const Map::Player::Visibility::Manager& GetPlayerVisibility() {
    return GetInstance().GetPlayerVisibility();
}

} // namespace GameCore::Cache::Context

namespace GameCore::Cache::Context {

bool IsInitialized() { return HasInstance() && GetInstance().IsInitialized(); }

} // namespace GameCore::Cache::Context
