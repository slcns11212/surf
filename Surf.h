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

//队列FIFO(p语义不变)
template<class T>
class Queue
{
public:
    Queue();
    ~Queue();
    void push(const T& val);
    T pop();
private:
    struct node {
        T val;
        node* p;
        node* next;
    };
    node* nil_;
};
template<class T>
Queue<T>::Queue()
{
    nil_ = new node;
    nil_->next = nil_;
    nil_->p = nil_;
    nil_->val = T{};
}
template<class T>
Queue<T>::~Queue()
{
    node* cur = nil_->next;
    while (cur != nil_) {
        node* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    nil_->next = nil_;
    nil_->p = nil_;
    delete nil_;
}

template<class T>
void Queue<T>::push(const T& val) {
    node* temp = new node;
    node* old = nil_->p;
    temp->p = old;
    temp->next = nil_;
    temp->val = val;
    old->next = temp;
    nil_->p = temp;
}
template<class T>
T Queue<T>::pop() {
    node* old = nil_->next;
    if (old == nil_) return T{};
    T val = detail::move(old->val);
    old->p->next = old->next;
    old->next->p = old->p;     
    delete old;
    return val;
}

//链表(双向,p=pver)
template<class T>
class List
    //约定key<0为无意义或异常值,-1为失败返回标识
{
public:
    List();
    ~List();
    bool insert(const int &target_key,const T& val,const int&new_key);
    void tail_push(const int& key, const T& val);//这里信任插入可以避免重复key,省去一些不必要的检查
    T search(const int& key);//键返值
    int search_val(const T& val);//值返键
    bool remove(const int& key);
    void clear();//慎重
private:
    
    struct node
    {
        node* p;
        node* next;
        T val;
        int key;
    };
    node* nil_;
};
template<class T>
List<T>::List()
{
    nil_ = new node;
    nil_->next = nil_;
    nil_->p = nil_;
    nil_->val = T{};
}
template<class T>
List<T>::~List()
{
    clear();
    delete nil_;
}
template<class T>
bool List<T>::insert(const int& target_key, const T& val, const int& new_key)
{
    node* temp = nil_->next;
    while (temp != nil_)
    {
        if (temp->key == target_key) 
        {
            node* add = new node;
            add->val = val;
            add->key = new_key;

            add->next = temp->next;
            temp->next->p = add;

            add->p = temp;
            temp->next = add;
            return true;
        }
        else temp = temp->next;
    }
    return false;
}
template<class T>
T List<T>::search(const int& key)
{
    node* temp = nil_->next;
    while (temp != nil_)
    {
        if (temp->key == key) 
        {
            return temp->val;
        }
        else temp = temp->next;
    }
    return T{};
}
template<class T>
int List<T>::search_val(const T& val) 
{
    node* temp = nil_->next;
    while (temp != nil_) {
        if (temp->val == val) {
            return temp->key;
        }
        else temp = temp->next;
    }
    return -1;
}
template<class T>
bool List<T>::remove(const int& key) 
{
    node* temp = nil_->next;
    while (temp != nil_)
    {
        if (temp->key == key)
        {
            node* old = temp->p;
            old->next = temp->next;
            temp->next->p = old;
            delete temp;
            return true;
        }
        else temp = temp->next;
    }
    return false;
}
template<class T>
void List<T>::clear() {
    node* temp = nil_->next; node* next;
    while (temp!=nil_)
    {
        next = temp->next;
        delete temp;
        temp = next;
    }
    nil_->next = nil_; 
    nil_->p = nil_;
}
template<class T>
void List<T>::tail_push(const int& key, const T& val) 
{
    node* temp = new node;
    node* old = nil_->p;
    temp->p = old;
    temp->next = nil_;
    temp->val = val;
    temp->key = key;
    old->next = temp;
    nil_->p = temp;
}

//吓哭了，是B RB B树哥
//BST
template<class T>
class BS_Tree
{
public:
    BS_Tree();
    ~BS_Tree();
    T search(const int& key);
    void insert(const int& key, const T& val);//依旧信任我用户哥
    bool remove(const int& key);
private:
    struct node
    {
        node* p;
        T val;
        int key;
        node* right;
        node* left;
    };
    node* root;
    node* min(node* x);
    void trans(node* x, node* y);
    void destroy(node* x);
};
template<class T>
T BS_Tree<T>::search(const int& key) {
    node* temp=root;
    while (temp != nullptr && temp->key!=key) {
        if (key > temp->key) temp = temp->right;
        else temp = temp->left;
    }
    return temp ? temp->val : T{};
}
template<class T>
BS_Tree<T>::BS_Tree()
{
    root = nullptr;
}
template<class T>
void BS_Tree<T>::insert(const int& key, const T& val) {
    node* parent = nullptr;
    node* temp = root;
    while (temp != nullptr && temp->key != key) {
        parent = temp;
        if (key > temp->key) temp = temp->right;
        else temp = temp->left;
    }
    if (temp != nullptr) {
        temp->val = val;
        return;
    }
    node* add = new node;
    add->right = nullptr;
    add->left = nullptr;
    add->key = key;
    add->val = val;
    add->p = parent;
    if (parent == nullptr) root = add;   
    else if (key > parent->key) parent->right = add;
    else parent->left = add;
}
template<class T>
bool BS_Tree<T>::remove(const int& key)
{
    node* temp = root;
    while (temp != nullptr && temp->key != key) {
        if (key > temp->key) temp = temp->right;
        else temp = temp->left;
    }
    if (temp == nullptr) return false;
    if (temp->left == nullptr) trans(temp, temp->right);
    else if (temp->right == nullptr) trans(temp, temp->left);
    else {
        node* t_root = min(temp->right);
        if (t_root != temp->right) {
            trans(t_root, t_root->right);
            t_root->right = temp->right;
            t_root->right->p = t_root;
        }
        trans(temp, t_root);
        t_root->left = temp->left;
        t_root->left->p = t_root;
    }
    delete temp;
    return true;
}
template<class T>
typename BS_Tree<T>::node* BS_Tree<T>::min(node* x) {
    node* temp = x;
    while (temp != nullptr && temp->left != nullptr)
        temp = temp->left;
    return temp;
}
template<class T>
void BS_Tree<T>::trans(node* x, node* y) {
    if (x->p == nullptr) root = y;
    else if (x == x->p->left) x->p->left = y;
    else x->p->right = y;
    if (y != nullptr) y->p = x->p; 
}
template<class T>
void BS_Tree<T>::destroy(node* x) {
    if (x == nullptr) return;
    destroy(x->left);
    destroy(x->right);
    delete x;
}

template<class T>
BS_Tree<T>::~BS_Tree() {
    destroy(root);
    root = nullptr;
}