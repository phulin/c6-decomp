#pragma once

#if 0 // XP2 scaffold
// GameCore::Rules::Religions::Instance
namespace GameCore::Rules::Religions {
class Instance : public GameCore::Rules::Religions::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bf2290
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2bf21f0
    Instance();
    // XP2 declaration 0x2bf21c0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bf21e0
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bf22b0
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2bf2240  stock other-body
    virtual void Initialize();  // virtual slot 5
    // XP2 declaration 0x2bf2250
    virtual void InitializePostLoad();  // virtual slot 6
    // XP2 declaration 0x2bf2260
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bf2220
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bf2230
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
protected:
    uint m_uiLastReadVersion;  // offset 0x8
};
}
#endif // XP2 scaffold
