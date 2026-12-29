#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Appeal {

enum InstanceKind { APPEAL = -1719764184, };

} // namespace GameCore::Rules::Appeal

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Base/Rules_Appeal_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Appeal {

class Instance : public GameCore::Rules::Appeal::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bd3520
    Instance();
    // XP2 declaration 0x2bd34f0
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bd3510
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bd3de0
    virtual uint GetID() const;
    // XP2 declaration 0x2bd3570
    virtual void Initialize();
    // XP2 declaration 0x2bd3580
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bd3590
    virtual void Uninitialize();
    // XP2 declaration 0x2bd3550
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bd3560
    virtual void Write(::Serialization::OStream & stream);
    // XP2 declaration 0x2bd35c0
    int GetAppeal(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2bd3900
    void Update(GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2bd3870
    void Update(GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2bd37f0
    void UpdateOnly(GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2bd3930
    void UpdateAndTestAdjacent(GameCore::Map::Plot::Instance * pkPlot, std::function<bool (const GameCore::Map::Plot::Instance *)> FUNC);
};

inline uint Instance::GetID() const { return 0x997e7b28; }
}

namespace GameCore::Rules::Appeal { class Instance; }
namespace GameCore::Rules { class IInstance; }

namespace GameCore::Rules::Appeal {

// XP2 declaration 0x2bd3460
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bd34e0
GameCore::Rules::Appeal::Instance & Get();

} // namespace GameCore::Rules::Appeal
