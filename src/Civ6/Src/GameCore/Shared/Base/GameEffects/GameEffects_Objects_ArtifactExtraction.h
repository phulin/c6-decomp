#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Instance; }
namespace GameEffects { class IModifierObject; }
namespace GameEffects { class IModifierObjectInterface; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Objects { class ArtifactExtraction; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const std::shared_ptr<GameEffects::Objects::ArtifactExtraction> &);
}

namespace GameEffects::Objects {

class ArtifactExtraction final : public GameEffects::Objects::ModifierObject, public GameEffects::IGameInterface, public GameEffects::IPlotInterface, public GameEffects::IRandomInterface {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const std::shared_ptr<GameEffects::Objects::ArtifactExtraction> &);
    enum RandNumber { size = 1, };
    GameCore::PlotCoord m_PlotID;
    int m_Turn;
    int m_RandNumbers[1];
public:
    // XP2 declaration 0x23723d0
    ArtifactExtraction(GameCore::PlotCoord iPlotId, int iTurn);
    // XP2 declaration 0x23724a0
    virtual ~ArtifactExtraction() {}
    // XP2 declaration 0x23724c0
    virtual GameEffects::ModifierObjectTypeId GetTypeId() const;
    // XP2 declaration 0x2372560
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);
    // XP2 declaration 0x2372650
    virtual std::string ToString() const;
    // XP2 declaration 0x23728e0
    virtual bool IsTemporary() const;
    // XP2 declaration 0x23724e0
    virtual std::string GetTypeName() const;
    // XP2 declaration 0x2372520
    virtual std::string GetName() const;
    // XP2 declaration 0x23727b0
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x2372860
    virtual bool operator==(const GameEffects::IModifierObject & rhs) const;
    // XP2 declaration 0x23728f0
    virtual GameCore::Game::Instance * EditGame();
    // XP2 declaration 0x2372910
    virtual const GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x2372930
    virtual const GameEffects::PlotReference GetPlot() const;
    // XP2 declaration 0x2372960
    virtual const GameEffects::PlotIndex GetPlotIndex() const;
    // XP2 declaration 0x2372990
    virtual const GameCore::PlotCoord GetPlotLocation() const;
    // XP2 declaration 0x23729d0
    virtual bool IsFixedLocation() const;
    // XP2 declaration 0x23729f0
    virtual int GetRandomValue(int iIndex) const;
};

} // namespace GameEffects::Objects

#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
namespace GameEffects::Objects {
inline ArtifactExtraction::ArtifactExtraction(GameCore::PlotCoord plotId, int turn) {
    m_PlotID = plotId;
    m_Turn = turn;
    m_RandNumbers[0] = GameCore::Context::Globals::GetGame()->GetRandNum(
        100, "Random value for UnitDeath Object");
}
}
namespace GameEffects::Objects {
}
