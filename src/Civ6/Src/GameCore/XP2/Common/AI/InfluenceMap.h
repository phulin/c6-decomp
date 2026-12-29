#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI { class InfluenceMap; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::InfluenceMap &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::InfluenceMap &);
}

namespace GameCore::AI {

class InfluenceMap {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::InfluenceMap &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::InfluenceMap &);
    using LocationVector = ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> >;
    static const int CITY_INFLUENCE_VALUE = 5;
    FAutoArchiveClassContainer<GameCore::AI::InfluenceMap> m_syncArchive;
    GameCore::Player::Instance * m_player;
    GameCore::Message::Handle m_unitDiedHandle;
    FAutoVariable<::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::InfluenceMap> m_influence;
    FAutoVariable<::Types::Vector<short, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::InfluenceMap> m_religiousInfluence;
public:
    // XP2 declaration 0x2140eb0
    InfluenceMap();
    // XP2 declaration 0x2140fe0
    ~InfluenceMap();
    // XP2 declaration 0x21410c0
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x2141060
    void Uninitialize();
    // XP2 declaration 0x2141230
    void UpdateInfluenceMap();
    // XP2 declaration 0x2141d50
    uint NumCells() const;
    // XP2 declaration 0x2141d60
    int GetInfluence(int index) const;
    // XP2 declaration 0x2141db0
    int GetInfluence(const GameCore::PlotCoord & plot) const;
    // XP2 declaration 0x2141de0
    int GetReligiousInfluence(int index) const;
    // XP2 declaration 0x2141e30
    const GameCore::Map::Plot::Instance * GetSafestMovePlotFor(GameCore::Unit::Instance * unit, GameCore::FixedPoint range, const GameCore::AI::InfluenceMap::LocationVector * excludedPlots, bool canSwap, GameCore::PlotCoord goal, int needMovesLeft) const;
    // XP2 declaration 0x2708950
    const short * front() const;
private:
    // XP2 declaration 0x21411b0
    void Allocate();
    // XP2 declaration 0x2141bf0
    bool ShouldIgnorePlayer(const GameCore::Player::Instance & player) const;
    // XP2 declaration 0x2141c10
    bool ShouldIgnoreUnit(const GameCore::Unit::Instance & unit) const;
    // XP2 declaration 0x2142490
    bool ShouldIgnoreCity(const GameCore::City::Instance & city) const;
    // XP2 declaration 0x2141c80
    bool ShouldIgnoreDistrict(const GameCore::District::Instance & district) const;
};

} // namespace GameCore::AI

namespace GameCore::AI {
inline const short * InfluenceMap::front() const {
    return m_influence.get().data();
}
}
