#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Techs; }
namespace GameCore::Player { class Techs; }
namespace GameCore::PlayerTechs::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IPlayerTechs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class PlayerTechs : public GameCore::Interfaces::IPlayerTechs1 {
protected:
    GameCore::Player::Techs * m_pkPlayerTechs;
    const GameCore::Cache::Player::Techs * m_pkCachePlayerTechs;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c905f0
    PlayerTechs(GameCore::Player::Techs * pkTechs);
    // XP2 declaration 0x2c90630
    PlayerTechs(const GameCore::Cache::Player::Techs * pkTechs);
    // XP2 declaration 0x2c90670
    ~PlayerTechs();
    // XP2 declaration 0x2c90680
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c906f0
    virtual int GetTurnsLeft(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2c90710
    virtual int CanResearch(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2c90740
    virtual int GetResearchCost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2c90760
    virtual uint GetResearchQueueSize() const;
    // XP2 declaration 0x2c90790
    virtual void GetResearchQueue(GameCore::TechTypes * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x2c90850
    virtual bool HasTech(GameCore::TechTypes eType) const;
    // XP2 declaration 0x2c90820
    virtual uint GetBoostListSize() const;
    // XP2 declaration 0x2c90870
    virtual void GetBoostList(bool * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x2c90900
    virtual void GetCanTriggerBoostList(bool * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x2c909c0
    virtual uint GetResearchedListSize() const;
    // XP2 declaration 0x2c909f0
    virtual void GetResearchedList(bool * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x2c90a80
    virtual uint GetResearchProgressListSize() const;
    // XP2 declaration 0x2c90ab0
    virtual void GetResearchProgressList(GameCore::FixedPoint * pkBuffer, uint uiBufferSize) const;
    // XP2 declaration 0x2c90b40
    virtual void FillCache(GameCore::PlayerTechs::Reflection::Variants1 * pkBuffer) const;
protected:
    // XP2 declaration 0x2c906e0
    virtual void Destroy();
    // XP2 declaration 0x2c90b90
    unsigned int IncrementReference();
    // XP2 declaration 0x2c90ba0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c905d0
    static void operator delete(void * p);
    // XP2 declaration 0x2c905e0
    static void * operator new(size_t bytes);
};

inline unsigned int PlayerTechs::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int PlayerTechs::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline PlayerTechs::~PlayerTechs() = default;
}
