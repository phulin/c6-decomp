#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Cache/Barbarian/Manager.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "Localization/String.hpp"
#include "auto/GameCore/Barbarian/Manager.inl"
#include "auto/GameCore/Barbarian/Instance.inl"
#include "auto/GameCore/Barbarian/ClansManager.inl"
#include "auto/Data/TypedVariant.inl"

namespace GameCore::Cache::Barbarian {

using Tribes = GameCore::Barbarian::Manager;

// Linux XP2 RVA 0x2708a10
int Manager::GetTribeIndexAtLocation(int x, int y) const {
    const auto& tribes = Tribes::Get();
    const auto tribe = tribes.GetTribeByCampLocation(PlotCoord(x, y));
    return tribe ? tribe->GetTribeIndex() : -1;
}

BarbarianTribeTypes Manager::GetTribeType(int index) const {
    const auto& tribes = Tribes::Get();
    const auto tribe = tribes.GetTribe(index);
    return tribe ? tribe->GetTribeType() : static_cast<BarbarianTribeTypes>(-1);
}

BarbarianNameTypes Manager::GetTribeNameType(int index) const {
    const auto& tribes = Tribes::Get();
    const auto tribe = tribes.GetTribe(index);
    return tribe ? tribe->GetTribeNameType() : static_cast<BarbarianNameTypes>(-1);
}

PlotCoord Manager::GetTribeCampLocation(int index) const {
    const auto& tribes = Tribes::Get();
    const auto tribe = tribes.GetTribe(index);
    if (tribe) return tribe->GetCampLocation();
    return PlotCoord();
}

int Manager::GetTribeConversionPointsRequired(int) const {
    const auto& clans = Tribes::Get().GetClansManager();
    return clans.IsActive() ? clans.GetConversionPointThreshold() : 0;
}

int Manager::GetTribeConversionPoints(int index) const {
    const auto& tribes = Tribes::Get();
    const auto tribe = tribes.GetTribe(index);
    return tribe ? tribe->GetConversionPoints() : 0;
}

int Manager::GetTribeConversionPercent(int index) const {
    const auto& tribes = Tribes::Get();
    const auto tribe = tribes.GetTribe(index);
    return tribe ? tribe->GetConversionPercent() : 0;
}

// Linux XP2 RVA 0x2708b90
Localization::String Manager::GetTribeConversionDisabledHelp(int index) const {
    Localization::String help;
    const auto& clans = Tribes::Get().GetClansManager();
    if (clans.IsActive()) {
        const auto& tribes = Tribes::Get();
        const auto tribe = tribes.GetTribe(index);
        if (clans.CountConversionCandidatesAvailable() <= 0)
            help = "LOC_TRIBE_BANNER_CONVERSION_TIP_DISABLED_NO_CANDIDATES";
        else if (!clans.IsTribeValidCityLocation(tribe))
            help = "LOC_TRIBE_BANNER_CONVERSION_TIP_DISABLED_INVALID_LOCATION";
    }
    return help;
}

int Manager::GetTribeBribeTurnsRemaining(int index, PlayerTypes player) const {
    if (player == PlayerTypes::NO_PLAYER) return 0;
    const auto& tribes = Tribes::Get();
    const auto tribe = tribes.GetTribe(index);
    return tribe ? tribe->GetPlayerBribeTurnsRemaining(player) : 0;
}

const Unit::Instance* Manager::GetTribeRansomUnit(int index, PlayerTypes player) const {
    if (player == PlayerTypes::NO_PLAYER) return nullptr;
    const auto& tribes = Tribes::Get();
    const auto tribe = tribes.GetTribe(index);
    const auto unit = tribe ? tribe->FindFirstRansomUnit(player) : nullptr;
    return unit ? Context::GetUnit(unit->GetComponentID()) : nullptr;
}

template<unsigned key>
static __forceinline PlayerTypes IncitePlayer(int index) {
    const auto& tribes = Tribes::Get();
    const auto tribe = tribes.GetTribe(index);
    if (!tribe) return PlayerTypes::NO_PLAYER;
    const auto value = tribe->GetDynamicProperties().FindVariant(key);
    return value ? static_cast<PlayerTypes>(static_cast<int>(*value)) : PlayerTypes::NO_PLAYER;
}

PlayerTypes Manager::GetTribeInciteTargetPlayer(int index) const { return IncitePlayer<0x0b1365e2>(index); }
PlayerTypes Manager::GetTribeInciteSourcePlayer(int index) const { return IncitePlayer<0x7597d9a4>(index); }

int Manager::GetTribeInciteCost(int index, PlayerTypes by, PlayerTypes against) const {
    const auto& clans = Tribes::Get().GetClansManager();
    return clans.IsActive() ? clans.GetInciteClanGoldCost(index, by, against) : 0;
}

eastl::vector<PlayerTypes> Manager::GetTribeInciteTargets(int index, PlayerTypes player) const {
    eastl::vector<PlayerTypes> result;
    if (!Tribes::Get().GetClansManager().IsActive()) return result;
    const auto& tribes = Tribes::Get();
    const auto* tribe = tribes.GetTribe(index);
    if (player != PlayerTypes::NO_PLAYER) {
        for (auto target : tribe->GetAvailableInciteTargetsForPlayer(player))
            result.push_back(target.m_Element);
    } else {
        for (auto target : tribe->GetInciteTargets())
            result.push_back(target.m_Element);
    }
    return result;
}

bool Manager::IsClanExcludeUnitType(UnitTypes type) const {
    return Tribes::Get().GetClansManager().IsClanExcludeUnitType(type);
}

} // namespace GameCore::Cache::Barbarian
