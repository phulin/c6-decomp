#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Common/Platform_MemoryBuffer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace rapidxml {
template<class Ch> class xml_document;
}

namespace XML {

class Element;

// CivTech/Libs/XML/XML.h. XP2 DIE 0xb342edd is a forward declaration.
// The Linux Civ6 executable supplies the implementation. Private names and
// scalar types are inferred from its code, as detailed in docs/xml.md.
class Document {
    struct ParseResult {
        bool m_bError;            // 0x00
        String::Basic m_szError;  // 0x08
        int m_nLine;              // 0x10
        int m_nColumn;            // 0x14

        void Clear();
        ~ParseResult();
    };
    C6_ASSERT(sizeof(ParseResult) == 0x18);

    Platform::MemoryBuffer m_kBuffer;           // 0x08
    rapidxml::xml_document<char>* m_pDocument;  // 0x28
    char* m_pText;                              // 0x30
    ParseResult m_kParseResult;                 // 0x38

#ifdef _MSC_VER
    static void* RapidXmlAllocate(size_t, void*);
    static void RapidXmlDeallocate(void*, void*);
#endif

public:
    Document();
    Document(Platform::Allocator&);
    Document(const Document&);
    virtual ~Document();

#ifdef _MSC_VER
    bool GetRootElement(Element&) const;
#endif
    bool Parse(char*);
    bool Parse(char*, int);
};

C6_ASSERT(sizeof(Document) == 0x50);

} // namespace XML

#include <cstddef>

namespace rapidxml {
template<class Ch> class xml_attribute;
template<class Ch> class xml_node;
}

namespace XML {

class NVPair {
protected:
    virtual bool InternalGetName(const char*&, size_t&) const = 0;
    virtual bool InternalGetValue(const char*&, size_t&) const = 0;
    virtual bool InternalSetName(const char*, size_t) = 0;
    virtual bool InternalSetValue(const char*, size_t) = 0;

public:
    bool GetName(const char*&, size_t&) const;
    bool GetNameUtf8(const char*&, size_t&) const;
    bool GetNameA(const char*&, size_t&) const;
    bool GetValA(const char*&, size_t&) const;
    bool GetVal(int&) const;
    bool GetVal(bool&) const;
};

class Attribute : public NVPair {
    friend class Element;
    rapidxml::xml_attribute<char>* m_pAttribute;
protected:
    bool InternalGetName(const char*&, size_t&) const override;
    bool InternalGetValue(const char*&, size_t&) const override;
    bool InternalSetName(const char*, size_t) override;
    bool InternalSetValue(const char*, size_t) override;

public:
    Attribute();
    virtual ~Attribute();
    bool GetNextAttribute(Attribute&) const;
};

class Element : public NVPair {
    friend class Document;
    rapidxml::xml_node<char>* m_pNode;
protected:
    bool InternalGetName(const char*&, size_t&) const override;
    bool InternalGetValue(const char*&, size_t&) const override;
    bool InternalSetName(const char*, size_t) override;
    bool InternalSetValue(const char*, size_t) override;

public:
    Element();
    virtual ~Element();
    size_t GetAttributeCount() const;
    size_t GetChildCount(int) const;
    bool GetFirstAttribute(Attribute&) const;
    bool GetFirstAttribute(Attribute&, const char*, size_t) const;
    bool GetFirstChild(Element&) const;
    bool GetFirstChild(Element&, const char*, size_t) const;
    bool GetNextSibling(Element&) const;
    bool GetNextSibling(Element&, const char*, size_t) const;
};

class Traverser : public Element {
public:
    Traverser();
};

} // namespace XML
