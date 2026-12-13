#pragma once

#if 0 // XP2 scaffold
// GameEffects::RequirementLibrary
namespace GameEffects {
class RequirementLibrary {
public:
    // XP2 declaration 0x2336130  stock constructor
    RequirementLibrary();
    // No separate body
    RequirementLibrary(const GameEffects::RequirementLibrary &);
    // No separate body
    RequirementLibrary(GameEffects::RequirementLibrary &&);
    // No separate body
    GameEffects::RequirementLibrary & operator=(const GameEffects::RequirementLibrary &);
    // No separate body
    GameEffects::RequirementLibrary & operator=(GameEffects::RequirementLibrary &&);
    // XP2 declaration 0x241dd80
    // XP2 declaration 0x2438de0
    virtual ~RequirementLibrary();  // virtual slot 0
    // XP2 declaration 0x23362c0
    void Initialize();
    // XP2 declaration 0x23362d0  stock effect-adapter
    GameEffects::IRequirementFactory * GetRequirementFactoryByType(GameEffects::RequirementTypeId typeId) const;
    // XP2 declaration 0x2336380  stock effect-adapter
    GameEffects::IRequirementSetFactory * GetRequirementSetFactoryByType(GameEffects::RequirementSetTypeId typeId) const;
private:
    std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > m_RequirementFactoryIndex;  // offset 0x8
    std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > m_RequirementSetFactoryIndex;  // offset 0x20
    std::__1::vector<std::__1::tuple<unsigned int, std::__1::unique_ptr<GameEffects::IRequirementFactory, std::__1::default_delete<GameEffects::IRequirementFactory> > >, std::__1::allocator<std::__1::tuple<unsigned int, std::__1::unique_ptr<GameEffects::IRequirementFactory, std::__1::default_delete<GameEffects::IRequirementFactory> > > > > m_RequirementFactories;  // offset 0x38
    std::__1::vector<std::__1::tuple<unsigned int, std::__1::unique_ptr<GameEffects::IRequirementSetFactory, std::__1::default_delete<GameEffects::IRequirementSetFactory> > >, std::__1::allocator<std::__1::tuple<unsigned int, std::__1::unique_ptr<GameEffects::IRequirementSetFactory, std::__1::default_delete<GameEffects::IRequirementSetFactory> > > > > m_RequirementSetFactories;  // offset 0x50
};
}
#endif // XP2 scaffold
