#include "GameCore/Unit/CombatModifiers.hpp"
#include "FixedPointT.inl"
#include <climits>
#include "Platform/Memory.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"

namespace GameCore::Rules::Combat {

// Linux XP2 RVA 0x2bd88b0
bool Instance::IsKindOf(uint type) const {
    if (type == 0x8256dbe1) return true;
    if (!type) return true;
    return false;
}

// Linux XP2 RVA 0x2bd88d0
bool Instance::IsFinalKindOf(uint type) const {
    return type == 0x8256dbe1;
}

// Linux XP2 RVA 0x2bd8920
void Instance::Write(::Serialization::OStream &) {}

} // namespace GameCore::Rules::Combat

// Linux XP2 RVA 0x2bd8940
void GameCore::Rules::Combat::Instance::InitializePostLoad() {}

namespace GameCore::Rules::Combat {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bd8820
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Combat.cpp",
            68, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bd88a0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bd88e0
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bd8910
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bd8930
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bd8950
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2be25d0
uint Instance::GetID() const { return 0x8256dbe1; }

} // namespace GameCore::Rules::Combat

namespace GameCore::Rules::Combat {

// Linux XP2 RVA 0x2be20e0
Instance::DamageParameters::DamageParameters()
    : xAttackerStrength(0), xDefenderStrength(0), iDefenderMaxHitPoints(0),
      iOuterDefenseDamage(0), iOuterDefenseMaxHitPoints(0), eDefenseType(DefenseTypes::NO_DEFENSE),
      xPowerScaling(1), iMinimumDamage(0), iBaseDamage(0), iPowerDampener(0),
      iMaxExtraDamage(0), bUseAverage(false), bBypassDefenses(false) {}

// Linux XP2 RVA 0x2be1b80
int Instance::GetMinimumCoastalRaidMovement(const Unit::Instance* unit) {
    const int raid = Context::Globals::GetParameters()->COASTAL_RAID_ADVANCED_MOVEMENT_COST();
    const int pillage = Context::Globals::GetParameters()->PILLAGE_ADVANCED_MOVEMENT_COST();
    const int normal = Context::Globals::GetParameters()->PILLAGE_MOVEMENT_COST();
    int cost = INT_MAX;
    if (unit->GetCombatModifiers().GetAdvancedCoastalRaid()) cost = raid;
    cost = std::max(raid, cost);
    const bool advancedPillaging = unit->GetCombatModifiers().GetAdvancedPillaging();
    int pillageCost = std::min(cost, pillage);
    if (!advancedPillaging) pillageCost = cost;
    cost = std::min(pillageCost, normal);
    return cost == INT_MAX ? unit->GetMaxMoves() : cost;
}

} // namespace GameCore::Rules::Combat
