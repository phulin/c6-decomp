#pragma once

#include <memory>
#include <string>
#include <tuple>
#include <vector>

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Tag {

class Repository {
    using TypeHash = unsigned int;
    using TagLookupId = unsigned int;
    using ContainerIndex = unsigned int;
    using IndexVector = std::vector<std::tuple<unsigned int, unsigned int>, std::allocator<std::tuple<unsigned int, unsigned int> > >;
    std::vector<std::tuple<std::basic_string<char>, unsigned int, std::basic_string<char> >, std::allocator<std::tuple<std::basic_string<char>, unsigned int, std::basic_string<char> > > > m_Types;
    std::vector<std::tuple<unsigned int, unsigned int>, std::allocator<std::tuple<unsigned int, unsigned int> > > m_TypesByHash;
    std::vector<std::basic_string<char>, std::allocator<std::basic_string<char> > > m_Vocabulary;
    std::vector<std::tuple<std::basic_string<char>, unsigned int>, std::allocator<std::tuple<std::basic_string<char>, unsigned int> > > m_Tags;
    GameCore::Tag::Repository::IndexVector m_TypeTags;
    GameCore::Tag::Repository::IndexVector m_TaggedTypes;
public:
    // XP2 declaration 0x2d52630
    Repository(::Database::IDatabaseConnection1 * pDatabase);
    Repository(const GameCore::Tag::Repository &);
    GameCore::Tag::Repository & operator=(const GameCore::Tag::Repository &);
    // XP2 declaration 0x290dfa0
    ~Repository();
    // XP2 declaration 0x2d52e00
    std::vector<unsigned int, std::allocator<unsigned int> > GetTaggedTypes(GameCore::Tag::Repository::TagLookupId tagId) const;
    // XP2 declaration 0x2d52f10
    std::vector<unsigned int, std::allocator<unsigned int> > GetTaggedTypes(const char * szTagName) const;
    // XP2 declaration 0x2d52f80
    std::vector<unsigned int, std::allocator<unsigned int> > GetTaggedTypesByKind(GameCore::Tag::Repository::TagLookupId tagId, const char * szKindName) const;
    // XP2 declaration 0x2d530b0
    std::vector<unsigned int, std::allocator<unsigned int> > GetTaggedTypesByKind(const char * szTagName, const char * szKindName) const;
    // XP2 declaration 0x2d53110
    std::vector<unsigned int, std::allocator<unsigned int> > GetTypeTags(GameCore::Tag::Repository::TypeHash typeHash) const;
    // XP2 declaration 0x2d53280
    std::vector<unsigned int, std::allocator<unsigned int> > GetTypeTags(const char * szTypeName) const;
    // XP2 declaration 0x2d52f70
    bool GetTagLookupId(const char * szTagName, GameCore::Tag::Repository::TagLookupId & tagId) const;
    // XP2 declaration 0x2d53350
    const char * GetTagName(GameCore::Tag::Repository::TagLookupId tagId) const;
    // XP2 declaration 0x2d53390
    bool HasTag(GameCore::Tag::Repository::TypeHash typeHash, GameCore::Tag::Repository::TagLookupId tagId) const;
    // XP2 declaration 0x2d533e0
    bool HasTag(GameCore::Tag::Repository::TypeHash typeHash, const char * szTagName) const;
    // XP2 declaration 0x2d53420
    bool HasTag(GameCore::Tag::Repository::TypeHash typeHash, const std::string & tagName) const;
    // XP2 declaration 0x2d53470
    bool HasTag(const char * szTypeName, GameCore::Tag::Repository::TagLookupId tagId) const;
    // XP2 declaration 0x2d534c0
    bool HasTag(const char * szTypeName, const char * szTagName) const;
    // XP2 declaration 0x2d53510
    bool HasTag(const char * szTypeName, const std::string & tagName) const;
    // XP2 declaration 0x2d53560
    std::vector<unsigned int, std::allocator<unsigned int> > GetVocabularyTags(const char * szVocabularyName) const;
    // XP2 declaration 0x2d53670
    const char * GetTagVocabulary(GameCore::Tag::Repository::TagLookupId tagId) const;
    // XP2 declaration 0x2d536f0
    const char * GetTagVocabulary(const char * szTagName) const;
private:
    // XP2 declaration 0x2d52da0
    bool GetTagIndex(const char * szTagName, GameCore::Tag::Repository::ContainerIndex & index) const;
    // XP2 declaration 0x2d52d40
    bool GetTypeIndex(const char * szType, GameCore::Tag::Repository::ContainerIndex & index) const;
    // XP2 declaration 0x2d531d0
    bool GetTypeIndex(GameCore::Tag::Repository::TypeHash typeHash, GameCore::Tag::Repository::ContainerIndex & index) const;
    // XP2 declaration 0x2d53230
    std::tuple<std::vector<std::tuple<unsigned int, unsigned int> >::const_iterator, std::vector<std::tuple<unsigned int, unsigned int> >::const_iterator > GetTypeTagRange(GameCore::Tag::Repository::ContainerIndex type_index) const;
    // XP2 declaration 0x2d52ec0
    std::tuple<std::vector<std::tuple<unsigned int, unsigned int> >::const_iterator, std::vector<std::tuple<unsigned int, unsigned int> >::const_iterator > GetTagTypeRange(GameCore::Tag::Repository::ContainerIndex tag_index) const;
};

inline Repository::~Repository() = default;
}
