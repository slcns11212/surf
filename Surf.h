#pragma once
//零依赖练手
using size_t = decltype(sizeof(0));
namespace detail {
    template <class T>
    void swap(T& a, T& b) noexcept {
        T tmp = static_cast<T&&>(a);  
        a = static_cast<T&&>(b);
        b = static_cast<T&&>(tmp);
    }
    template <class T>
    T&& move(T& x) noexcept { return static_cast<T&&>(x); }
}
//数组
template <class T>
class Arr {
    T* p_;   
    size_t n_;  

public:
    explicit Arr(size_t n = 0)
        : p_(n ? new T[n] : nullptr), n_(n) {
    }
    ~Arr() { delete[] p_; }

    Arr(const Arr& o)
        : p_(o.n_ ? new T[o.n_] : nullptr), n_(o.n_) {
        for (size_t i = 0; i < n_; ++i) p_[i] = o.p_[i];
    }
    Arr& operator=(const Arr& o) {
        if (this == &o) return *this;
        T* np = o.n_ ? new T[o.n_] : nullptr;
        for (size_t i = 0; i < o.n_; ++i) np[i] = o.p_[i];
        delete[] p_;
        p_ = np;
        n_ = o.n_;
        return *this;
    }
    Arr(Arr&& o) noexcept : p_(o.p_), n_(o.n_) { o.p_ = nullptr; o.n_ = 0; }
    Arr& operator=(Arr&& o) noexcept {
        if (this != &o) {
            delete[] p_;
            p_ = o.p_; n_ = o.n_;
            o.p_ = nullptr; o.n_ = 0;
        }
        return *this;
    }
    T& operator[](size_t i) { return p_[i]; }
    const T& operator[](size_t i) const { return p_[i]; }

    size_t   size()  const { return n_; }
    T* data() { return p_; }
    const T* data()  const { return p_; }
};

//p = prev 而!=parent
//栈
template <class T>
class Stack
{
public:
    Stack();
    Stack(const Stack& other);
    Stack& operator=(Stack<T> other);
    ~Stack();

    void push(const T& val);
    T pop();
    void swap(Stack& other) noexcept;

private:
    struct node { T val; node* next; node* p; };
    node* nil_;
    void clear() noexcept;
};

template <class T>
Stack<T>::Stack() : nil_(new node)
{
    nil_->next = nil_;
    nil_->p = nil_;
}

template <class T>
Stack<T>::Stack(const Stack& other) : nil_(new node)
{
    nil_->next = nil_;
    nil_->p = nil_;
    try {
        for (node* cur = other.nil_->next; cur != other.nil_; cur = cur->next)
            push(cur->val);
    }
    catch (...) {
        clear();
        delete nil_;
        throw;
    }
}

template <class T>
Stack<T>& Stack<T>::operator=(Stack<T> other)
{
    swap(other);
    return *this;
}

template <class T>
void Stack<T>::swap(Stack& other) noexcept
{
    detail::swap(nil_, other.nil_);
}

template <class T>
void Stack<T>::clear() noexcept
{
    node* cur = nil_->next;
    while (cur != nil_) {
        node* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    nil_->next = nil_;
    nil_->p = nil_;
}

template <class T>
Stack<T>::~Stack()
{
    clear();
    delete nil_;
}

template <class T>
void Stack<T>::push(const T& val)
{
    node* tail = nil_->p;
    node* temp = new node{ val, nil_, tail };
    tail->next = temp;
    nil_->p = temp;
}

template <class T>
T Stack<T>::pop()
{
    if (nil_->next == nil_) return T{};
    node* old = nil_->p;
    T v = detail::move(old->val);
    old->p->next = nil_;
    nil_->p = old->p;
    delete old;
    return v;
}

//堆 FIFO
template<class>