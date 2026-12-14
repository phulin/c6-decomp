#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class ModifierSystem {
public:
    // XP2 declaration 0x232f040
    ~ModifierSystem();
    // XP2 declaration 0x232ffd0
    // DWARF: static FAutoArchive * CreateDynamicModifier(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static xp2::Type<"FAutoArchive"> * CreateDynamicModifier(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x23306a0
    // DWARF: static bool DestroyDynamicModifier(FAutoArchiveHeader & destroyArchive);
    static bool DestroyDynamicModifier(xp2::Type<"FAutoArchiveHeader"> & destroyArchive);
    // XP2 declaration 0x23307d0
    // DWARF: static void DynamicModifierDesynced(FAutoVariableBase * desyncedVariable);
    static void DynamicModifierDesynced(xp2::Type<"FAutoVariableBase"> * desyncedVariable);
private:
    xp2::Type<"GameEffects::Instance &"> m_GameEffects;  // 0x0
    xp2::Type<"GameEffects::ModifierLibrary"> m_ModifierLibrary;  // 0x8
    GameEffects::CollectionTypeId m_CollectionOwnerTypeId;  // 0x60
    xp2::Type<"std::__1::map<int, std::__1::shared_ptr<GameEffects::IModifier>, std::__1::less<int>, std::__1::allocator<std::__1::pair<const int, std::__1::shared_ptr<GameEffects::IModifier> > > >"> m_Modifiers;  // 0x68
    xp2::Type<"std::MSVC2012::unordered_map<std::__1::basic_string<char>, std::__1::shared_ptr<GameEffects::IModifierDefinition>, std::MSVC2012::hash<std::__1::basic_string<char> >, std::__1::equal_to<std::__1::basic_string<char> >, std::__1::allocator<std::__1::pair<const std::__1::basic_string<char>, std::__1::shared_ptr<GameEffects::IModifierDefinition> > > >"> m_ModifierDefinitions;  // 0x80
    int m_nextModifierId;  // 0xc8
};

} // namespace xp2::GameEffects
