#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::FeatureLayout
namespace GameCore::Exports {
class FeatureLayout : public GameCore::Interfaces::IFeatureLayout1 {
public:
    // XP2 declaration 0x2c85b30
    FeatureLayout(GameCore::Map::FeatureLayout * pkFeatureLayout);
    // XP2 declaration 0x2c85b60
    ~FeatureLayout();
    // XP2 declaration 0x2c85b70
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c85be0
    virtual const uint16 * GetPlots() const;  // virtual slot 2
    // XP2 declaration 0x2c85c00
    virtual uint GetPlotCount() const;  // virtual slot 3
    // XP2 declaration 0x2c85c20
    virtual uint GetLowestPlotIndex() const;  // virtual slot 4
private:
    GameCore::Map::FeatureLayout * m_pkFeatureLayout;  // offset 0x8
    // XP2 declaration 0x2c85bd0
    virtual void Destroy();  // virtual slot 1
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c85c80
    unsigned int IncrementReference();
    // XP2 declaration 0x2c85c90
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c85b10
    static void operator delete(void * p);
    // XP2 declaration 0x2c85b20
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
