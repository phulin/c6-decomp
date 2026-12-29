#pragma once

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
