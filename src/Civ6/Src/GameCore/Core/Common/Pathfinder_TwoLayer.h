#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Formation { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Pathfinder { class InitializationParameters; }
namespace GameCore::Pathfinder { class WorkingNode; }

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"

namespace GameCore::Pathfinder {

class TwoLayer : public GameCore::Pathfinder::Instance {
    GameCore::Pathfinder::WorkingNode ** m_ppaaPartialMoveNodes;
public:
    // XP2 declaration 0x2a53e50
    TwoLayer();
    // XP2 declaration 0x2a53e80
    // XP2 declaration 0x2a53ec0
    virtual ~TwoLayer();
    // XP2 declaration 0x2a53ee0
    virtual void Initialize(const GameCore::Pathfinder::InitializationParameters & kParams);
    // XP2 declaration 0x2a540c0
    virtual void Uninitialize();
    // XP2 declaration 0x2a54180
    GameCore::Pathfinder::WorkingNode * GetPartialMoveNode(int iCol, int iRow);
    // XP2 declaration 0x2a541a0
    const GameCore::Map::Plot::Instance * GetPathEndTurnPlot() const;
    // XP2 declaration 0x2a54220
    bool GeneratePath(const GameCore::Formation::Instance * pkFormation, int iXstart, int iYstart, int iXdest, int iYdest, int iInfo, bool bReuse);
    // XP2 declaration 0x294a150
    bool GeneratePathTo(const GameCore::Formation::Instance * pkFormation, int iXdest, int iYdest, int iInfo, bool bReuse);
};

} // namespace GameCore::Pathfinder

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
namespace GameCore::Pathfinder {
inline bool TwoLayer::GeneratePathTo(const GameCore::Formation::Instance* pkFormation,
                              int iXdest, int iYdest, int iInfo, bool bReuse) {
    const int iXstart = pkFormation->GetLocation().x;
    const int iYstart = pkFormation->GetLocation().y;
    return GeneratePath(pkFormation, iXstart, iYstart, iXdest, iYdest, iInfo, bReuse);
}
}
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
