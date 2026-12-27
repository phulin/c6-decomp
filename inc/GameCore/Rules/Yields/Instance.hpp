#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Rules/IInstance.hpp"
#include "GameCore/Rules/Yields/Shared/Instance.hpp"
#include "GameCore/YieldTypes.hpp"
#include "uint.hpp"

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

} // namespace GameCore::Rules::Yields
