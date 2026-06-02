#pragma once

namespace Scheduler {

template <typename T>
class ComPtr {
public:
    ComPtr() : m_ptr(nullptr) {}
    
    ComPtr(T* ptr) : m_ptr(ptr) {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }
    
    ComPtr(const ComPtr& other) : m_ptr(other.m_ptr) {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }
    
    ComPtr(ComPtr&& other) noexcept : m_ptr(other.m_ptr) {
        other.m_ptr = nullptr;
    }
    
    ~ComPtr() {
        Reset();
    }
    
    ComPtr& operator=(T* ptr) {
        if (m_ptr != ptr) {
            Reset();
            m_ptr = ptr;
            if (m_ptr) {
                m_ptr->AddRef();
            }
        }
        return *this;
    }
    
    ComPtr& operator=(const ComPtr& other) {
        if (m_ptr != other.m_ptr) {
            Reset();
            m_ptr = other.m_ptr;
            if (m_ptr) {
                m_ptr->AddRef();
            }
        }
        return *this;
    }
    
    ComPtr& operator=(ComPtr&& other) noexcept {
        if (this != &other) {
            Reset();
            m_ptr = other.m_ptr;
            other.m_ptr = nullptr;
        }
        return *this;
    }
    
    T* Get() const {
        return m_ptr;
    }
    
    T* operator->() const {
        return m_ptr;
    }
    
    T& operator*() const {
        return *m_ptr;
    }
    
    T** GetAddressOf() {
        return &m_ptr;
    }
    
    T** ReleaseAndGetAddressOf() {
        Reset();
        return &m_ptr;
    }
    
    void Reset() {
        if (m_ptr) {
            m_ptr->Release();
            m_ptr = nullptr;
        }
    }
    
    T* Detach() {
        T* temp = m_ptr;
        m_ptr = nullptr;
        return temp;
    }
    
    void Attach(T* ptr) {
        Reset();
        m_ptr = ptr;
    }
    
    explicit operator bool() const {
        return m_ptr != nullptr;
    }
    
private:
    T* m_ptr;
};

} // namespace Scheduler
