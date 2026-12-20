#pragma once

#include "Simulation/Initialization/Types.hpp"

#include <map>
#include <set>

namespace GameCore {
enum class PlayerTypes : int;
enum class LeaderTypes : int;
enum class CivilizationTypes : int;
}

namespace GameCore::Map {

enum class StartPosType : int { empty, player, leader, civilization, random_major, random_minor };
struct StartPosInfo {
    StartPosType type;
    union {
        PlayerTypes m_ePlayer;
        LeaderTypes m_eLeader;
        CivilizationTypes m_eCiv;
    };

    StartPosInfo();
    constexpr StartPosInfo(StartPosType kind, int value = -1) : type(kind) {
        if (kind == StartPosType::leader) m_eLeader = LeaderTypes(value);
        else if (kind == StartPosType::civilization) m_eCiv = CivilizationTypes(value);
        else m_ePlayer = PlayerTypes(value);
    }
    [[nodiscard]] constexpr int Index() const {
        if (type == StartPosType::leader) return int(m_eLeader);
        if (type == StartPosType::civilization) return int(m_eCiv);
        return int(m_ePlayer);
    }
    static StartPosInfo Info(StartPosType);
    static StartPosInfo RandomMajor();
    static StartPosInfo RandomMinor();
    static StartPosInfo PlayerInfo(int);
    static StartPosInfo None();
    bool operator==(const StartPosInfo&) const noexcept;
};

} // namespace GameCore::Map

namespace Simulation::Initialization {

using StartType = GameCore::Map::StartPosType;
using GameCore::Map::StartPosInfo;

struct StartPositioner {
    std::map<Id, StartPosInfo> positions;
    std::set<Id> starting_plots;
    [[nodiscard]] Id GetStartPosition(StartPosInfo info) const;
    [[nodiscard]] Id GetStartPositionCount(StartPosInfo info) const;
    [[nodiscard]] Id GetStartPositionByIndex(Id index, StartPosInfo info) const;
};

} // namespace Simulation::Initialization
