#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.h"

namespace GameCore::Cache::Barbarian {

// Linux XP2 RVA 0x2708a00
bool Manager::Values::operator==(const Values&) const { return true; }

// Linux XP2 RVA 0x27089a0
void Manager::Initialize(const GameCore::Barbarian::Manager*, bool) {}

// Linux XP2 RVA 0x27089b0
void Manager::Fill(const GameCore::Barbarian::Manager*, Values&, bool) {}

// Linux XP2 RVA 0x27089c0
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x27089e0
void Manager::Check(const GameCore::Barbarian::Manager*, const Values&) {}

} // namespace GameCore::Cache::Barbarian

namespace GameCore::Cache::Barbarian {

// Linux XP2 RVA 0x2708b90
Localization::String Manager::GetTribeConversionDisabledHelp(int index) const {
    Localization::String help;
    const auto& clans = GameCore::Barbarian::Manager::Get().GetClansManager();
    if (clans.IsActive()) {
        const auto& tribes = GameCore::Barbarian::Manager::Get();
        const auto tribe = tribes.GetTribe(index);
        if (clans.CountConversionCandidatesAvailable() <= 0)
            help = "LOC_TRIBE_BANNER_CONVERSION_TIP_DISABLED_NO_CANDIDATES";
        else if (!clans.IsTribeValidCityLocation(tribe))
            help = "LOC_TRIBE_BANNER_CONVERSION_TIP_DISABLED_INVALID_LOCATION";
    }
    return help;
}

} // namespace GameCore::Cache::Barbarian

namespace GameCore::Cache::Barbarian {

// Linux XP2 RVA 0x2708a10
int Manager::GetTribeIndexAtLocation(int x, int y) const {
    const auto& tribes = GameCore::Barbarian::Manager::Get();
    const auto tribe = tribes.GetTribeByCampLocation(PlotCoord(x, y));
    return tribe ? tribe->GetTribeIndex() : -1;
}

} // namespace GameCore::Cache::Barbarian
