#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Rules/Appeal/Shared/Instance.hpp"
#include "GameCore/Rules/IInstance.hpp"
#include "uint.hpp"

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

} // namespace GameCore::Rules::Appeal
