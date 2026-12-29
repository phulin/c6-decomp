#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class FeatureLayout; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IFeatureLayout.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint16.hpp"

namespace GameCore::Exports {

class FeatureLayout : public GameCore::Interfaces::IFeatureLayout1 {
    GameCore::Map::FeatureLayout * m_pkFeatureLayout;
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c85b30
    FeatureLayout(GameCore::Map::FeatureLayout * pkFeatureLayout);
    // XP2 declaration 0x2c85b60
    ~FeatureLayout();
    // XP2 declaration 0x2c85b70
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c85be0
    virtual const uint16 * GetPlots() const;
    // XP2 declaration 0x2c85c00
    virtual uint GetPlotCount() const;
    // XP2 declaration 0x2c85c20
    virtual uint GetLowestPlotIndex() const;
private:
    // XP2 declaration 0x2c85bd0
    virtual void Destroy();
protected:
    // XP2 declaration 0x2c85c80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c85c90
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c85b10
    static void operator delete(void * p);
    // XP2 declaration 0x2c85b20
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
namespace GameCore::Exports {
inline unsigned int FeatureLayout::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int FeatureLayout::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline FeatureLayout::~FeatureLayout() = default;
}
