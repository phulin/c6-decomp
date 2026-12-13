#pragma once

#if 0 // XP2 scaffold
// GameCore::Rules::Techs::Instance
namespace GameCore::Rules::Techs {
class Instance : public GameCore::Rules::Techs::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bf2420
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2bf2380
    Instance();
    // XP2 declaration 0x2bf2350
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bf2370
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bf2440
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2bf23d0  stock other-body
    virtual void Initialize();  // virtual slot 5
    // XP2 declaration 0x2bf23e0
    virtual void InitializePostLoad();  // virtual slot 6
    // XP2 declaration 0x2bf23f0
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bf23b0
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bf23c0
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
protected:
    uint m_uiLastReadVersion;  // offset 0x8
};
}
#endif // XP2 scaffold
