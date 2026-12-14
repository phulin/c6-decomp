#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IFeatureLayout1.hpp"

namespace xp2::GameCore::Exports {

class FeatureLayout : public GameCore::Interfaces::IFeatureLayout1 {
public:
    // XP2 declaration 0x2c85b10
    static void operator delete(void * p);
    // XP2 declaration 0x2c85b20
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c85b30
    FeatureLayout(GameCore::Map::FeatureLayout * pkFeatureLayout);
    // XP2 declaration 0x2c85b60
    ~FeatureLayout();
    // XP2 declaration 0x2c85b70
    virtual void * QueryInterface(Types::GUID guidInterface);
private:
    // XP2 declaration 0x2c85bd0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c85be0
    virtual const uint16_t * GetPlots() const;
    // XP2 declaration 0x2c85c00
    virtual unsigned int GetPlotCount() const;
    // XP2 declaration 0x2c85c20
    virtual unsigned int GetLowestPlotIndex() const;
protected:
    // XP2 declaration 0x2c85c80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c85c90
    unsigned int DecrementReference();
private:
    GameCore::Map::FeatureLayout * m_pkFeatureLayout;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace xp2::GameCore::Exports
