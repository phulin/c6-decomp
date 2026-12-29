#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class ComponentID; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapImprovement.h"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class MapImprovement : public GameCore::Interfaces::IMapImprovement1 {
    GameCore::Map::Improvement::Instance m_kImprovement;
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8b550
    MapImprovement(GameCore::Map::Improvement::Instance kImprovement);
    // XP2 declaration 0x2c8b580
    ~MapImprovement();
    // XP2 declaration 0x2c8b590
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8b600
    virtual GameCore::ImprovementTypes GetType() const;
    // XP2 declaration 0x2c8b630
    virtual GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2c8b660
    virtual GameCore::Player::ComponentID GetID() const;
    // XP2 declaration 0x2c8b6a0
    virtual bool HasDirection(GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2c8b6e0
    virtual uint GetDirections() const;
    // XP2 declaration 0x2c8b710
    virtual bool IsPillaged() const;
    // XP2 declaration 0x2c8b740
    virtual const GameCore::Interfaces::IMapImprovement1::PropertyMap & GetProperties() const;
private:
    // XP2 declaration 0x2c8b5f0
    virtual void Destroy();
protected:
    // XP2 declaration 0x2c8b7b0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8b7c0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8b530
    static void operator delete(void * p);
    // XP2 declaration 0x2c8b540
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int MapImprovement::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8b7b0
inline unsigned int MapImprovement::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
