#pragma once

#if 0 // XP2 scaffold
// GameCore::Rules::Governments::Instance
namespace GameCore::Rules::Governments {
class Instance : public GameCore::Rules::Governments::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bea800
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2bea760
    Instance();
    // XP2 declaration 0x2bea730
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bea750
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bea820
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2bea7b0  stock other-body
    virtual void Initialize();  // virtual slot 5
    // XP2 declaration 0x2bea7c0
    virtual void InitializePostLoad();  // virtual slot 6
    // XP2 declaration 0x2bea7d0
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bea790
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bea7a0
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
protected:
    uint m_uiLastReadVersion;  // offset 0x8
};
}
#endif // XP2 scaffold
