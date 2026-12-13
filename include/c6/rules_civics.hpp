#pragma once

#if 0 // XP2 scaffold
// GameCore::Rules::Civics::Instance
namespace GameCore::Rules::Civics {
class Instance : public GameCore::Rules::Civics::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bd8660
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2bd85c0
    Instance();
    // XP2 declaration 0x2bd8590
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bd85b0
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bd8680
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2bd8610  stock other-body
    virtual void Initialize();  // virtual slot 5
    // XP2 declaration 0x2bd8620
    virtual void InitializePostLoad();  // virtual slot 6
    // XP2 declaration 0x2bd8630
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bd85f0
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bd8600
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
protected:
    uint m_uiLastReadVersion;  // offset 0x8
};
}
#endif // XP2 scaffold
