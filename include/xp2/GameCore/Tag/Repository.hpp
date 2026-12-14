#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Tag {

class Repository {
public:
    // XP2 declaration 0x290dfa0
    ~Repository();
    // XP2 declaration 0x2d52e00
    // DWARF: std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetTaggedTypes(GameCore::Tag::Repository::TagLookupId tagId) const;
    xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> GetTaggedTypes(xp2::Type<"GameCore::Tag::Repository::TagLookupId"> tagId) const;
private:
    // XP2 declaration 0x2d52ec0
    // DWARF: std::__1::tuple<std::__1::__wrap_iter<const std::__1::tuple<unsigned int, unsigned int> *>, std::__1::__wrap_iter<const std::__1::tuple<unsigned int, unsigned int> *> > GetTagTypeRange(GameCore::Tag::Repository::ContainerIndex tag_index) const;
    xp2::Type<"std::__1::tuple<std::__1::__wrap_iter<const std::__1::tuple<unsigned int, unsigned int> *>, std::__1::__wrap_iter<const std::__1::tuple<unsigned int, unsigned int> *> >"> GetTagTypeRange(xp2::Type<"GameCore::Tag::Repository::ContainerIndex"> tag_index) const;
public:
    // XP2 declaration 0x2d52f10
    // DWARF: std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetTaggedTypes(const char * szTagName) const;
    xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> GetTaggedTypes(const char * szTagName) const;
    // XP2 declaration 0x2d52f80
    // DWARF: std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetTaggedTypesByKind(GameCore::Tag::Repository::TagLookupId tagId, const char * szKindName) const;
    xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> GetTaggedTypesByKind(xp2::Type<"GameCore::Tag::Repository::TagLookupId"> tagId, const char * szKindName) const;
    // XP2 declaration 0x2d530b0
    // DWARF: std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetTaggedTypesByKind(const char * szTagName, const char * szKindName) const;
    xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> GetTaggedTypesByKind(const char * szTagName, const char * szKindName) const;
    // XP2 declaration 0x2d53110
    // DWARF: std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetTypeTags(GameCore::Tag::Repository::TypeHash typeHash) const;
    xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> GetTypeTags(xp2::Type<"GameCore::Tag::Repository::TypeHash"> typeHash) const;
    // XP2 declaration 0x2d53280
    // DWARF: std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetTypeTags(const char * szTypeName) const;
    xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> GetTypeTags(const char * szTypeName) const;
    // XP2 declaration 0x2d53350
    // DWARF: const char * GetTagName(GameCore::Tag::Repository::TagLookupId tagId) const;
    const char * GetTagName(xp2::Type<"GameCore::Tag::Repository::TagLookupId"> tagId) const;
    // XP2 declaration 0x2d53560
    // DWARF: std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > GetVocabularyTags(const char * szVocabularyName) const;
    xp2::Type<"std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >"> GetVocabularyTags(const char * szVocabularyName) const;
    // XP2 declaration 0x2d53670
    // DWARF: const char * GetTagVocabulary(GameCore::Tag::Repository::TagLookupId tagId) const;
    const char * GetTagVocabulary(xp2::Type<"GameCore::Tag::Repository::TagLookupId"> tagId) const;
    // XP2 declaration 0x2d536f0
    const char * GetTagVocabulary(const char * szTagName) const;
private:
    xp2::Type<"std::__1::vector<std::__1::tuple<std::__1::basic_string<char>, unsigned int, std::__1::basic_string<char> >, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char>, unsigned int, std::__1::basic_string<char> > > >"> m_Types;  // 0x0
    xp2::Type<"std::__1::vector<std::__1::tuple<unsigned int, unsigned int>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int> > >"> m_TypesByHash;  // 0x18
    xp2::Type<"std::__1::vector<std::__1::basic_string<char>, std::__1::allocator<std::__1::basic_string<char> > >"> m_Vocabulary;  // 0x30
    xp2::Type<"std::__1::vector<std::__1::tuple<std::__1::basic_string<char>, unsigned int>, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char>, unsigned int> > >"> m_Tags;  // 0x48
    xp2::Type<"GameCore::Tag::Repository::IndexVector"> m_TypeTags;  // 0x60
    xp2::Type<"GameCore::Tag::Repository::IndexVector"> m_TaggedTypes;  // 0x78
};

} // namespace xp2::GameCore::Tag
