#pragma once
namespace GameCore::Cache::Lua::XP1 { class IMap; }
namespace GameCore::Cache::Lua { class IMap; }
namespace GameCore::Cache::Map::Plot { class Instance; }
namespace GameCore::Lua { class IMap; }

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::City {

class Placement {
    friend class ::GameCore::Cache::Lua::XP1::IMap;
    friend class ::GameCore::Cache::Lua::IMap;
    friend class ::GameCore::Cache::Map::Plot::Instance;
    friend class ::GameCore::Lua::IMap;
public:
    struct Parameters;
private:
    enum PLACEMENT_RESULT { INVALID_LOCATION = 0, VALID_LOCATION = 1, };
public:
    struct Parameters {
        GameCore::PlotCoord m_kWhere;
        // XP2 declaration 0x263d9b0
        Parameters() = default;
        Parameters(int, int);
        // XP2 declaration 0x28bcf00
        Parameters(const GameCore::PlotCoord & kWhere);
    };
    // XP2 declaration 0x28bd1c0
    static GameCore::City::Placement::PLACEMENT_RESULT Set(GameCore::City::Instance * pkInstance, int iX, int iY, bool bCopyingCity);
    // XP2 declaration 0x2a5c7a0
    static GameCore::City::Placement::PLACEMENT_RESULT Set(GameCore::City::Instance * pkInstance, const GameCore::PlotCoord & kWhere, bool bCopyingCity);
    // XP2 declaration 0x28bdc60
    static GameCore::City::Placement::PLACEMENT_RESULT Set(GameCore::District::Instance * pkInstance, int iX, int iY);
    // XP2 declaration 0x28607a0
    static GameCore::City::Placement::PLACEMENT_RESULT Set(GameCore::District::Instance * pkInstance, const GameCore::PlotCoord & kWhere);
    // XP2 declaration 0x28bd810
    static void Remove(GameCore::City::Instance * pkInstance);
    // XP2 declaration 0x28bd7a0
    static GameCore::City::Placement::PLACEMENT_RESULT IsValidLocation(GameCore::City::Instance * pkInstance, int iX, int iY);
    static GameCore::City::Placement::PLACEMENT_RESULT IsValidLocation(GameCore::City::Instance *, const GameCore::PlotCoord &);
    // XP2 declaration 0x28bda20
    static GameCore::City::Placement::PLACEMENT_RESULT IsValidFoundLocation(GameCore::PlayerTypes ePlayer, int iX, int iY);
    // XP2 declaration 0x21269c0
    static GameCore::City::Placement::PLACEMENT_RESULT IsValidFoundLocation(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kWhere);
};

// Linux XP2 RVA 0x28bcf00
inline Placement::Parameters::Parameters(const PlotCoord& kWhere) : m_kWhere(kWhere) {}

inline GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::City::Instance * pkInstance, const GameCore::PlotCoord & kWhere, bool bCopyingCity) {
    return Set(pkInstance, kWhere.x, kWhere.y, bCopyingCity);
}
}
namespace GameCore::City {
inline GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::District::Instance * pkInstance, const GameCore::PlotCoord & kWhere) {
    return Set(pkInstance, kWhere.x, kWhere.y);
}
}
namespace GameCore::City {
inline GameCore::City::Placement::PLACEMENT_RESULT Placement::IsValidFoundLocation(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kWhere) {
    return IsValidFoundLocation(ePlayer, kWhere.x, kWhere.y);
}
}
