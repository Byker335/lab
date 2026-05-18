#ifndef SMART_PTR_H
#define SMART_PTR_H

template <typename T>
class SmartPtr {
private:
    T* ptr_;
    int* ref_count_;

public:
    explicit SmartPtr(T* ptr = nullptr)
        : ptr_(ptr), ref_count_(new int(1)) {}

    SmartPtr(const SmartPtr& other)
        : ptr_(other.ptr_), ref_count_(other.ref_count_) {
        if (ref_count_) (*ref_count_)++;
    }

    SmartPtr& operator=(const SmartPtr& other) {
        if (this != &other) {
            release();
            ptr_ = other.ptr_;
            ref_count_ = other.ref_count_;
            if (ref_count_) (*ref_count_)++;
        }
        return *this;
    }

    ~SmartPtr() {
        release();
    }

    T& operator*() const { return *ptr_; }
    T* operator->() const { return ptr_; }
    T* get() const { return ptr_; }
    bool isNull() const { return ptr_ == nullptr; }
    int refCount() const { return ref_count_ ? *ref_count_ : 0; }

private:
    void release() {
        if (ref_count_) {
            (*ref_count_)--;
            if (*ref_count_ == 0) {
                delete ptr_;
                delete ref_count_;
            }
            ptr_ = nullptr;
            ref_count_ = nullptr;
        }
    }
};

#endif // SMART_PTR_H