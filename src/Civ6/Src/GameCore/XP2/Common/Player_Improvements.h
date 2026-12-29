#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Player {

using ImprovementPlotVec = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Player

namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player { class Improvements; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Improvements &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Improvements &);
}

namespace GameCore::Player {

class Improvements {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Improvements &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Improvements &);
    FAutoArchiveClassContainer<GameCore::Player::Improvements> m_syncArchive;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Improvements> m_aiImprovements;
    FAutoVariable<unsigned int, GameCore::Player::Improvements> m_uiImprovementArraySize;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
public:
    // XP2 declaration 0x2b1ce00
    Improvements(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2b1cf00
    ~Improvements();
    // XP2 declaration 0x2b1cf40
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x2b1cff0
    void Uninitialize();
    // XP2 declaration 0x2b1cfb0
    void Reset();
    // XP2 declaration 0x2b1d000
    void AddImprovement(int iPlotID);
    // XP2 declaration 0x2b1d090
    void RemoveImprovement(int iPlotID);
    // XP2 declaration 0x27dcaf0
    uint GetImprovementPlotListSize() const;
    // XP2 declaration 0x2b1d110
    void GetImprovementPlots(int * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x20e0990
    const GameCore::Player::ImprovementPlotVec & GetImprovementPlots() const;
    // XP2 declaration 0x2b1d180
    bool OwnsImprovementAtPlot(int iPlotID) const;
    // XP2 declaration 0x2b1d1d0
    bool IsOccupiedByEnemy(int iPlotID) const;
    // XP2 declaration 0x2b1d270
    GameCore::PlayerTypes GetOccupyingPlayer(int iPlotID) const;
    // XP2 declaration 0x2b1d570
    const GameCore::Player::Instance & GetPlayer() const;
    GameCore::Player::Instance & EditPlayer();
};

} // namespace GameCore::Player

namespace GameCore::Player {
inline uint Improvements::GetImprovementPlotListSize() const {
    return m_aiImprovements.get().size();
}
}

namespace GameCore::Player {
inline const ImprovementPlotVec& Improvements::GetImprovementPlots() const {
    return m_aiImprovements.get();
}
}
namespace GameCore::Player {
inline const GameCore::Player::Instance & Improvements::GetPlayer() const { return *m_pPlayer; }
}
