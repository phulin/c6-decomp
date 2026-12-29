#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Religion; }
namespace GameCore::GameReligion::Reflection { struct ReligionEntry1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameReligion.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class GameReligion : public GameCore::Interfaces::IGameReligion1 {
protected:
    GameCore::Game::Religion * m_pkGameReligion;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c88ad0
    GameReligion(GameCore::Game::Religion * pkGameReligion);
    // XP2 declaration 0x2c88b00
    ~GameReligion();
    // XP2 declaration 0x2c88b10
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c88b80
    virtual uint GetReligionsSize();
    // XP2 declaration 0x2c88b90
    virtual void GetReligions(GameCore::GameReligion::Reflection::ReligionEntry1 * pkBuffer, uint uiBufferSize);
    // XP2 declaration 0x2c88ba0
    virtual bool HasBeenFounded(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2c88bb0
    virtual bool HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c88bc0
    virtual bool IsInSomePantheon(GameCore::BeliefTypes eBelief) const;
    // XP2 declaration 0x2c88bd0
    virtual bool IsInSomeReligion(GameCore::BeliefTypes eBelief) const;
    // XP2 declaration 0x2c88be0
    virtual bool IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2c88bf0
    virtual bool IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
protected:
    // XP2 declaration 0x2c88b70
    virtual void Destroy();
    // XP2 declaration 0x2c88c40
    unsigned int IncrementReference();
    // XP2 declaration 0x2c88c50
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c88ab0
    static void operator delete(void * p);
    // XP2 declaration 0x2c88ac0
    static void * operator new(size_t bytes);
};

inline unsigned int GameReligion::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int GameReligion::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameReligion::~GameReligion() = default;
}
