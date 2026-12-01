# 41443142

作業三

## 解題說明

### 第一題：Ackermann 函數



## 程式實作

以下為第一題程式碼：

```cpp
#include <iostream>
#include <cmath>

using namespace std;

template <class T> class Chain;
template <class T> class CircularChain;
template <class T> class ChainIterator;

template <class T>
class ChainNode
{
    friend class Chain<T>;
    friend class CircularChain<T>;
    friend class ChainIterator<T>;
private:
    T data;
    ChainNode<T>* link;
public:
    ChainNode() : link(nullptr) {}
    ChainNode(const T& element, ChainNode<T>* next = nullptr):data(element), link(next) {}
};
template <class T>
class ChainIterator
{
private:
    ChainNode<T>* current;
public:
    ChainIterator(ChainNode<T>* startNode = nullptr) : current(startNode) {}
    T& operator*() const { return current->data; }
    T* operator->() const { return &(current->data); }
    ChainIterator<T>& operator++()
    {
        current = current->link;
        return *this;
    }
    ChainIterator<T> operator++(int)
    {
        ChainIterator<T> old = *this;
        current = current->link;
        return old;
    }

    bool operator!=(const ChainIterator<T>& right) const
    {
        return current != right.current;
    }

    bool operator==(const ChainIterator<T>& right) const
    {
        return current == right.current;
    }
};
template <class T>
class Chain
{
protected:
    ChainNode<T>* first;
    static ChainNode<T>* av;

public:
    typedef ChainIterator<T> iterator;

    Chain() : first(nullptr) {}
    virtual ~Chain()
    {
        while (first != nullptr)
        {
            ChainNode<T>* next = first->link;
            RetNode(first);
            first = next;
        }
    }
    static ChainNode<T>* GetNode()
    {
        ChainNode<T>* x;
        if (av != nullptr)
        {
            x = av;
            av = av->link;
        }
        else
        {
            x = new ChainNode<T>();
        }
        return x;
    }
    static void RetNode(ChainNode<T>*& x)
    {
        if (x != nullptr)
        {
            x->link = av;
            av = x;
            x = nullptr;
        }
    }

    iterator Begin() const { return iterator(first); }
    iterator End() const { return iterator(nullptr); }
};
template <class T>
ChainNode<T>* Chain<T>::av = nullptr;
template <class T>
class CircularChain : public Chain<T>
{
protected:
    ChainNode<T>* header;
public:
    typedef ChainIterator<T> iterator;

    CircularChain()
    {
        header = Chain<T>::GetNode();
        header->link = header;
    }

    ~CircularChain() override
    {
        Clear();
        Chain<T>::RetNode(header);
    }
    void Clear() {
        if (header->link != header) {
            ChainNode<T>* last = header->link;
            while (last->link != header) {
                last = last->link;
            }
            last->link = Chain<T>::av;
            Chain<T>::av = header->link;
            header->link = header;
        }
    }
    void InsertBack(const T& element) {
        ChainNode<T>* newNode = Chain<T>::GetNode();
        newNode->data = element;

        ChainNode<T>* last = header;
        while (last->link != header) {
            last = last->link;
        }
        newNode->link = header;
        last->link = newNode;
    }

    iterator Begin() const { return iterator(header->link); }
    iterator End() const { return iterator(header); }
};
template <class T>
struct Term {
    T coef;
    int exp;
    Term(T c = 0, int e = 0) : coef(c), exp(e) {}
};

template <class T = int>
class Polynomial {
private:
    CircularChain<Term<T>> poly;

public:
    Polynomial() {}
    Polynomial(const Polynomial<T>& a) {
        for (typename CircularChain<Term<T>>::iterator it = a.poly.Begin(); it != a.poly.End(); ++it) {
            poly.InsertBack(*it);
        }
    }
    ~Polynomial() {}
    const Polynomial<T>& operator=(const Polynomial<T>& a) {
        if (this != &a) {
            poly.Clear();
            for (typename CircularChain<Term<T>>::iterator it = a.poly.Begin(); it != a.poly.End(); ++it) {
                poly.InsertBack(*it);
            }
        }
        return *this;
    }
    Polynomial<T> operator+(const Polynomial<T>& b) const {
        Polynomial<T> c;
        auto itA = poly.Begin();
        auto itB = b.poly.Begin();

        while (itA != poly.End() && itB != b.poly.End()) {
            if (itA->exp == itB->exp) {
                T sum = itA->coef + itB->coef;
                if (sum != 0) {
                    c.poly.InsertBack(Term<T>(sum, itA->exp));
                }
                ++itA;
                ++itB;
            }
            else if (itA->exp > itB->exp) {
                c.poly.InsertBack(*itA);
                ++itA;
            }
            else {
                c.poly.InsertBack(*itB);
                ++itB;
            }
        }
        while (itA != poly.End()) {
            c.poly.InsertBack(*itA);
            ++itA;
        }
        while (itB != b.poly.End()) {
            c.poly.InsertBack(*itB);
            ++itB;
        }
        return c;
    }
    Polynomial<T> operator-(const Polynomial<T>& b) const {
        Polynomial<T> c;
        auto itA = poly.Begin();
        auto itB = b.poly.Begin();

        while (itA != poly.End() && itB != b.poly.End()) {
            if (itA->exp == itB->exp) {
                T diff = itA->coef - itB->coef;
                if (diff != 0) {
                    c.poly.InsertBack(Term<T>(diff, itA->exp));
                }
                ++itA;
                ++itB;
            }
            else if (itA->exp > itB->exp) {
                c.poly.InsertBack(*itA);
                ++itA;
            }
            else {
                c.poly.InsertBack(Term<T>(-(itB->coef), itB->exp));
                ++itB;
            }
        }
        while (itA != poly.End()) {
            c.poly.InsertBack(*itA);
            ++itA;
        }
        while (itB != b.poly.End()) {
            c.poly.InsertBack(Term<T>(-(itB->coef), itB->exp));
            ++itB;
        }
        return c;
    }
    Polynomial<T> operator*(const Polynomial<T>& b) const {
        Polynomial<T> result;
        for (auto itA = poly.Begin(); itA != poly.End(); ++itA) {
            Polynomial<T> temp;
            for (auto itB = b.poly.Begin(); itB != b.poly.End(); ++itB) {
                T prodCoef = itA->coef * itB->coef;
                int prodExp = itA->exp + itB->exp;
                if (prodCoef != 0) {
                    temp.poly.InsertBack(Term<T>(prodCoef, prodExp));
                }
            }
            result = result + temp;
        }
        return result;
    }
    float Evaluate(float x) const {
        float sum = 0.0f;
        for (auto it = poly.Begin(); it != poly.End(); ++it) {
            sum += it->coef * pow(x, it->exp);
        }
        return sum;
    }
    friend istream& operator>>(istream& is, Polynomial<T>& x) {
        x.poly.Clear();
        int n;
        if (!(is >> n)) return is;
        for (int i = 0; i < n; ++i) {
            T coef;
            int exp;
            is >> coef >> exp;
            if (coef != 0) {
                x.poly.InsertBack(Term<T>(coef, exp));
            }
        }
        return is;
    }
    friend ostream& operator<<(ostream& os, const Polynomial<T>& x) {
        int count = 0;
        for (auto it = x.poly.Begin(); it != x.poly.End(); ++it) {
            count++;
        }
        os << count;
        for (auto it = x.poly.Begin(); it != x.poly.End(); ++it) {
            os << " " << it->coef << " " << it->exp;
        }
        return os;
    }
};
int main()
{
    Polynomial<int> p1, p2;
    cout << "輸入 P1 (例如 3 2 4 3 2 1 0): ";
    cin >> p1;
    cout << "輸入 P2 (例如 2 1 2 -5 0): ";
    cin >> p2;

    cout << "P1 + P2 = " << (p1 + p2) << endl;
    cout << "P1 - P2 = " << (p1 - p2) << endl;
    cout << "P1 * P2 = " << (p1 * p2) << endl;
    cout << "P1(2.0) = " << p1.Evaluate(2.0f) << endl;
	return 0;
}
```

## 效能分析

### 1. GetNode() / RetNode()

1. 時間複雜度: $O(1)$
- 兩者都只對靜態指標 av 的最前端做單一次指標讀取與重新指向，沒有任何迴圈，因此無論串列多長都只需常數時間

2. 空間複雜度: $O(1)$
- 函式內只使用一個區域指標變數 x，不需要額外的陣列或動態記憶體

### 2. CircularChain::Clear()

1. 時間複雜度: $O(m)$
- 雖然利用可用空間串列 av 可以把整條串列一次接過去、不用逐一 delete，但因為 CircularChain 只有紀錄頭指標 header 而沒有紀錄尾指標 last，程式必須先用 while (last->link != header) 從頭走到尾，找到最後一個節點，才能執行串接，因此時間為 $O(m)$

2. 空間複雜度: $O(1)$
- 僅使用一個暫存指標 last 協助走訪，不佔用額外空間

### 3. CircularChain::InsertBack()

1. 時間複雜度: $O(m)$
- 每次要在尾端插入新節點時，都必須從 header 開始走過目前串列中的全部 m 個節點才能找到尾巴，因此單次插入的時間複雜度與當前串列長度成正比，為 $O(m)$

2. 空間複雜度: $O(1)$
- 每次只配置 1 個新節點 newNode 與 1 個走訪指標 last，屬於常數級別的單次配置

### 4. operator>>

1. 時間複雜度: $O(m^2)$
- 迴圈共讀取 m 個非零項，第 m 次走 m-1，總步數 $m(m-1)/2$ ，故時間複雜度為 $O(m^2)$

2. 空間複雜度: $O(m)$
- 輸入 m 個非零項會在記憶體中建立 m 個節點來存放該多項式

### 5. operator<<

1. 時間複雜度: $O(m)$
- 程式先用第一個 for 迴圈走訪 m 個節點計算總項數 count，再用第二個 for 迴圈走訪 m 個節點印出係數與指數。總共走訪 2m 次，常數係數省略後為 $O(m)$

2. 空間複雜度: $O(1)$
- 僅宣告一個整數變數 count 與迭代器 it，不需額外記憶體

### 6. 複製建構子 Polynomial(const Polynomial&) 與指派運算子 operator=

1. 時間複雜度: $O(m^2)$
- 兩者都需要用迴圈走訪來源多項式的 m 個節點，並逐一呼叫 InsertBack 插入新串列，同理，連續 m 次 $O(k)$ 的尾端插入加總起來為 $O(m^2)$

2. 空間複雜度: $O(m)$
- 因為是深層複製，必須為新多項式完整配置一份獨立的 m 個節點

### 7. 解構子 ~Polynomial()

1. 時間複雜度: $O(m)$
- 物件銷毀時會自動觸發成員 poly 的解構子 ~CircularChain()，裡面先呼叫 Clear() 走訪 m 個節點找尾巴 $O(m)$，再呼叫 RetNode(header) 歸還標頭節點 $O(1)$，總時間為 $O(m)$

2. 空間複雜度: $O(1)$
- 僅釋放／回收既有節點，不配置任何額外空間

### 8. operator+（加法）與 operator-（減法）

1. 時間複雜度: $O((m + n)^2)$
- 使用雙指標 itA 與 itB 同步比對兩個多項式的過程本身只需要 $O(m + n)$ 次比較，但因為每決定一項結果就呼叫一次，若結果多項式有 k 項，會花費 $O((m + n)^2)$時間

2. 空間複雜度: $O(m + n)$
- 僅釋放／回收既有節點，不配置任何額外空間

## 測試與驗證

### 測試案例

#### 第一題

| M | N | 理論計算公式 / 過程         | 理論正確值  | 測試重點                       |
|---|---|---------------------------|------------|--------------------------------|
| 0 | 0 | $0 + 1$                   | 1          | 基本終止條件 (Base Case)        |
| 0 | 5 | $5 + 1$                   | 6          | $m=0$ 的一般情況                |
| 1 | 0 | $A(0, 1) = 1 + 1$         | 2          | $n=0$ 觸發 $A(m-1, 1)$ 的邊界   |
| 1 | 3 | $n + 2 = 3 + 2$           | 5          | 線性成長階段                    |
| 2 | 2 | $2 \times 2 + 3$          | 7          | 線性成長階段                    |
| 3 | 1 | $2^{(1+3)} - 3 = 16 - 3$  | 13         | 指數成長開端                    |
| 3 | 4 | $2^{(4+3)} - 3 = 128 - 3$ | 125        | 數字開始膨脹、Stack 開始動態擴容 |


### 編譯與執行指令

#### 第一題

```shell
g++ -O2 資料結構h1-1.cpp -o 資料結構h1-1.exe
.\資料結構h1-1.exe
3 4
125
125
```

## 申論及開發報告

