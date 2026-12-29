#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Remapping.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_City_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Unit_Serializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"

namespace GameCore::WorldBuilder::Player::Remapping {

static RemapList ms_kRemapList;

// Linux XP2 RVA 0x2d6ebf0
void Manager::ClearList() {
    ms_kRemapList.clear();
}

// Linux XP2 RVA 0x2d6ec40
const Entry* Manager::FindTarget(PlayerTypes ePlayer) {
    return ms_kRemapList.FindTarget(ePlayer);
}

// Linux XP2 RVA 0x2d6ec50
const Entry* Manager::FindSource(uint eWBPlayerID) {
    return ms_kRemapList.FindSource(eWBPlayerID);
}

// Linux XP2 RVA 0x2d6ec60
bool Manager::ReadFromSerializationDatabase(IDatabasePtr pkDatabase) {
    ClearList();
    if (pkDatabase) {
        bool result = Player::Serializer::GetRemappingList(pkDatabase, ms_kRemapList);
        result &= City::Serializer::GetRemappingList(pkDatabase, ms_kRemapList);
        result &= Unit::Serializer::GetRemappingList(pkDatabase, ms_kRemapList);
        return result;
    }
    return true;
}

// Linux XP2 RVA 0x2d6ecc0
bool Manager::ResolveRemapping(const GameCore::Configuration::Game::Instance& kConfig) {
    for (const auto& player : kConfig.GetPlayers()) {
        if (!player.IsParticipant()) continue;
        const char* civilization = player.GetCivilizationTypeName(false);
        const char* leader = player.GetLeaderTypeName(false);
        bool bestCivilization = false;
        bool bestLeader = false;
        Entry* best = nullptr;
        for (auto& entry : ms_kRemapList) {
            if (entry.eTargetPlayer == PlayerTypes(-1)) {
                const int civilizationOrder = entry.szCivilizationType.Compare(civilization);
                const int leaderOrder = entry.szLeaderType.Compare(leader);
                if (civilizationOrder == 0 || leaderOrder == 0) {
                    if (!best) {
                        best = &entry;
                        bestLeader = leaderOrder == 0;
                        bestCivilization = civilizationOrder == 0;
                    } else if (!bestLeader && leaderOrder == 0) {
                        best = &entry;
                        bestLeader = true;
                        bestCivilization = civilizationOrder == 0;
                    } else if (!bestCivilization && civilizationOrder == 0) {
                        const bool sameLeader = leaderOrder == 0;
                        if (!bestLeader || sameLeader) {
                            best = &entry;
                            bestLeader = sameLeader;
                            bestCivilization = true;
                        }
                    }
                    if (best && bestLeader && bestCivilization) break;
                }
            }
        }
        if (best) best->eTargetPlayer = player.GetID();
    }
    for (auto& entry : ms_kRemapList) static_cast<void>(entry);
    return true;
}

// Linux XP2 RVA 0x2d6eb90
const Entry* RemapList::FindTarget(PlayerTypes ePlayer) const {
    for (const auto& entry : *this)
        if (entry.eTargetPlayer == ePlayer) return &entry;
    return nullptr;
}

// Linux XP2 RVA 0x2d6ebc0
const Entry* RemapList::FindSource(uint uiWBPlayerID) const {
    for (const auto& entry : *this)
        if (entry.uiWorldBuilderPlayerID == uiWBPlayerID) return &entry;
    return nullptr;
}

} // namespace GameCore::WorldBuilder::Player::Remapping
