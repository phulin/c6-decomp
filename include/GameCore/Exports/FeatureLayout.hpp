#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IFeatureLayout1.hpp"

namespace GameCore::Exports {

class FeatureLayout : public GameCore::Interfaces::IFeatureLayout1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    FeatureLayout(GameCore::Map::FeatureLayout * pkFeatureLayout);
    ~FeatureLayout();
    void * QueryInterface(::Types::GUID guidInterface) override;
private:
    void Destroy() override;
public:
    // XP2 declaration 0x2c85be0
    const uint16_t * GetPlots() const override;
    // XP2 declaration 0x2c85c00
    unsigned int GetPlotCount() const override;
    // XP2 declaration 0x2c85c20
    unsigned int GetLowestPlotIndex() const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Map::FeatureLayout * m_pkFeatureLayout;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace GameCore::Exports
