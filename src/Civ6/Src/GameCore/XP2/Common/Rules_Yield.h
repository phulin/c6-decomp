#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Yields {

enum InstanceKind { YIELDS = -2090701889, };

} // namespace GameCore::Rules::Yields

namespace GameCore::Map::Plot { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Yield_Shared.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Yields {

class Instance : public GameCore::Rules::Yields::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bf5a30
    Instance();
    // XP2 declaration 0x2bf5a00
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bf5a20
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bf6bc0
    virtual uint GetID() const;
    // XP2 declaration 0x2bf5a80
    virtual void Initialize();
    // XP2 declaration 0x2bf5a90
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bf5aa0
    virtual void Uninitialize();
    // XP2 declaration 0x2bf5a60
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bf5a70
    virtual void Write(::Serialization::OStream & stream);
    // XP2 declaration 0x2bf5ad0
    int GetYield(const GameCore::Map::Plot::Instance * pkPlot, GameCore::YieldTypes eYield, GameCore::PlayerTypes eObservingPlayer, bool natureOnly);
    // XP2 declaration 0x2bf6880
    int GetAdjacencyYield(const GameCore::Map::Plot::Instance * pkPlot, GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield);
};

inline uint Instance::GetID() const { return 0x83626bbf; }
}

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Yields { class Instance; }

namespace GameCore::Rules::Yields {

// XP2 declaration 0x2bf5970
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bf59f0
GameCore::Rules::Yields::Instance & Get();

} // namespace GameCore::Rules::Yields
