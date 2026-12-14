#pragma once

namespace GameCore {

template<class T>
class ParentPtr {
public:
    // Linux XP2 template ParentPtr.ParentPtr
    ParentPtr() : m_ptr(nullptr) {}

    // Linux XP2 template ParentPtr.ParentPtrValue
    ParentPtr(T* ptr) : m_ptr(ptr) {}

    // Linux XP2 template ParentPtr.ParentPtrCopy
    ParentPtr(const ParentPtr& rhs) : m_ptr(rhs.m_ptr) {}

    // Linux XP2 template ParentPtr.~ParentPtr
    ~ParentPtr() {}

    // Linux XP2 template ParentPtr.operator=Copy
    ParentPtr& operator=(const ParentPtr& rhs) {
        if (this != &rhs) m_ptr = rhs.m_ptr;
        return *this;
    }

    // Linux XP2 template ParentPtr.get
    const T* get() const { return m_ptr; }

    // Linux XP2 template ParentPtr.edit
    T* edit() { return m_ptr; }

    // Linux XP2 template ParentPtr.operator->Const
    const T* operator->() const { return m_ptr; }

    // Linux XP2 template ParentPtr.operator->
    T* operator->() { return m_ptr; }

    // Linux XP2 template ParentPtr.operator*Const
    const T& operator*() const { return *m_ptr; }

    // Linux XP2 template ParentPtr.operator*
    T& operator*() { return *m_ptr; }

    // Linux XP2 template ParentPtr.IsNULL
    bool IsNULL() const { return m_ptr == nullptr; }

    // Linux XP2 template ParentPtr.operator==
    bool operator==(const ParentPtr& rhs) const { return m_ptr == rhs.m_ptr; }

    // Linux XP2 template ParentPtr.operator!=
    bool operator!=(const ParentPtr& rhs) const { return m_ptr != rhs.m_ptr; }

private:
    T* m_ptr;
};

} // namespace GameCore
