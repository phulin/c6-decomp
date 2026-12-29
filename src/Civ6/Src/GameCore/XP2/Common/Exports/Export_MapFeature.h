#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class IFeatureLayout1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IMapFeature.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class MapFeature : public GameCore::Interfaces::IMapFeature1 {
    GameCore::Map::Feature::Instance m_kFeature;
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8ad60
    MapFeature(GameCore::Map::Feature::Instance kFeature);
    // XP2 declaration 0x2c8ad90
    ~MapFeature();
    // XP2 declaration 0x2c8ada0
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8ae10
    virtual GameCore::FeatureTypes GetType() const;
    // XP2 declaration 0x2c8ae40
    virtual GameCore::DirectionTypes GetDirection() const;
    // XP2 declaration 0x2c8ae70
    virtual const GameCore::Interfaces::IFeatureLayout1 * GetFeatureLayout() const;
    // XP2 declaration 0x2c8aee0
    virtual const GameCore::Interfaces::IMapFeature1::PropertyMap & GetProperties() const;
private:
    // XP2 declaration 0x2c8ae00
    virtual void Destroy();
protected:
    // XP2 declaration 0x2c8af50
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8af60
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8ad40
    static void operator delete(void * p);
    // XP2 declaration 0x2c8ad50
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline unsigned int MapFeature::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8af50
inline unsigned int MapFeature::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
